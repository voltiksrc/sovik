#include <stdio.h>
#include <stdlib.h>

#include "sovik.h"

int main(void) {
    struct Index index = {0};

    if (parse_index("tests/fixtures/test.index", &index) != 0) {
        fprintf(stderr, "Parser failed!\n");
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
