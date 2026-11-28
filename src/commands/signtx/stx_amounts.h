#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../../constants.h"
#include "../../ergo/tx_ser_full.h"
#include "../../common/safeint.h"
#include "../../sw.h"

typedef struct {
    uint64_t fee;
    uint64_t inputs_erg_sum;
    uint64_t outputs_erg_sum;
    int64_t tokens[TOKEN_MAX_COUNT];
    token_table_t tokens_table;
} sign_transaction_amounts_ctx_t;

static inline void stx_amounts_init(sign_transaction_amounts_ctx_t *ctx) {
    memset(ctx, 0, sizeof(sign_transaction_amounts_ctx_t));
}

static inline uint16_t stx_amounts_add_input(sign_transaction_amounts_ctx_t *ctx, uint64_t value) {
    if (value == 0 || value > (uint64_t) INT64_MAX) {
        return SW_BAD_TOKEN_VALUE;
    }
    uint64_t sum = 0;
    if (!checked_add_u64(ctx->inputs_erg_sum, value, &sum) || sum > (uint64_t) INT64_MAX) {
        return SW_U64_OVERFLOW;
    }
    ctx->inputs_erg_sum = sum;
    return SW_OK;
}

static inline bool stx_amounts_is_erg_balanced(const sign_transaction_amounts_ctx_t *ctx) {
    return ctx->inputs_erg_sum == ctx->outputs_erg_sum;
}

ergo_tx_serializer_input_result_e stx_amounts_add_input_token(
    sign_transaction_amounts_ctx_t *ctx,
    const uint8_t box_id[static ERGO_ID_LEN],
    const uint8_t tn_id[static ERGO_ID_LEN],
    uint64_t value);

ergo_tx_serializer_box_result_e stx_amounts_add_output(sign_transaction_amounts_ctx_t *ctx,
                                                       ergo_tx_serializer_box_type_e type,
                                                       uint64_t value);

ergo_tx_serializer_box_result_e stx_amounts_add_output_token(sign_transaction_amounts_ctx_t *ctx,
                                                             ergo_tx_serializer_box_type_e type,
                                                             const uint8_t id[static ERGO_ID_LEN],
                                                             uint64_t value);

uint8_t stx_amounts_non_zero_tokens_count(const sign_transaction_amounts_ctx_t *ctx);

uint8_t stx_amounts_non_zero_token_index(const sign_transaction_amounts_ctx_t *ctx,
                                         uint8_t zero_index);
