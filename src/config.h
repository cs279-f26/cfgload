#ifndef CFGLOAD_CONFIG_H
#define CFGLOAD_CONFIG_H

#include <stddef.h>
#include <stdio.h>

#define MAX_LINE 256
#define NAME_LEN 32
#define LISTEN_LEN 32
#define BANNER_LEN 48

struct config {
    char name[NAME_LEN];
    char listen[LISTEN_LEN];
    char banner[BANNER_LEN];
    int interval;
    int debug;
    int remote_admin;
};

void config_defaults(struct config *c);
/* Applies one "key = value" line. Returns 1 if applied, 0 if the line is
 * blank or a comment, -1 on an error (with a reason in *why). */
int config_line(struct config *c, const char *line, const char **why);
/* Reads a whole file. Returns 0, or -1 (with the reason reported on stderr). */
int config_load(struct config *c, FILE *f);

#endif
