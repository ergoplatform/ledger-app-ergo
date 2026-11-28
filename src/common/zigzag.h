//
//  zigzag.h
//  ErgoTxParser
//
//  Created by Yehor Popovych on 11.08.2021.
//

#pragma once

#include <stdint.h>

static inline uint64_t zigzag_encode_i32(int32_t v) {
    uint32_t uv = (uint32_t) v;
    return (uint64_t) ((uv << 1) ^ (0U - (uint32_t) (v < 0)));
}

static inline int32_t zigzag_decode_i32(uint64_t v) {
    uint32_t uv = (uint32_t) v;
    return (int32_t) ((uv >> 1) ^ (0U - (uv & 1U)));
}

static inline uint64_t zigzag_encode_i64(int64_t v) {
    uint64_t uv = (uint64_t) v;
    return (uv << 1) ^ (0ULL - (uint64_t) (v < 0));
}

static inline int64_t zigzag_decode_i64(uint64_t v) {
    return (int64_t) ((v >> 1) ^ (0ULL - (v & 1ULL)));
}
