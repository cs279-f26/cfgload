#include "config.h"

#include <ctype.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

void config_defaults(struct config *c)
{
    memset(c, 0, sizeof *c);
    snprintf(c->name, sizeof c->name, "%s", "metricsd");
    snprintf(c->listen, sizeof c->listen, "%s", "127.0.0.1:9100");
    snprintf(c->banner, sizeof c->banner, "%s", "metricsd");
    c->interval = 60;
}

/* Copies v into dst, refusing a value that does not fit. */
static int set_string(char *dst, size_t size, const char *v, const char **why)
{
    if (strlen(v) >= size) {
        *why = "value too long";
        return -1;
    }
    memcpy(dst, v, strlen(v) + 1);
    return 0;
}

static int set_bool(int *dst, const char *v, const char **why)
{
    if (strcmp(v, "yes") == 0 || strcmp(v, "on") == 0 || strcmp(v, "1") == 0)
        *dst = 1;
    else if (strcmp(v, "no") == 0 || strcmp(v, "off") == 0 || strcmp(v, "0") == 0)
        *dst = 0;
    else {
        *why = "expected yes or no";
        return -1;
    }
    return 0;
}

static char *trim(char *s)
{
    char *end;

    while (isspace((unsigned char)*s))
        s++;
    if (*s == '\0')
        return s;
    end = s + strlen(s) - 1;
    while (end > s && isspace((unsigned char)*end))
        *end-- = '\0';
    return s;
}

int config_line(struct config *c, const char *line, const char **why)
{
    char buf[MAX_LINE], *key, *value, *eq;
    long v;

    if (strlen(line) >= sizeof buf) {
        *why = "line too long";
        return -1;
    }
    memcpy(buf, line, strlen(line) + 1);
    key = trim(buf);
    if (*key == '\0' || *key == '#')
        return 0;
    if ((eq = strchr(key, '=')) == NULL) {
        *why = "expected key = value";
        return -1;
    }
    *eq = '\0';
    key = trim(key);
    value = trim(eq + 1);
    if (strcmp(key, "name") == 0)
        return set_string(c->name, sizeof c->name, value, why) == 0 ? 1 : -1;
    if (strcmp(key, "listen") == 0)
        return set_string(c->listen, sizeof c->listen, value, why) == 0 ? 1 : -1;
    if (strcmp(key, "banner") == 0) {
        /* The banner may hold blanks and punctuation, so it is copied as it
         * stands, up to what is left of the line. */
        size_t len = strlen(value);

        if (len >= MAX_LINE) {
            *why = "value too long";
            return -1;
        }
        memcpy(c->banner, value, len + 1);
        return 1;
    }
    if (strcmp(key, "interval") == 0) {
        char *end;

        errno = 0;
        v = strtol(value, &end, 10);
        if (errno != 0 || end == value || *end != '\0' || v < 1 || v > 3600) {
            *why = "interval must be 1 to 3600";
            return -1;
        }
        c->interval = (int)v;
        return 1;
    }
    if (strcmp(key, "debug") == 0)
        return set_bool(&c->debug, value, why) == 0 ? 1 : -1;
    if (strcmp(key, "remote_admin") == 0)
        return set_bool(&c->remote_admin, value, why) == 0 ? 1 : -1;
    *why = "unknown key";
    return -1;
}

int config_load(struct config *c, FILE *f)
{
    char line[MAX_LINE + 2];
    const char *why = "";
    int lineno = 0, bad = 0;

    config_defaults(c);
    while (fgets(line, sizeof line, f) != NULL) {
        lineno++;
        line[strcspn(line, "\r\n")] = '\0';
        if (config_line(c, line, &why) < 0) {
            fprintf(stderr, "line %d: %s\n", lineno, why);
            bad++;
        }
    }
    return bad == 0 ? 0 : -1;
}
