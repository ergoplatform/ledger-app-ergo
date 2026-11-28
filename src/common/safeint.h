#pragma once

#include <stdint.h>
#include <stdbool.h>

static inline bool checked_add_u64(uint64_t l, uint64_t r, uint64_t* out) {
    if (UINT64_MAX - l < r) return false;
    *out = l + r;
    return true;
}

static inline bool checked_sub_u64(uint64_t l, uint64_t r, uint64_t* out) {
    if (r > l) return false;
    *out = l - r;
    return true;
}

static inline bool checked_add_i64(int64_t l, uint64_t r, int64_t* out) {
    if (l < 0) {
        uint64_t abs_l = 0ULL - (uint64_t) l;
        // If r is so big that l + r overflows int64_t.
        if (r >= abs_l && (r - abs_l) > (uint64_t) INT64_MAX) return false;
    } else {
        // If r is bigger than int64_t or r + l is bigger than int64_t.
        if (r > (uint64_t) INT64_MAX || (uint64_t) INT64_MAX - r < (uint64_t) l) return false;
    }
    *out = (int64_t) ((uint64_t) l + r);
    return true;
}

static inline bool checked_sub_i64(int64_t l, uint64_t r, int64_t* out) {
    const uint64_t min_abs = (uint64_t) INT64_MAX + 1ULL;
    if (l < 0) {
        uint64_t abs_l = 0ULL - (uint64_t) l;
        // Check if (-l) + r exceeds -INT64_MIN.
        if (r > min_abs - abs_l) return false;
    } else {
        // Check if r - l exceeds -INT64_MIN.
        if (r > (uint64_t) l && (r - (uint64_t) l) > min_abs) return false;
    }
    *out = (int64_t) ((uint64_t) l - r);
    return true;
}