#ifndef NARU_H
#define NARU_H

#include <stddef.h>

struct Package {
    char name[128];
    char version[64];
    char description[512];
    char depends[1024];
    char urls[2048];
    char sha256[65];
};

struct Index {
    struct Package *packages;
    size_t count;
    size_t capacity;
};

int parse_index(const char *path, struct Index *index);

#endif
