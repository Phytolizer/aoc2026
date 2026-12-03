#include <stdio.h>

#include "fileutil.h"

#include <stdlib.h>

// Strategy: build frequency map, then pick the extremes.

struct entry {
    int id;
    // when 0, this entry does not exist
    size_t freq;
};

// This is a "hash map" (no actual hashing)
struct map {
    struct entry *entries;
    size_t nfilled;
    size_t capacity;
};

static void mapinit(struct map *m) {
    m->capacity = 8;
    m->entries = calloc(m->capacity, sizeof(struct entry));
    m->nfilled = 0;
}

static void mapfree(struct map *m) {
    free(m->entries);
    m->entries = nullptr;
    m->nfilled = 0;
    m->capacity = 0;
}

// result either has the id requested, or should be filled with a new entry
static struct entry *mapfind(struct entry *entries, size_t capacity, int id) {
    // "hash function"
    size_t pos = (size_t)id % capacity;
    while (entries[pos].freq != 0 && entries[pos].id != id) {
        pos = (pos + 1) % capacity;
    }
    return &entries[pos];
}

static void maprehash(struct map *m) {
    size_t newcap = m->capacity * 2;
    struct entry *newents = calloc(newcap, sizeof(struct entry));
    for (size_t i = 0; i < m->capacity; i++) {
        if (m->entries[i].freq == 0) continue;

        struct entry *ent = mapfind(newents, newcap, m->entries[i].id);
        *ent = m->entries[i];
    }
    free(m->entries);
    m->entries = newents;
    m->capacity = newcap;
}

static void mapadd(struct map *m, int id) {
    struct entry *ent = mapfind(m->entries, m->capacity, id);
    if (ent->id == id) {
        // found
        ent->freq++;
        return;
    }

    // must add entry
    if (m->nfilled * 4 / 3 >= m->capacity) {
        // too full
        maprehash(m);
        // redetermine insertion pos
        ent = mapfind(m->entries, m->capacity, id);
    }

    ent->freq = 1;
    ent->id = id;
    m->nfilled++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        return 1;
    }
    TextSpan contents = read_entire_file(argv[1]);
    TextSpan rest = contents;
    struct map m;
    mapinit(&m);
    for (TextSpan line = span_next_line(&rest); rest.n || line.n; line = span_next_line(&rest)) {
        int id = span_to_int(line);
        mapadd(&m, id);
    }

    struct entry best3[3] = {};
    struct entry worst3[3] = {};

    for (size_t i = 0; i < m.capacity; i++) {
        if (m.entries[i].freq == 0) continue;

        for (size_t j = 0; j < 3; j++) {
            if (m.entries[i].freq > best3[j].freq) {
                // copy forward
                for (size_t k = 3; k - 1 > j; k--) {
                    best3[k - 1] = best3[k - 2];
                }
                // replace
                best3[j] = m.entries[i];
                break;
            }
        }

        for (size_t j = 0; j < 3; j++) {
            if (m.entries[i].freq < worst3[j].freq || worst3[j].freq == 0) {
                // copy forward
                for (size_t k = 3; k - 1 > j; k--) {
                    worst3[k - 1] = worst3[k - 2];
                }
                // replace
                worst3[j] = m.entries[i];
                break;
            }
        }
    }

    printf("best 3:\n");
    for (size_t i = 0; i < 3; i++) {
        printf("%d => %zu\n", best3[i].id, best3[i].freq);
    }
    printf("worst 3:\n");
    for (size_t i = 0; i < 3; i++) {
        printf("%d => %zu\n", worst3[i].id, worst3[i].freq);
    }

    printf("ANSWER1: %d\n", best3[0].id * best3[1].id * best3[2].id);
    printf("ANSWER2: %d\n", worst3[0].id * worst3[1].id * worst3[2].id);

    mapfree(&m);
    free(contents.p);
}
