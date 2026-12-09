#include <stdio.h>
#include <stdlib.h>

#include "sovik.h"

int main(void)
{
    struct Index index = {0};

    struct sovik_diagnostic diagnostic = {0};
    enum sovik_error error = parse_index("tests/fixtures/test.index", &index, &diagnostic);

    if (error != SOVIK_OK) {
        fprintf(stderr, "Parser failed: %s\n", sovik_strerror(error));
        if (diagnostic.message[0] != '\0') {
            if (diagnostic.line != 0) {
                fprintf(stderr, "tests/fixtures/test.index:%zu: %s\n", diagnostic.line,
                        diagnostic.message);
            } else {
                fprintf(stderr, "tests/fixtures/test.index: %s\n", diagnostic.message);
            }
        }
        free(index.packages);
        return 1;
    }

    printf("Parser successful!\n");
    printf("Package count: %zu\n", index.count);
    printf("Package capacity: %zu\n\n", index.capacity);

    for (size_t i = 0; i < index.count; i++) {
        printf("Package [%zu]\n", i);
        printf("  Name:    %s\n", index.packages[i].name);
        printf("  Version: %s\n\n", index.packages[i].version);
    }

    free(index.packages);
    return 0;
}
