/* libFuzzer harness for the parser: the input is a configuration file. */
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "config.h"

int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    struct config c;
    const char *why;
    char *text = malloc(size + 1), *line, *save = NULL;

    memcpy(text, data, size);
    text[size] = '\0';
    config_defaults(&c);
    for (line = strtok_r(text, "\n", &save); line != NULL; line = strtok_r(NULL, "\n", &save))
        config_line(&c, line, &why);
    free(text);
    return 0;
}
