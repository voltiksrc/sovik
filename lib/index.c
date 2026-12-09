#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

/* public data structs */
#include "sovik.h"

/* types */
#include <stddef.h>
#include <ctype.h>
#include <stdbool.h>

/* helper functions to handle index fields and appending values rather than overwriting them */
static enum sovik_error copy_index_field(char *dest, size_t size, const char *value)
{
    size_t length = strcspn(value, "\n");

    if (length >= size) {
        return SOVIK_ERR_PARSE;
    }

    memcpy(dest, value, length);

    /* append the null terminator to our string */
    dest[length] = '\0';

    return SOVIK_OK;
}

static enum sovik_error append_package(struct Index *index, const struct Package *pkg)
{
    if (index->count == index->capacity) {
        size_t new = 0;

        if (index->capacity == 0) {
            new = 8;
        } else {
            if (index->capacity > SIZE_MAX / 2) {
                return SOVIK_ERR_MEMORY;
            }
            new = index->capacity * 2;
        }

        if (new > SIZE_MAX / sizeof(struct Package)) {
            return SOVIK_ERR_MEMORY;
        }

        /* double the capacity of the current package struct to fit new packages */
        struct Package *tmp = realloc(index->packages, new * sizeof(struct Package));

        if (tmp == NULL) {
            return SOVIK_ERR_MEMORY;
        }

        index->packages = tmp;
        index->capacity = new;
    }

    index->packages[index->count] = *pkg;
    index->count += 1;

    return SOVIK_OK;
}

/* store the error details instead of printing them */
static void set_diagnostic(struct sovik_diagnostic *diagnostic, size_t line, const char *message)
{
    if (diagnostic != NULL) {
        diagnostic->line = line;
        snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", message);
    }
}

enum sovik_error parse_index(const char *path, struct Index *index,
                             struct sovik_diagnostic *diagnostic)
{
    enum sovik_error error = SOVIK_OK;

    if (diagnostic != NULL) {
        *diagnostic = (struct sovik_diagnostic){0};
    }

    if (path == NULL || index == NULL) {
        set_diagnostic(diagnostic, 0, "Invalid index or path");
        return SOVIK_ERR_INVALID;
    }

    /* open the index read only so we make no modifications to it */
    FILE *f = fopen(path, "r");

    if (f == NULL) {
        set_diagnostic(diagnostic, 0, strerror(errno));
        return SOVIK_ERR_IO;
    }

    /* create a magic bytes buffer to identify SOVIKINDEX files */
    char mbytes[9];

    if (fgets(mbytes, 9, f) == NULL) {
        error = ferror(f) ? SOVIK_ERR_IO : SOVIK_ERR_PARSE;
        set_diagnostic(diagnostic, 1, "Index file header could not be read");
        goto cleanup;
    }

    /* compare the files header bytes against our magic signature */
    if (strcmp(mbytes, "SOVIK/1\n") != 0) {
        error = SOVIK_ERR_PARSE;
        set_diagnostic(diagnostic, 1, "Invalid index file signature");
        goto cleanup;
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
            error = SOVIK_ERR_PARSE;
            set_diagnostic(diagnostic, line_number, "missing field value");
            goto cleanup;
        }

        *value = '\0';
        value++;

        if (strcmp(kw, "package") == 0) {
            /* find the space so we can split the name from the version */
            char *v = strchr(value, ' ');

            if (v == NULL) {
                error = SOVIK_ERR_PARSE;
                set_diagnostic(diagnostic, line_number, "malformed package declaration");
                goto cleanup;
            }

            /* replace the space with a null terminator */
            *v = '\0';
            v++;

            /* no one likes empty values, especially the parser */
            if (*v == '\0') {
                error = SOVIK_ERR_PARSE;
                set_diagnostic(diagnostic, line_number, "expected version");
                goto cleanup;
            } else if (*value == '\0') {
                error = SOVIK_ERR_PARSE;
                set_diagnostic(diagnostic, line_number, "expected name/value");
                goto cleanup;
            }

            /* append and reset values if already parsing */
            if (in_package) {
                error = append_package(index, &pkg);
                if (error != SOVIK_OK) {
                    set_diagnostic(diagnostic, line_number,
                                   "Failed to allocate memory for dynamic package array");
                    goto cleanup;
                }

                /* reset pkg for the next package */
                memset(&pkg, 0, sizeof(pkg));
            }

            error = copy_index_field(pkg.name, sizeof(pkg.name), value);
            if (error != SOVIK_OK) {
                set_diagnostic(diagnostic, line_number, "package name exceeds maximum length");
                goto cleanup;
            }

            error = copy_index_field(pkg.version, sizeof(pkg.version), v);
            if (error != SOVIK_OK) {
                set_diagnostic(diagnostic, line_number, "package version exceeds maximum length");
                goto cleanup;
            }

            in_package = true;
        }

        else if (strcmp(kw, "description") == 0) {
            if (!in_package) {
                error = SOVIK_ERR_PARSE;
                set_diagnostic(diagnostic, line_number,
                               "unexpected description token outside package declaration");
                goto cleanup;
            }
            if (*value == '\0') {
                error = SOVIK_ERR_PARSE;
                set_diagnostic(diagnostic, line_number, "expected description");
                goto cleanup;
            }

            error = copy_index_field(pkg.description, sizeof(pkg.description), value);
            if (error != SOVIK_OK) {
                set_diagnostic(diagnostic, line_number,
                               "package description exceeds maximum length");
                goto cleanup;
            }
        }
    }

    if (ferror(f)) {
        error = SOVIK_ERR_IO;
        set_diagnostic(diagnostic, line_number, "Failed to read file");
        goto cleanup;
    }

    if (in_package) {
        error = append_package(index, &pkg);
        if (error != SOVIK_OK) {
            set_diagnostic(diagnostic, line_number, "Failed to allocate memory for final package");
            goto cleanup;
        }
    }

cleanup:
    fclose(f);
    return error;
}
