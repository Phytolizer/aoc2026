#include "darray.h"
#include "fileutil.h"
#include "span.h"

#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum button_k {
    BK_APPEND,
    BK_MULTIPLY,
    BK_DIVIDE,
    BK_REPLACE,
    BK_OCT,
    BK_BKSP,
};

struct button {
    enum button_k k;
    int a;
    int b;
};

static void next(TextSpan *rest) {
    *rest = suffix(*rest, 1);
}

static int number(TextSpan *rest) {
    int result = rest->p[0] - '0';
    next(rest);
    while (rest->p[0] >= '0' && rest->p[0] <= '9') {
        result *= 10;
        result += rest->p[0] - '0';
        next(rest);
    }
    return result;
}

static struct button parse_button(TextSpan *rest) {
    assert(rest->p[0] == '[');
    next(rest);
    struct button result;
    switch (rest->p[0]) {
        case '0':
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            result.k = BK_APPEND;
            result.a = number(rest);
            if (rest->p[0] == '-') {
                next(rest);
                next(rest);
                result.k = BK_REPLACE;
                result.b = number(rest);
            }
            break;
        case '*':
            result.k = BK_MULTIPLY;
            next(rest);
            result.a = number(rest);
            break;
        case '/':
            result.k = BK_DIVIDE;
            next(rest);
            result.a = number(rest);
            break;
        case 'o':
            assert(memcmp(rest->p, "oct", 3) == 0);
            *rest = suffix(*rest, 3);
            result.k = BK_OCT;
            break;
        case 'b':
            assert(memcmp(rest->p, "bksp", 4) == 0);
            *rest = suffix(*rest, 4);
            result.k = BK_BKSP;
            break;
        default:
            printf("%d\n", rest->p[0]);
            assert(false);
            break;
    }

    assert(rest->p[0] == ']');
    next(rest);
    return result;
}

static void skip_white(TextSpan *rest) {
    while (true) {
        switch (rest->p[0]) {
            case ' ':
            case '\t':
            case '\r':
            case '\n':
                next(rest);
                break;
            default:
                return;
        }
    }
}

// debug parse
#if 0
static void show_button(struct button b) {
    switch (b.k) {
    case BK_APPEND:
        printf("[%d]", b.a);
        break;
    case BK_MULTIPLY:
        printf("[*%d]", b.a);
        break;
    case BK_DIVIDE:
        printf("[/%d]", b.a);
        break;
    case BK_REPLACE:
        printf("[%d->%d]", b.a, b.b);
        break;
    case BK_OCT:
        printf("[oct]");
        break;
    case BK_BKSP:
        printf("[bksp]");
        break;
    }
}
#endif

struct entry {
    uint32_t num;
    uint32_t depth;
    bool exists;
};

struct set {
    struct entry *entries;
    size_t count;
    size_t capacity;
};

static void initset(struct set *s) {
    s->capacity = 8;
    s->entries = calloc(s->capacity, sizeof *s->entries);
    s->count = 0;
}

static uint64_t hash(uint32_t num, uint32_t depth) {
    return (((uint64_t)num) << 32) | depth;
}

static struct entry *findset(struct entry *entries, size_t capacity, uint32_t num, uint32_t depth) {
    size_t pos = hash(num, depth) % capacity;
    while (entries[pos].exists && (entries[pos].num != num || entries[pos].depth != depth)) {
        pos = (pos + 1) % capacity;
    }
    return entries + pos;
}

static void rehash(struct set *s) {
    size_t newcap = s->capacity * 2;
    struct entry *newents = calloc(newcap, sizeof *newents);
    for (size_t i = 0; i < s->capacity; i++) {
        if (!s->entries[i].exists) continue;
        struct entry *pos = findset(newents, newcap, s->entries[i].num, s->entries[i].depth);
        *pos = s->entries[i];
    }

    free(s->entries);
    s->entries = newents;
    s->capacity = newcap;
}

static bool addset(struct set *s, uint32_t num, uint32_t depth) {
    struct entry *ent = findset(s->entries, s->capacity, num, depth);
    if (ent->exists) {
        // dupe
        return false;
    }

    if (s->count >= s->capacity * 3 / 4) {
        rehash(s);
        ent = findset(s->entries, s->capacity, num, depth);
    }

    ent->num = num;
    ent->depth = depth;
    ent->exists = true;
    s->count++;
    return true;
}

static size_t digits(uint32_t n) {
    size_t result = 1;
    while ((n /= 10) > 0) {
        result++;
    }
    return result;
}

static uint32_t digits_multiplier(size_t digits) {
    uint32_t result = 1;
    while (digits--) result *= 10;
    return result;
}

static uint32_t press(struct button b, uint32_t n) {
    switch (b.k) {
        case BK_APPEND:
            n *= digits_multiplier(digits(b.a));
            n += b.a;
            break;
        case BK_MULTIPLY:
            n *= b.a;
            break;
        case BK_DIVIDE:
            n /= b.a;
            break;
        case BK_REPLACE:
            {
                char strbuf[32];
                int slen = snprintf(strbuf, sizeof strbuf, "%"PRIu32, n);
                assert(b.a < 10 && b.b < 10);
                char ca = b.a + '0';
                char cb = b.b + '0';
                for (int i = 0; i < slen; i++) {
                    if (strbuf[i] == ca) strbuf[i] = cb;
                }
                TextSpan result = {strbuf, (size_t)slen};
                n = span_to_int(result);
            }
            break;
        case BK_OCT:
            {
                char strbuf[32];
                int len = snprintf(strbuf, sizeof strbuf, "%o", n);
                TextSpan result = {strbuf, len};
                n = span_to_int(result);
            }
            break;
        case BK_BKSP:
            n /= 10;
            break;
    }
    return n;
}

// -1 presses means infinite
static void collect(struct button *buttons, size_t count, uint32_t n, struct set *combs, int32_t presses) {
    if (!addset(combs, n, (uint32_t)presses)) return;
    if (presses == 0) return;

    for (size_t i = 0; i < count; i++) {
        uint32_t next = press(buttons[i], n);
        if (next > 9999) continue;

        collect(buttons, count, next, combs, (presses > 0) ? presses-1 : presses);
    }
}

static size_t solve(struct set s) {
    uint32_t *ns = nullptr;
    size_t nscount = 0;
    size_t nscap = 0;
    size_t result = 0;
    // build sorted array of nums and skip duplicates
    for (size_t i = 0; i < s.capacity; i++) {
        if (!s.entries[i].exists) continue;

        uint32_t n = s.entries[i].num;
        size_t j = 0;
        while (j < nscount) {
            if (ns[j] >= n) break;
            j++;
        }
        if (j < nscount && ns[j] == n) continue;

        if (j == nscount) {
            DARRAY_APPEND(ns, nscount, nscap, n);
        } else if (ns[j] != n) {
            size_t taillen = nscount - j;
            DARRAY_APPEND(ns, nscount, nscap, 0);
            memmove(ns + j + 1, ns + j, taillen * sizeof(uint32_t));
            ns[j] = n;
        }
        result += n;
    }
    free(ns);
    return result;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }

    TextSpan contents = read_entire_file(argv[1]);

    struct button *buttons = nullptr;
    size_t count = 0;
    size_t capacity = 0;
    TextSpan rest = contents;
    while (rest.n > 0) {
        struct button b = parse_button(&rest);
        DARRAY_APPEND(buttons, count, capacity, b);
        skip_white(&rest);
    }

    struct set s = {0};
    initset(&s);
    collect(buttons, count, 0, &s, 3);
    size_t result = solve(s);

    printf("ANSWER1: %zu\n", result);

    free(s.entries);
    initset(&s);
    collect(buttons, count, 0, &s, -1);
    result = solve(s);
    printf("ANSWER2: %zu\n", result);

    free(s.entries);
    free(buttons);
    free(contents.p);
}
