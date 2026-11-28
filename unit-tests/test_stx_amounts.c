#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include <cmocka.h>

#include "commands/signtx/stx_amounts.h"

static void test_stx_amounts_erg_conservation(void **state) {
    (void) state;

    sign_transaction_amounts_ctx_t ctx;
    stx_amounts_init(&ctx);

    assert_int_equal(stx_amounts_add_input(&ctx, 1000000000ULL), SW_OK);
    assert_false(stx_amounts_is_erg_balanced(&ctx));

    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_TREE, 100000000ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_FEE, 1000000ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_false(stx_amounts_is_erg_balanced(&ctx));

    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_CHANGE, 899000000ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_true(stx_amounts_is_erg_balanced(&ctx));
    assert_int_equal(ctx.fee, 1000000ULL);
}

static void test_stx_amounts_output_exceeds_inputs(void **state) {
    (void) state;

    sign_transaction_amounts_ctx_t ctx;
    stx_amounts_init(&ctx);

    assert_int_equal(stx_amounts_add_input(&ctx, 5000000ULL), SW_OK);
    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_TREE, 4000000ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_TREE, 1000001ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_U64_OVERFLOW);
    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_FEE, 1000001ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_U64_OVERFLOW);
}

static void test_stx_amounts_invalid_erg_values(void **state) {
    (void) state;

    sign_transaction_amounts_ctx_t ctx;
    stx_amounts_init(&ctx);

    assert_int_equal(stx_amounts_add_input(&ctx, 0), SW_BAD_TOKEN_VALUE);
    assert_int_equal(stx_amounts_add_input(&ctx, (uint64_t) INT64_MAX + 1ULL), SW_BAD_TOKEN_VALUE);

    assert_int_equal(stx_amounts_add_input(&ctx, (uint64_t) INT64_MAX), SW_OK);
    assert_int_equal(stx_amounts_add_input(&ctx, 1), SW_U64_OVERFLOW);

    assert_int_equal(stx_amounts_add_output(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_TREE, 0),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_BAD_TOKEN_VALUE);
    assert_int_equal(stx_amounts_add_output(&ctx,
                                            ERGO_TX_SERIALIZER_BOX_TYPE_TREE,
                                            (uint64_t) INT64_MAX + 1ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_BAD_TOKEN_VALUE);
}

static void test_stx_amounts_tokens_net_balance(void **state) {
    (void) state;

    sign_transaction_amounts_ctx_t ctx;
    stx_amounts_init(&ctx);

    uint8_t box_id[ERGO_ID_LEN];
    uint8_t token_id[ERGO_ID_LEN];
    memset(box_id, 0xaa, sizeof(box_id));
    memset(token_id, 0x11, sizeof(token_id));

    assert_int_equal(stx_amounts_add_input_token(&ctx, box_id, token_id, 500),
                     ERGO_TX_SERIALIZER_INPUT_RES_OK);
    assert_int_equal(
        stx_amounts_add_output_token(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_TREE, token_id, 300),
        ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_int_equal(stx_amounts_non_zero_tokens_count(&ctx), 1);
    assert_int_equal(ctx.tokens[0], 200);

    assert_int_equal(
        stx_amounts_add_output_token(&ctx, ERGO_TX_SERIALIZER_BOX_TYPE_CHANGE, token_id, 200),
        ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_int_equal(stx_amounts_non_zero_tokens_count(&ctx), 0);
}

int main() {
    const struct CMUnitTest tests[] = {cmocka_unit_test(test_stx_amounts_erg_conservation),
                                       cmocka_unit_test(test_stx_amounts_output_exceeds_inputs),
                                       cmocka_unit_test(test_stx_amounts_invalid_erg_values),
                                       cmocka_unit_test(test_stx_amounts_tokens_net_balance)};

    return cmocka_run_group_tests(tests, NULL, NULL);
}
