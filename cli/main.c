#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "sovik.h"
#include "output.h"

#define SOVIK_VERSION "0.1"

static void help(void)
{
    puts("sovik - binary package manager");
    putchar('\n');
    puts("usage: sovik <commands|options> [packages...]");
    puts("Commands:");
    puts("    add      Install a package.");
    puts("    del      Remove a package.");
    puts("    upd      Update installed packages.");
    puts("    query    Search for a package.");
    putchar('\n');
    puts("Options:");
    puts("  --help     Show this help message.");
    puts("  --version  Show sovik's version.");
    putchar('\n');
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        emit_error("sovik: no options specified.");
        return 1;
    }

    // set the command or flag, to the argument after the executable name
    char *arg = argv[1];

    if (strcmp(arg, "--help") == 0) {
        help();
        return 0;
    } else if (strcmp(arg, "--version") == 0) {
        printf("sovik: v%s\n", SOVIK_VERSION);
        return 0;
    } else if (arg[0] == '-') {
        emit_error("sovik: unknown flag '%s'", arg);
        return 1;
    }

    // make sure that proper arguments are provided
    if (argc < 3 &&
        (strcmp(arg, "add") == 0 || strcmp(arg, "del") == 0 || strcmp(arg, "query") == 0)) {
        emit_error("sovik: please provide some package(s)");
        return 1;
    }

    if (strcmp(arg, "add") == 0) {
        struct Index index = {0};
        struct sovik_diagnostic diagnostic = {0};
        enum sovik_error error = parse_index("SOVIKINDEX", &index, &diagnostic);

        if (error != SOVIK_OK) {
            const char *message =
                diagnostic.message[0] ? diagnostic.message : sovik_strerror(error);

            if (diagnostic.line != 0) {
                emit_error("SOVIKINDEX:%zu: %s", diagnostic.line, message);
            } else {
                emit_error("SOVIKINDEX: %s", message);
            }

            free(index.packages);
            return 1;
        }

        free(index.packages);

        for (int i = 2; i < argc; i++) {
            printf("sovik: installing %s..\n", argv[i]);
        }
        return 0;
    } else if (strcmp(arg, "del") == 0) {
        for (int i = 2; i < argc; i++) {
            printf("sovik: removing %s..\n", argv[i]);
        }
        return 0;
    } else if (strcmp(arg, "upd") == 0) {
        printf("sovik: updating installed packages..\n");
        return 0;
    } else if (strcmp(arg, "query") == 0) {
        for (int i = 2; i < argc; i++) {
            printf("sovik: found %s\n", argv[i]);
        }
        return 0;
    } else {
        emit_error("sovik: unknown option or command '%s'", arg);
        return 1;
    }
}
