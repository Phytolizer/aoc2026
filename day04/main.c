#include "darray.h"
#include "fileutil.h"
#include "span.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

size_t solve(char *progbuf, size_t n, TextSpan input) {
    assert(n >= input.n);
    for (size_t proglen = 1; proglen <= input.n; proglen++) {
        memset(progbuf, '?', proglen);
        bool works = true;
        for (size_t i = 0; i < input.n; i++) {
            char ic = input.p[i];
            char *pc = &progbuf[i % proglen];
            if (ic == '?') continue;

            if (*pc == '?') {
                *pc = ic;
            } else if (*pc != ic) {
                works = false;
                break;
            }
        }
        if (works) return proglen;
    }

    assert(false && "invalid input");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }

    TextSpan contents = read_entire_file(argv[1]);
    TextSpan rest = contents;
    size_t result = 0;
    for (TextSpan line = span_next_line(&rest); line.n || rest.n; line = span_next_line(&rest)) {
        char progbuf[32];
        size_t proglen = solve(progbuf, sizeof progbuf, line);
        result += proglen;
    }
    printf("ANSWER1: %zu\n", result);

    rest = contents;
    TextSpan fullcode = {};
    size_t cap = 0;
    for (TextSpan line = span_next_line(&rest); line.n || rest.n; line = span_next_line(&rest)) {
        DARRAY_APPEND_MANY(fullcode.p, fullcode.n, cap, line.p, line.n);
    }
    char *progbuf = malloc(fullcode.n);
    result = solve(progbuf, fullcode.n, fullcode);
    printf("ANSWER2: %zu\n", result);
    free(progbuf);
    free(fullcode.p);

    free(contents.p);
}
