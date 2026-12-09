#include "sovik.h"

const char *sovik_strerror(enum sovik_error error)
{
    switch (error) {
        case SOVIK_OK:
            return "Success";
        case SOVIK_ERR_MEMORY:
            return "Memory allocation failed";
        case SOVIK_ERR_IO:
            return "I/O operation failed";
        case SOVIK_ERR_INVALID:
            return "Invalid argument";
        case SOVIK_ERR_PARSE:
            return "Parsing failed";
        case SOVIK_ERR_NETWORK:
            return "Network operation failed";
        case SOVIK_ERR_NOT_FOUND:
            return "Resource not found";
        case SOVIK_ERR_CHECKSUM:
            return "Checksum mismatch";
        default:
            return "Unknown error";
    }
}
