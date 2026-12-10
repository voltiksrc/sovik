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

enum sovik_error {
    SOVIK_OK = 0,
    SOVIK_ERR_MEMORY,
    SOVIK_ERR_IO,
    SOVIK_ERR_INVALID,
    SOVIK_ERR_PARSE,
    SOVIK_ERR_NETWORK,
    SOVIK_ERR_NOT_FOUND,
    SOVIK_ERR_CHECKSUM,
};

/* error diagnostics, line 0 if there is no source line */
struct sovik_diagnostic {
    size_t line;
    char message[256];
};

/* initialize index, free index->packages even on failure, diagnostic can be NULL */
enum sovik_error parse_index(const char *path, struct Index *index,
                             struct sovik_diagnostic *diagnostic);

enum sovik_error sovik_download(const char *url, const char *dest, struct sovik_diagnostic *diagnostic);

const char *sovik_strerror(enum sovik_error error);

#endif
