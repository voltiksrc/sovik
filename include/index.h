#ifndef INDEX_H
#define INDEX_H

struct Package {
    char name[128];
    char version[64];
    char description[512];
    char depends[1024];
    char urls[2048];
    char sha256[65];
};

int parse_index(const char *path);

#endif
