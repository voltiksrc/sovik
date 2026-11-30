#include <stdio.h>
#include <string.h>

#define NARU_VERSION "0.1"

void help(void) {
  puts("naru - binary package manager");
  putchar('\n');
  puts("usage: naru <option> [packages...]");
  puts("Options:");
  puts("  --help,    Show this help message.");
  puts("  --version, Show naru's version.");
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    fprintf(stderr, "naru: no options specified.\n");
    return 1;
  }

  char *args = argv[1];

  if (strcmp(args, "--help") == 0) {
    help();
    return 0;
  } else if (strcmp(args, "--version") == 0) {
    printf("naru: %s\n", NARU_VERSION);
    return 0;
  } else if (argv[1][0] == '-') {
    fprintf(stderr, "naru: unknown flag '%s'\n", args);
    return 1;
  } else {
    printf("naru: unknown option or command.\n");
    return 0;
  }

  return 0;
}
