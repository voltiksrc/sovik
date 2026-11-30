#include <stdio.h>
#include <string.h>

#include "index.h"

int parse_index(const char *path) {
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        perror(path);
        return 1;
    }

    // create a magic bytes buffer to identify NARUINDEX files
    char mbytes[7];

    if (fgets(mbytes, 7, f) == NULL) {
        fprintf(stderr, "index file header could not be read.\n");
        fclose(f);
        return 1;
    }

    if (strcmp(mbytes, "NARU1\n") != 0) {
        fprintf(stderr, "invalid index file signature.\n");
        fclose(f);
        return 1;
    }

    // todo: parse the entries n shi

    fclose(f);
    return 0;
}
