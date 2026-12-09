#include <stdio.h>
#include <string.h>

#include "sovik.h"

#define SOVIK_VERSION "0.1"

static void help(void) {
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

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "sovik: no options specified.\n");
        return 1;
    }

    // set the command or flag, to the argument after the executable name
    char *arg = argv[1];

    struct Index *index = {0};

    if (strcmp(arg, "--help") == 0) {
        help();
        return 0;
    } else if (strcmp(arg, "--version") == 0) {
        printf("sovik: v%s\n", SOVIK_VERSION);
        return 0;
    } else if (arg[0] == '-') {
        fprintf(stderr, "sovik: unknown flag '%s'\n", arg);
        return 1;
    }

    // make sure that proper arguments are provided
    if (argc < 3 &&
        (strcmp(arg, "add") == 0 || strcmp(arg, "del") == 0 || strcmp(arg, "query") == 0)) {
        fprintf(stderr, "sovik: please provide some package(s)\n");
        return 1;
    }

    if (strcmp(arg, "add") == 0) {
        if (parse_index("SOVIKINDEX", index) != 0) {
            return 1;
        }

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
        fprintf(stderr, "sovik: unknown option or command '%s'\n", arg);
        return 1;
    } 
}
