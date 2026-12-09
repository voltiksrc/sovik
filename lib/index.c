#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* public data structs */
#include "sovik.h"

/* types */
#include <stddef.h>
#include <ctype.h>
#include <stdbool.h>

/* helper functions to handle index fields and appending values rather than overwriting them */
static int copy_index_field(char *dest, size_t size, const char *value)
{
    size_t length = strcspn(value, "\n");

    if (length >= size) {
        return 1;
    }

    memcpy(dest, value, length);

    /* append the null terminator to our string */
    dest[length] = '\0';

    return 0;
}

static int append_package(struct Index *index, const struct Package *pkg)
{
    if (index->count == index->capacity) {
        size_t new = 0;

        if (index->capacity == 0) {
            new = 8;
        } else {
            new = index->capacity * 2;
        }

        /* double the capacity of the current package struct to fit new packages */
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

int parse_index(const char *path, struct Index *index)
{
    /* open the index read only so we make no modifications to it */
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        perror(path);
        return 1;
    }

    /* create a magic bytes buffer to identify SOVIKINDEX files */
    char mbytes[9];

    if (fgets(mbytes, 9, f) == NULL) {
        fprintf(stderr, "index file header could not be read.\n");
        fclose(f);
        return 1;
    }

    /* compare the files header bytes against our magic signature */
    if (strcmp(mbytes, "SOVIK/1\n") != 0) {
        fprintf(stderr, "invalid index file signature.\n");
        fclose(f);
        return 1;
    }

    struct Package pkg = {0};
    /* make our buffer double our urls byte value */
    char line[4096];

    /* for error diagnostics */
    size_t line_number = 1;

    /* parser state */
    bool in_package = false;

    /* read till EOF */
    while (fgets(line, sizeof(line), f) != NULL) {
        line_number++;

        char *kw = line;

        while (isspace((unsigned char)*kw) != 0) {
            kw++;
        }

        /* skip empty lines */
        if (*kw == '\0') {
            continue;
        }

        /* remove the trailing newline */
        size_t nl = strcspn(line, "\n");
        line[nl] = '\0';

        char *value = strchr(kw, ' ');

        /* seperate the keyword and value */
        if (value == NULL) {
            fprintf(stderr, "index:%zu: missing field value!", line_number);
            goto cleanup;
        }

        *value = '\0';
        value++;

        if (strcmp(kw, "package") == 0) {
            /* find the space so we can split the name from the version */
            char *v = strchr(value, ' ');

            if (v == NULL) {
                fprintf(stderr, "index:%zu: malformed package declaration!\n", line_number);
                goto cleanup;
            }

            /* replace the space with a null terminator */
            *v = '\0';
            v++;

            /* no one likes empty values, especially the parser */
            if (*v == '\0') {
                fprintf(stderr, "index:%zu: expected version!\n", line_number);
                goto cleanup;
            } else if (*value == '\0') {
                fprintf(stderr, "index:%zu: expected name/value!\n", line_number);
                goto cleanup;
            }

            /* append and reset values if already parsing */
            if (in_package) {
                if (append_package(index, &pkg) != 0) {
                    fprintf(stderr, "failed to allocate memory for dynamic package array!\n");
                    goto cleanup;
                }

                /* reset pkg for the next package */
                memset(&pkg, 0, sizeof(pkg));
            }

            if (copy_index_field(pkg.name, sizeof(pkg.name), value) != 0) {
                fprintf(stderr, "index:%zu: package name exceeds maximum length!\n", line_number);
                goto cleanup;
            }

            if (copy_index_field(pkg.version, sizeof(pkg.version), v) != 0) {
                fprintf(stderr, "index:%zu: package version exceeds maximum length!\n",
                        line_number);
                goto cleanup;
            }

            in_package = true;
        }

        else if (strcmp(kw, "description") == 0) {
            if (!in_package) {
                fprintf(stderr,
                        "index:%zu: unexpected description token outside package declaration!\n",
                        line_number);
                goto cleanup;
            }
            if (*value == '\0') {
                fprintf(stderr, "index:%zu: expected description!\n", line_number);
                goto cleanup;
            }

            if (copy_index_field(pkg.description, sizeof(pkg.description), value) != 0) {
                fprintf(stderr, "index:%zu: package description exceeds maximum length!\n",
                        line_number);
                goto cleanup;
            }
        }
    }

    if (ferror(f)) {
        perror("failed to read file");
        goto cleanup;
    }

    if (in_package) {
        if (append_package(index, &pkg) != 0) {
            fprintf(stderr, "failed to allocate memory for final package!\n");
            goto cleanup;
        }
    }

    fclose(f);
    return 0;

cleanup:
    fclose(f);
    return 1;
}
