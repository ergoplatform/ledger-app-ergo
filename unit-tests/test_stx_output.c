#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#include <cmocka.h>

#include "commands/signtx/stx_output.h"
#include "sw.h"

static const uint8_t C_TEST_PK[COMPRESSED_PUBLIC_KEY_LEN] = {
    0x03, 0x8b, 0x9f, 0xf8, 0x5d, 0xdd, 0x9f, 0x1e, 0x22, 0x88, 0xfc,
    0x53, 0x9d, 0x39, 0xc7, 0xc4, 0xee, 0xb7, 0xa5, 0x56, 0xf4, 0xd8,
    0x11, 0xcb, 0x73, 0x99, 0x64, 0x18, 0xde, 0x5a, 0xbd, 0xcb, 0x2a};

static void test_stx_output_p2pk_variants(void **state) {
    (void) state;

    token_table_t table = {0};

    // v0 inline P2PK
    {
        sign_transaction_output_info_ctx_t ctx;
        stx_output_info_init(&ctx, 1000000ULL, &table);
        uint8_t tree[36] = {0x00, 0x08, 0xcd};
        memcpy(tree + 3, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
        assert_int_equal(stx_output_info_add_tree_chunk(&ctx, tree, sizeof(tree), true), SW_OK);
        assert_int_equal(stx_output_info_type(&ctx), SIGN_TRANSACTION_OUTPUT_INFO_TYPE_ADDRESS);
        assert_memory_equal(ctx.public_key, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
    }

    // v1 inline P2PK with size
    {
        sign_transaction_output_info_ctx_t ctx;
        stx_output_info_init(&ctx, 1000000ULL, &table);
        uint8_t tree[37] = {0x09, 0x23, 0x08, 0xcd};
        memcpy(tree + 4, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
        assert_int_equal(stx_output_info_add_tree_chunk(&ctx, tree, sizeof(tree), true), SW_OK);
        assert_int_equal(stx_output_info_type(&ctx), SIGN_TRANSACTION_OUTPUT_INFO_TYPE_ADDRESS);
        assert_memory_equal(ctx.public_key, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
    }

    // v3 segregated P2PK with size
    {
        sign_transaction_output_info_ctx_t ctx;
        stx_output_info_init(&ctx, 1000000ULL, &table);
        uint8_t tree[40] = {0x1b, 0x26, 0x01, 0x08, 0xcd};
        memcpy(tree + 5, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
        tree[38] = 0x73;
        tree[39] = 0x00;
        assert_int_equal(stx_output_info_add_tree_chunk(&ctx, tree, sizeof(tree), true), SW_OK);
        assert_int_equal(stx_output_info_type(&ctx), SIGN_TRANSACTION_OUTPUT_INFO_TYPE_ADDRESS);
        assert_memory_equal(ctx.public_key, C_TEST_PK, COMPRESSED_PUBLIC_KEY_LEN);
    }

    // Non-P2PK script falls back to SCRIPT
    {
        sign_transaction_output_info_ctx_t ctx;
        stx_output_info_init(&ctx, 1000000ULL, &table);
        uint8_t script[4] = {0x00, 0x7f, 0x01, 0x02};
        assert_int_equal(stx_output_info_add_tree_chunk(&ctx, script, sizeof(script), true), SW_OK);
        assert_int_equal(stx_output_info_type(&ctx), SIGN_TRANSACTION_OUTPUT_INFO_TYPE_SCRIPT);
    }
}

static void test_stx_output_add_token_validation(void **state) {
    (void) state;

    token_table_t table = {0};
    uint8_t token_id[ERGO_ID_LEN];
    memset(token_id, 0x22, sizeof(token_id));
    assert_int_equal(token_table_add_token(&table, token_id), 0);

    sign_transaction_output_info_ctx_t ctx;
    stx_output_info_init(&ctx, 1000000ULL, &table);

    assert_int_equal(stx_output_info_add_token(&ctx, token_id, 0),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_BAD_TOKEN_VALUE);
    assert_int_equal(stx_output_info_add_token(&ctx, token_id, (uint64_t) INT64_MAX + 1ULL),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_BAD_TOKEN_VALUE);
    assert_int_equal(stx_output_info_add_token(&ctx, token_id, 100),
                     ERGO_TX_SERIALIZER_BOX_RES_OK);
    assert_int_equal(stx_output_info_add_token(&ctx, token_id, 200),
                     ERGO_TX_SERIALIZER_BOX_RES_ERR_BAD_TOKEN_VALUE);
    assert_int_equal(stx_output_info_used_tokens_count(&ctx), 1);
}

int main() {
    const struct CMUnitTest tests[] = {cmocka_unit_test(test_stx_output_p2pk_variants),
                                       cmocka_unit_test(test_stx_output_add_token_validation)};

    return cmocka_run_group_tests(tests, NULL, NULL);
}
