#ifndef SOVIK_H
#define SOVIK_H

#include <stddef.h>
#include <stdint.h>

struct Package {
    char name[128];
    char version[64];
    char description[512];
    char depends[1024];
    char license[64];
    uint64_t size;
    uint64_t installed_size;
    char sha256[65];
};

struct Index {
    char arch[32];
    char branch[32];
    struct Package *packages;
    size_t count;
    size_t capacity;
};

int parse_index(const char *path, struct Index *index);

#endif
