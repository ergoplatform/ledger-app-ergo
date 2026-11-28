//
//  gve.c
//  ErgoTxParser
//
//  Created by Yehor Popovych on 11.08.2021.
//

#include "gve.h"

gve_result_e gve_get_i16(buffer_t *buffer, int16_t *val) {
    int32_t i32;
    gve_result_e res;
    *val = 0;
    if ((res = gve_get_i32(buffer, &i32)) != GVE_OK) return res;
    if (i32 > INT16_MAX || i32 < INT16_MIN) return GVE_ERR_INT_TO_BIG;
    *val = (int16_t) i32;
    return GVE_OK;
}

gve_result_e gve_get_u16(buffer_t *buffer, uint16_t *val) {
    uint64_t u64;
    gve_result_e res;
    *val = 0;
    if ((res = gve_get_u64(buffer, &u64)) != GVE_OK) return res;
    if (u64 > UINT16_MAX) return GVE_ERR_INT_TO_BIG;
    *val = (uint16_t) u64;
    return GVE_OK;
}

gve_result_e gve_get_i32(buffer_t *buffer, int32_t *val) {
    uint64_t u64;
    gve_result_e res;
    *val = 0;
    if ((res = gve_get_u64(buffer, &u64)) != GVE_OK) return res;
    if (u64 > 0xFFFFFFFFULL) return GVE_ERR_INT_TO_BIG;
    *val = zigzag_decode_i32(u64);
    return GVE_OK;
}

gve_result_e gve_get_u32(buffer_t *buffer, uint32_t *val) {
    uint64_t u64;
    gve_result_e res;
    *val = 0;
    if ((res = gve_get_u64(buffer, &u64)) != GVE_OK) return res;
    if (u64 > UINT32_MAX) return GVE_ERR_INT_TO_BIG;
    *val = (uint32_t) u64;
    return GVE_OK;
}

gve_result_e gve_get_i64(buffer_t *buffer, int64_t *val) {
    uint64_t u64;
    gve_result_e res;
    *val = 0;
    if ((res = gve_get_u64(buffer, &u64)) != GVE_OK) return res;
    *val = zigzag_decode_i64(u64);
    return GVE_OK;
}

gve_result_e gve_get_u64(buffer_t *buffer, uint64_t *val) {
    *val = 0;
    uint64_t result = 0;
    uint8_t byte = 0;
    for (size_t shift = 0; shift < 64; shift += 7) {
        gve_result_e res = gve_get_u8(buffer, &byte);
        if (res != GVE_OK) {
            return res;
        }
        if (shift == 63 && byte > 1) {
            return GVE_ERR_INT_TO_BIG;
        }
        result |= (uint64_t) (byte & 0x7FU) << shift;
        if ((byte & 0x80U) == 0) {
            *val = result;
            return GVE_OK;
        }
    }
    return GVE_ERR_INT_TO_BIG;
}

gve_result_e gve_put_u64(rw_buffer_t *buffer, uint64_t val) {
    uint8_t out[10];
    size_t i = 0;
    do {
        uint8_t byte = val & 0x7FU;
        val >>= 7;
        if (val) byte |= 0x80U;
        out[i++] = byte;
    } while (val);
    return rw_buffer_write_bytes(buffer, out, i) ? GVE_OK : GVE_ERR_DATA_SIZE;
}
