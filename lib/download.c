#include <stdio.h>
#include <fetch.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <unistd.h>
#include <stdint.h>
#include <errno.h>

#include "sovik.h"

enum sovik_error sovik_download(const char *url, const char *dest,
                                struct sovik_diagnostic *diagnostic)
{
    fetchIO *io = NULL;
    char *temp = NULL;
    FILE *out = NULL;
    int fd = -1;
    enum sovik_error error = SOVIK_OK;
    bool temp_created = false;
    
    /* make sure theres no stale messages */
    if (diagnostic != NULL) {
        *diagnostic = (struct sovik_diagnostic){0};
    }

    if (url == NULL || *url == '\0') {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "Invalid URL!");
        }
        error = SOVIK_ERR_INVALID;
        goto cleanup;
    } else if (dest == NULL || *dest == '\0') {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "Invalid destination!");
        }
        error = SOVIK_ERR_INVALID;
        goto cleanup;
    }

    /* open the remote resource, stat is file metadata, io is the download stream */
    struct url_stat stat;
    io = fetchXGetURL(url, &stat, "");

    if (io == NULL) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", fetchLastErrString);
        }
        error = SOVIK_ERR_NETWORK;
        goto cleanup;
    }

    if (strlen(dest) > SIZE_MAX - 8) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "Integer overflow!");
        }

        error = SOVIK_ERR_INVALID;
        goto cleanup;
    }
    size_t temp_size = strlen(dest) + 8;

    /* allocate memory for the filesystem path */
    temp = malloc(temp_size);

    if (temp == NULL) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "Failed to allocate memory!");
        }
        error = SOVIK_ERR_MEMORY;
        goto cleanup;
    }

    /* construct the temporary filename inside our temp variable */
    snprintf(temp, temp_size, "%s.XXXXXX", dest);

    fd = mkstemp(temp);

    if (fd == -1) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", strerror(errno));
        }
        error = SOVIK_ERR_IO;
        goto cleanup;
    }

    temp_created = true;

    /* open the file in 'write binary' mode */
    out = fdopen(fd, "wb");

    if (out == NULL) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", strerror(errno));
        }
        
        error = SOVIK_ERR_IO;
        goto cleanup;
    }

    fd = -1;

    /* hold the chunks of downloaded data */
    unsigned char buf[65536];
    size_t total_bytes = 0;

    while (1) {
        ssize_t bytes_read = fetchIO_read(io, buf, sizeof(buf));

        if (bytes_read == -1) {
            if (diagnostic != NULL) {
                snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", fetchLastErrString);
            }

            error = SOVIK_ERR_NETWORK;
            goto cleanup;
        } else if (bytes_read == 0) {
            break;
        }

        size_t result = fwrite(buf, 1, (size_t)bytes_read, out);

        if (result != (size_t)bytes_read) {
            if (diagnostic != NULL) {
                snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", strerror(errno));
            }
            
            error = SOVIK_ERR_IO;
            goto cleanup;
        }

        if ((size_t)bytes_read > SIZE_MAX - total_bytes) {
            if (diagnostic != NULL) {
                snprintf(diagnostic->message, sizeof(diagnostic->message), "Integer overflow!");
            }

            error = SOVIK_ERR_INVALID;
            goto cleanup;
        }
        
        total_bytes += (size_t)bytes_read;
    }

    if (stat.size >= 0) {
        if ((uintmax_t)stat.size != total_bytes) {
            if (diagnostic != NULL) {
                snprintf(diagnostic->message, sizeof(diagnostic->message), "Incomplete download!");
            }

            error = SOVIK_ERR_NETWORK;
            goto cleanup;
        }
    }

    int close_r = fclose(out);

    out = NULL;
    
    if (close_r == EOF) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "final buffered write failed! reason: %s", strerror(errno));
        }

        error = SOVIK_ERR_IO;
        goto cleanup;
    }

    int rn = rename(temp, dest);

    if (rn == -1) {
        if (diagnostic != NULL) {
            snprintf(diagnostic->message, sizeof(diagnostic->message), "%s", strerror(errno));
        }

        error = SOVIK_ERR_IO;
        goto cleanup;
    } else {
        temp_created = false;
    }

 cleanup:
    if (out != NULL) {
        fclose(out);
    }

    if (fd != -1) {
        close(fd);
    }

    if (io != NULL) {
        fetchIO_close(io);
    }

    if (temp_created) {
        unlink(temp);
    }

    free(temp);
    return error;
}
