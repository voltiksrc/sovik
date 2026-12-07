#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* public data structs */
#include "sovik.h"

/* types */
#include <stddef.h>

/* helper functions to handle index fields and appending values rather than overwriting them */
static int copy_index_field(char *dest, size_t size, const char *value) {
    size_t length = strcspn(value, "\n");

    if (length >= size) {
        return 1;
    }

    memcpy(dest, value, length);

    // append the null terminator to our string
    dest[length] = '\0';

    return 0;
}

static int append_package(struct Index *index, const struct Package *pkg) {
    if (index->count == index->capacity) {
        size_t new = 0;

        if (index->capacity == 0) {
            new = 8;
        } else {
            new = index->capacity * 2;
        }

        struct Package *tmp = realloc(index->packages, new * sizeof(struct Package));

        if (tmp == NULL) {
            return 1;
        }

        index->packages = tmp;
        index->capacity = new;
    }

    index->packages[index->count] = *pkg;
    index->count += 1;

    return 0;
}

int parse_index(const char *path, struct Index *index) {
    // open it read only so we make no modifications to it
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        perror(path);
        return 1;
    }

    // create a magic bytes buffer to identify SOVIKINDEX files
    char mbytes[9];

    if (fgets(mbytes, 9, f) == NULL) {
        fprintf(stderr, "index file header could not be read.\n");
        fclose(f);
        return 1;
    }

    // compare the files header bytes against our magic signature
    if (strcmp(mbytes, "SOVIK/1\n") != 0) {
        fprintf(stderr, "invalid index file signature.\n");
        fclose(f);
        return 1;
    }

    struct Package pkg = {0};
    // make our buffer double our urls byte value
    char line[4096];

    // read till EOF
    while (fgets(line, sizeof(line), f) != NULL) {
        
    }

    fclose(f);
    return 0;

cleanup:
    fclose(f);
    return 1;
}
