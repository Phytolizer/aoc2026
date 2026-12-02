// darray.h
//
// Macro implementation of a dynamic array.
// Arguments are split to avoid depending on a particular struct.
// Uses assert() to handle realloc failure.
#ifndef DARRAY_H_
#define DARRAY_H_

#ifndef DARRAY_GROW_FACTOR
#define DARRAY_GROW_FACTOR 2
#endif

// Capacity used when `cap` is zero.
#ifndef DARRAY_FIRST_CAPACITY
#define DARRAY_FIRST_CAPACITY 8
#endif

#include <assert.h>

#define DARRAY_APPEND(items, len, cap, item) \
    do { \
        if ((len) >= (cap)) { \
            (cap) = (cap) ? (cap)*DARRAY_GROW_FACTOR : DARRAY_FIRST_CAPACITY; \
            items = realloc((items), (cap) * sizeof *(items)); \
            assert(items); \
        } \
        (items)[(len)++] = (item); \
    } while (false)

#define DARRAY_APPEND_MANY(items, len, cap, more_items, more_len) \
    do { \
        size_t n_ = (more_len); \
        if (n_ > (cap) - (len)) { \
            while (n_ > (cap) - (len)) { \
                (cap) = (cap) ? (cap)*DARRAY_GROW_FACTOR : DARRAY_FIRST_CAPACITY; \
            } \
            (items) = realloc((items), (cap) * sizeof *(items)); \
            assert(items); \
        } \
        for (size_t i_ = 0; i_ < n_; i_++) { \
            (items)[(len)++] = (more_items)[i_]; \
        } \
    } while (false)

#endif // DARRAY_H_
