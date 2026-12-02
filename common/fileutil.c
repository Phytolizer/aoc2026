#include "fileutil.h"

#include "darray.h"

#include <stdio.h>
#include <stdlib.h>

TextSpan read_entire_file(const char *file_path) {
    FILE *f = fopen(file_path, "rb");
    if (!f) {
        fprintf(stderr, "[FATAL] Couldn't open %s\n", file_path);
        perror("fopen");
        abort();
    }
    char *buffer = nullptr;
    size_t len = 0, cap = 0;
    constexpr size_t BUF_SIZE = 1024;
    char temp[BUF_SIZE];
    while (true) {
        size_t nread;
        while ((nread = fread(temp, 1, BUF_SIZE, f)) > 0) {
            DARRAY_APPEND_MANY(buffer, len, cap, temp, nread);
        }
        if (nread == 0) break;
    }
    return (TextSpan){buffer, len};
}
