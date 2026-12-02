#ifndef DARRAY_H_
#define DARRAY_H_

#include <assert.h>

#define DARRAY_APPEND(items, len, cap, item) \
    do { \
        if ((len) >= (cap)) { \
            (cap) = (cap) ? (cap)*2 : 8; \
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
                (cap) = (cap) ? (cap)*2 : 8; \
            } \
            (items) = realloc((items), (cap) * sizeof *(items)); \
            assert(items); \
        } \
        for (size_t i_ = 0; i_ < n_; i_++) { \
            (items)[(len)++] = (more_items)[i_]; \
        } \
    } while (false)

#endif // DARRAY_H_
