#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "sovik.h"

#define TEST_URL "http://127.0.0.1:8080/test.txt"
#define TEST_DEST "build/tests/download.txt"
#define TEST_CONTENT "Sovik download test\n"

static int test_success(void)
{
    struct sovik_diagnostic diagnostic = {0};

    enum sovik_error error =
        sovik_download(TEST_URL, TEST_DEST, &diagnostic);

    if (error != SOVIK_OK) {
        fprintf(stderr, "Download failed: %s\n",
                diagnostic.message);
        return 1;
    }

    FILE *f = fopen(TEST_DEST, "rb");

    if (f == NULL) {
        perror("fopen");
        unlink(TEST_DEST);
        return 1;
    }

    char buf[128];
    size_t bytes = fread(buf, 1, sizeof(buf), f);
    int failed = ferror(f);

    fclose(f);
    unlink(TEST_DEST);

    if (failed || bytes != strlen(TEST_CONTENT) ||
        memcmp(buf, TEST_CONTENT, bytes) != 0) {
        fprintf(stderr, "Downloaded content mismatch\n");
        return 1;
    }

    return 0;
}

static int test_error(const char *url, const char *dest,
                      enum sovik_error expected)
{
    struct sovik_diagnostic diagnostic = {0};

    enum sovik_error error =
        sovik_download(url, dest, &diagnostic);

    if (error != expected) {
        fprintf(stderr, "Expected error %d, received %d\n",
                (int)expected, (int)error);
        return 1;
    }

    return 0;
}

int main(void)
{
    int failures = 0;

    failures += test_success();

    failures += test_error(
        NULL, TEST_DEST, SOVIK_ERR_INVALID);

    failures += test_error(
        "", TEST_DEST, SOVIK_ERR_INVALID);

    failures += test_error(
        TEST_URL, NULL, SOVIK_ERR_INVALID);

    failures += test_error(
        TEST_URL, "", SOVIK_ERR_INVALID);

    failures += test_error(
        "http://127.0.0.1:8080/nonexistent.txt",
        TEST_DEST, SOVIK_ERR_NETWORK);

    failures += test_error(
        TEST_URL, "/nonexistent/directory/test.txt",
        SOVIK_ERR_IO);

    if (failures != 0) {
        fprintf(stderr, "%d test(s) failed\n", failures);
        return EXIT_FAILURE;
    }

    puts("All download tests passed!");
    return EXIT_SUCCESS;
}
