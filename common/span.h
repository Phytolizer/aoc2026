// span.h
//
// Simple text+length struct for easier string handling, incl. non-destructive
// splitting by lines. Functions of note are span_next_line() and span_to_int().
#ifndef SPAN_H_
#define SPAN_H_

#include <limits.h>
#include <stddef.h>

typedef struct TextSpan {
    char  *p;
    size_t n;
} TextSpan;

constexpr TextSpan TEXT_SPAN_NULL = {};

#define TEXT_SPAN_C(c) ((TextSpan){c, sizeof c - 1})

static inline TextSpan suffix(TextSpan s, size_t i) {
    return (TextSpan){ s.p + i, s.n - i };
}

static inline TextSpan span_chr(TextSpan s, int c) {
    for (size_t i = 0; i < s.n; i++)
        if (s.p[i] == c)
            return suffix(s, i);
    return TEXT_SPAN_NULL;
}

static inline TextSpan span_rchr(TextSpan s, int c) {
    for (size_t i = s.n; i > 0; i--)
        if (s.p[i - 1] == c)
            return suffix(s, i - 1);
    return TEXT_SPAN_NULL;
}

static inline TextSpan span_str(TextSpan s, TextSpan needle) {
    if (needle.n == 0) return s;
    if (needle.n > s.n) return TEXT_SPAN_NULL;

    for (size_t i = 0; i <= s.n - needle.n; i++) {
        size_t j = 0;
        while (j < needle.n && s.p[i + j] == needle.p[j]) {
            j++;
        }
        if (j == needle.n)
            return suffix(s, i);
    }
    return TEXT_SPAN_NULL;
}

static inline size_t span_run_length(TextSpan s, TextSpan set, bool memb) {
    bool in_set[UCHAR_MAX+1] = {};

    for (size_t i = 0; i < set.n; i++)
        in_set[(size_t)set.p[i]] = true;

    size_t i = 0;
    while (i < s.n && in_set[(size_t)s.p[i]] == memb)
        i++;
    return i;
}

static inline size_t span_spn(TextSpan s, TextSpan accept) {
    return span_run_length(s, accept, true);
}

static inline size_t span_cspn(TextSpan s, TextSpan reject) {
    return span_run_length(s, reject, false);
}

static inline TextSpan span_pbrk(TextSpan s, TextSpan accept) {
    size_t i = span_cspn(s, accept);
    return i < s.n ? suffix(s, i) : TEXT_SPAN_NULL;
}

static inline TextSpan span_next_line(TextSpan *rest) {
    if (rest->n == 0) {
        *rest = TEXT_SPAN_NULL;
        return TEXT_SPAN_NULL;
    }

    size_t len = 0;
    while (len < rest->n && rest->p[len] != '\n')
        len++;

    TextSpan line = { rest->p, len };
    size_t used = len;
    if (len < rest->n) {
        used++;
        if (len > 0 && line.p[len - 1] == '\r')
            line.n--;
    }

    *rest = suffix(*rest, used);
    return line;
}

static inline int span_to_int(TextSpan s) {
    size_t i = 0;
    bool negative = false;

    if (s.n > 0 && (s.p[0] == '+' || s.p[0] == '-')) {
        negative = s.p[0] == '-';
        i++;
    }
    if (i == s.n) return 0;

    int value = 0;
    for (; i < s.n; i++) {
        if (s.p[i] < '0' || s.p[i] > '9') return 0;
        int digit = s.p[i] - '0';
        if (value < (INT_MIN + digit) / 10) return 0;
        value = value * 10 - digit;
    }

    if (!negative && value < -INT_MAX) return 0;

    return negative ? value : -value;
}

#endif // SPAN_H_
