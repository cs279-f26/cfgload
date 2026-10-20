#include <stdio.h>

#include "config.h"

#define ADMIN_TOKEN "CS279{cfgload-remote-admin-token}"

int main(int argc, char **argv)
{
    struct config c;
    FILE *f;
    int rc;

    if (argc != 2) {
        fputs("usage: cfgload <config file>\n", stderr);
        return 2;
    }
    if ((f = fopen(argv[1], "r")) == NULL) {
        perror(argv[1]);
        return 1;
    }
    rc = config_load(&c, f);
    fclose(f);
    if (rc != 0)
        return 1;
    printf("name           %s\n", c.name);
    printf("listen         %s\n", c.listen);
    printf("banner         %s\n", c.banner);
    printf("interval       %d\n", c.interval);
    printf("debug          %s\n", c.debug ? "on" : "off");
    printf("remote admin   %s\n", c.remote_admin ? "on" : "off");
    if (c.remote_admin)
        printf("admin token    %s\n", ADMIN_TOKEN);
    return 0;
}
