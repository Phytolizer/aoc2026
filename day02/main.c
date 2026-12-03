#include "fileutil.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static int color_pos(char c) {
    switch (c) {
        case 'r':
            return 0;
        case 'o':
            return 1;
        case 'y':
            return 2;
        case 'g':
            return 3;
        case 'b':
            return 4;
        case 'v':
            return 5;
    }
    return -1;
}

static size_t step_size(int robot_pos, int color) {
    if (robot_pos < color)
        return color - robot_pos;
    else
        return color + 6 - robot_pos;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    TextSpan contents = read_entire_file(argv[1]);
    int robot_pos = 0;
    size_t distance = 0;
    for (size_t i = 0; i < contents.n; i++) {
        int color = color_pos(contents.p[i]);
        if (color < 0) continue;
        size_t step = step_size(robot_pos, color);
        distance += step;
        robot_pos = color;
    }

    printf("ANSWER1: %zu\n", distance);
    size_t counts[6] = {};
    for (size_t i = 0; i < contents.n; i++) {
        int color = color_pos(contents.p[i]);
        if (color < 0) continue;
        counts[color]++;
    }

    robot_pos = 0;
    distance = 0;
    const char *seq = "rvbgyo";
    // step size       654321
    for (size_t i = 0; i < 6; i++) {
        int color = color_pos(seq[i]);
        size_t count = counts[color];
        if (count == 0) continue;
        size_t step = step_size(robot_pos, color);
        distance += step;
        distance += (count - 1) * 6;
        robot_pos = color;
    }

    printf("ANSWER2: %zu\n", distance);

    free(contents.p);
}
