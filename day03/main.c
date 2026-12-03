#include "fileutil.h"
#include "span.h"
#include "darray.h"

#include <stdio.h>
#include <stdlib.h>

static bool is_hash(TextSpan *lines, size_t count, size_t r, size_t c) {
    return r < count && c < lines[0].n && lines[r].p[c] == '#';
}

struct p2 {
    int r;
    int c;
};

static bool has_square(TextSpan *lines, size_t count, struct p2 cur, struct p2 delta) {
    for (size_t i = 0; i < 4; i++) {
        if (!is_hash(lines, count, cur.r, cur.c)) return false;

        // go next
        cur.r += delta.r;
        cur.c += delta.c;

        // dr, dc = dc, -dr
        // aka rotate 90
        int temp = delta.r;
        delta.r = delta.c;
        delta.c = -temp;
    }
    return true;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }

    const TextSpan contents = read_entire_file(argv[1]);
    TextSpan *lines = nullptr;
    size_t count = 0;
    size_t cap = 0;
    TextSpan rest = contents;
    for (TextSpan line = span_next_line(&rest); line.n || rest.n; line = span_next_line(&rest)) {
        DARRAY_APPEND(lines, count, cap, line);
    }

    const int cols = lines[0].n;
    size_t squares = 0;
    for (int edgelen = 1; edgelen < cols; edgelen++) {
        for (int row = 0; row < (int)count; row++) {
            for (int col = 0; col < cols; col++) {
                squares += has_square(lines, count, (struct p2){row, col}, (struct p2){0, edgelen})
                    ? 1 : 0;
            }
        }
    }
    printf("ANSWER1: %zu\n", squares);

    squares = 0;
    // way too slow but it works...
    for (int edgelen = 1; edgelen < cols; edgelen++) {
        for (int row = 0; row < (int)count; row++) {
            for (int col = 0; col < cols; col++) {
                for (int dr = 0; dr < edgelen; dr++) {
                    squares += has_square(lines, count, (struct p2){row, col}, (struct p2){dr, edgelen - dr})
                        ? 1 : 0;
                }
            }
        }
    }
    printf("ANSWER2: %zu\n", squares);

    free(lines);
    free(contents.p);
}
