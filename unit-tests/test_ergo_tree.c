#include <stdarg.h>
#include <stddef.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdbool.h>

#include <string.h>

#include <cmocka.h>

#include "ergo/ergo_tree.h"

static const uint8_t C_TEST_COMPRESSED_PK[COMPRESSED_PUBLIC_KEY_LEN] = {
    0x03, 0x8b, 0x9f, 0xf8, 0x5d, 0xdd, 0x9f, 0x1e, 0x22, 0x88, 0xfc,
    0x53, 0x9d, 0x39, 0xc7, 0xc4, 0xee, 0xb7, 0xa5, 0x56, 0xf4, 0xd8,
    0x11, 0xcb, 0x73, 0x99, 0x64, 0x18, 0xde, 0x5a, 0xbd, 0xcb, 0x2a};

static void test_ergo_tree_generate_p2pk(void **state) {
    (void) state;

    const uint8_t raw_public_key[PUBLIC_KEY_LEN] = {
        0x04, 0x8b, 0x9f, 0xf8, 0x5d, 0xdd, 0x9f, 0x1e, 0x22, 0x88, 0xfc, 0x53, 0x9d,
        0x39, 0xc7, 0xc4, 0xee, 0xb7, 0xa5, 0x56, 0xf4, 0xd8, 0x11, 0xcb, 0x73, 0x99,
        0x64, 0x18, 0xde, 0x5a, 0xbd, 0xcb, 0x2a, 0xfa, 0x2d, 0x53, 0x17, 0x16, 0x0a,
        0x59, 0x50, 0x0f, 0x5d, 0x31, 0xfa, 0xe8, 0x6b, 0xce, 0xe9, 0xab, 0x1a, 0x60,
        0x53, 0xa1, 0x1d, 0x53, 0x5d, 0x2d, 0x04, 0x3c, 0xe5, 0xcf, 0xf1, 0x0a, 0xe7};
    uint8_t tree[ERGO_TREE_P2PK_LEN] = {0};
    ergo_tree_generate_p2pk(raw_public_key, tree);
    uint8_t expected[ERGO_TREE_P2PK_LEN] = {0x00, 0x08, 0xcd, 0x03, 0x8b, 0x9f, 0xf8, 0x5d, 0xdd,
                                            0x9f, 0x1e, 0x22, 0x88, 0xfc, 0x53, 0x9d, 0x39, 0xc7,
                                            0xc4, 0xee, 0xb7, 0xa5, 0x56, 0xf4, 0xd8, 0x11, 0xcb,
                                            0x73, 0x99, 0x64, 0x18, 0xde, 0x5a, 0xbd, 0xcb, 0x2a};
    assert_memory_equal(tree, expected, sizeof(expected));
}

static void test_ergo_tree_miners_fee_tree_mainnet(void **state) {
    (void) state;

    bool is_mainnet = true;
    const uint8_t *tree;
    size_t size;
    ergo_tree_miners_fee_tree(is_mainnet, &tree, &size);
    uint8_t expected[105] = {
        0x10, 0x05, 0x04, 0x00, 0x04, 0x00, 0x0e, 0x36, 0x10, 0x02, 0x04, 0xa0, 0x0b, 0x08, 0xcd,
        0x02, 0x79, 0xbe, 0x66, 0x7e, 0xf9, 0xdc, 0xbb, 0xac, 0x55, 0xa0, 0x62, 0x95, 0xce, 0x87,
        0x0b, 0x07, 0x02, 0x9b, 0xfc, 0xdb, 0x2d, 0xce, 0x28, 0xd9, 0x59, 0xf2, 0x81, 0x5b, 0x16,
        0xf8, 0x17, 0x98, 0xea, 0x02, 0xd1, 0x92, 0xa3, 0x9a, 0x8c, 0xc7, 0xa7, 0x01, 0x73, 0x00,
        0x73, 0x01, 0x10, 0x01, 0x02, 0x04, 0x02, 0xd1, 0x96, 0x83, 0x03, 0x01, 0x93, 0xa3, 0x8c,
        0xc7, 0xb2, 0xa5, 0x73, 0x00, 0x00, 0x01, 0x93, 0xc2, 0xb2, 0xa5, 0x73, 0x01, 0x00, 0x74,
        0x73, 0x02, 0x73, 0x03, 0x83, 0x01, 0x08, 0xcd, 0xee, 0xac, 0x93, 0xb1, 0xa5, 0x73, 0x04};
    assert_int_equal(size, sizeof(expected));
    assert_memory_equal(tree, expected, sizeof(expected));
}

static void test_ergo_tree_miners_fee_tree_testnet(void **state) {
    (void) state;

    bool is_mainnet = false;
    const uint8_t *tree;
    size_t size;
    ergo_tree_miners_fee_tree(is_mainnet, &tree, &size);
    uint8_t expected[105] = {
        0x10, 0x05, 0x04, 0x00, 0x04, 0x00, 0x0e, 0x36, 0x10, 0x02, 0x04, 0xa0, 0x0b, 0x08, 0xcd,
        0x02, 0x79, 0xbe, 0x66, 0x7e, 0xf9, 0xdc, 0xbb, 0xac, 0x55, 0xa0, 0x62, 0x95, 0xce, 0x87,
        0x0b, 0x07, 0x02, 0x9b, 0xfc, 0xdb, 0x2d, 0xce, 0x28, 0xd9, 0x59, 0xf2, 0x81, 0x5b, 0x16,
        0xf8, 0x17, 0x98, 0xea, 0x02, 0xd1, 0x92, 0xa3, 0x9a, 0x8c, 0xc7, 0xa7, 0x01, 0x73, 0x00,
        0x73, 0x01, 0x10, 0x01, 0x02, 0x04, 0x02, 0xd1, 0x96, 0x83, 0x03, 0x01, 0x93, 0xa3, 0x8c,
        0xc7, 0xb2, 0xa5, 0x73, 0x00, 0x00, 0x01, 0x93, 0xc2, 0xb2, 0xa5, 0x73, 0x01, 0x00, 0x74,
        0x73, 0x02, 0x73, 0x03, 0x83, 0x01, 0x08, 0xcd, 0xee, 0xac, 0x93, 0xb1, 0xa5, 0x73, 0x04};
    assert_int_equal(size, sizeof(expected));
    assert_memory_equal(tree, expected, sizeof(expected));
}

static void test_ergo_tree_parse_p2pk_v0_inline(void **state) {
    (void) state;

    uint8_t tree[36] = {0x00, 0x08, 0xcd};
    memcpy(tree + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);

    uint8_t pk[COMPRESSED_PUBLIC_KEY_LEN] = {0};
    assert_true(ergo_tree_parse_p2pk(tree, sizeof(tree), pk));
    assert_memory_equal(pk, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
}

static void test_ergo_tree_parse_p2pk_with_size_versions(void **state) {
    (void) state;

    const uint8_t headers[] = {0x08, 0x09, 0x0a, 0x0b};
    for (size_t i = 0; i < sizeof(headers); i++) {
        uint8_t tree[37] = {headers[i], 0x23, 0x08, 0xcd};
        memcpy(tree + 4, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);

        uint8_t pk[COMPRESSED_PUBLIC_KEY_LEN] = {0};
        assert_true(ergo_tree_parse_p2pk(tree, sizeof(tree), pk));
        assert_memory_equal(pk, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    }
}

static void test_ergo_tree_parse_p2pk_segregated(void **state) {
    (void) state;

    // v0 segregated constant without size flag: 10 01 08 cd <pk> 73 00
    uint8_t v0_seg[39] = {0x10, 0x01, 0x08, 0xcd};
    memcpy(v0_seg + 4, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    v0_seg[37] = 0x73;
    v0_seg[38] = 0x00;
    uint8_t pk[COMPRESSED_PUBLIC_KEY_LEN] = {0};
    assert_true(ergo_tree_parse_p2pk(v0_seg, sizeof(v0_seg), pk));
    assert_memory_equal(pk, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);

    // v0 with 0 segregated constants: 10 00 08 cd <pk>
    uint8_t v0_zero_const[37] = {0x10, 0x00, 0x08, 0xcd};
    memcpy(v0_zero_const + 4, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    memset(pk, 0, sizeof(pk));
    assert_true(ergo_tree_parse_p2pk(v0_zero_const, sizeof(v0_zero_const), pk));
    assert_memory_equal(pk, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);

    // v0/v1/v2/v3 segregated constant with size flag: {18,19,1a,1b} 26 01 08 cd <pk> 73 00
    const uint8_t headers[] = {0x18, 0x19, 0x1a, 0x1b};
    for (size_t i = 0; i < sizeof(headers); i++) {
        uint8_t tree[40] = {headers[i], 0x26, 0x01, 0x08, 0xcd};
        memcpy(tree + 5, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
        tree[38] = 0x73;
        tree[39] = 0x00;

        memset(pk, 0, sizeof(pk));
        assert_true(ergo_tree_parse_p2pk(tree, sizeof(tree), pk));
        assert_memory_equal(pk, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    }
}

static void test_ergo_tree_parse_p2pk_invalid(void **state) {
    (void) state;

    uint8_t pk[COMPRESSED_PUBLIC_KEY_LEN] = {0};

    // NULL and short buffer
    assert_false(ergo_tree_parse_p2pk(NULL, 36, pk));
    uint8_t short_tree[35] = {0x00, 0x08, 0xcd};
    assert_false(ergo_tree_parse_p2pk(short_tree, sizeof(short_tree), pk));

    // v1 / v3 without mandatory size flag
    uint8_t v1_no_size[36] = {0x01, 0x08, 0xcd};
    memcpy(v1_no_size + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    assert_false(ergo_tree_parse_p2pk(v1_no_size, sizeof(v1_no_size), pk));

    uint8_t v3_no_size[36] = {0x03, 0x08, 0xcd};
    memcpy(v3_no_size + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    assert_false(ergo_tree_parse_p2pk(v3_no_size, sizeof(v3_no_size), pk));

    // Unsupported version (v4) and reserved header bits
    uint8_t v4_tree[37] = {0x0c, 0x23, 0x08, 0xcd};
    memcpy(v4_tree + 4, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    assert_false(ergo_tree_parse_p2pk(v4_tree, sizeof(v4_tree), pk));

    uint8_t reserved_bit_tree[36] = {0x20, 0x08, 0xcd};
    memcpy(reserved_bit_tree + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    assert_false(ergo_tree_parse_p2pk(reserved_bit_tree, sizeof(reserved_bit_tree), pk));

    // Mismatched body size VLQ
    uint8_t bad_size[37] = {0x09, 0x24, 0x08, 0xcd};
    memcpy(bad_size + 4, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    assert_false(ergo_tree_parse_p2pk(bad_size, sizeof(bad_size), pk));

    // Trailing byte
    uint8_t trailing[37] = {0x00, 0x08, 0xcd};
    memcpy(trailing + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    trailing[36] = 0x00;
    assert_false(ergo_tree_parse_p2pk(trailing, sizeof(trailing), pk));

    // Bad compressed pubkey prefix (0x04)
    uint8_t bad_pk[36] = {0x00, 0x08, 0xcd};
    memcpy(bad_pk + 3, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    bad_pk[3] = 0x04;
    assert_false(ergo_tree_parse_p2pk(bad_pk, sizeof(bad_pk), pk));

    // Segregated constant with wrong placeholder index
    uint8_t bad_placeholder[40] = {0x1b, 0x26, 0x01, 0x08, 0xcd};
    memcpy(bad_placeholder + 5, C_TEST_COMPRESSED_PK, COMPRESSED_PUBLIC_KEY_LEN);
    bad_placeholder[38] = 0x73;
    bad_placeholder[39] = 0x01;
    assert_false(ergo_tree_parse_p2pk(bad_placeholder, sizeof(bad_placeholder), pk));
}

int main() {
    const struct CMUnitTest tests[] = {
        cmocka_unit_test(test_ergo_tree_generate_p2pk),
        cmocka_unit_test(test_ergo_tree_miners_fee_tree_mainnet),
        cmocka_unit_test(test_ergo_tree_miners_fee_tree_testnet),
        cmocka_unit_test(test_ergo_tree_parse_p2pk_v0_inline),
        cmocka_unit_test(test_ergo_tree_parse_p2pk_with_size_versions),
        cmocka_unit_test(test_ergo_tree_parse_p2pk_segregated),
        cmocka_unit_test(test_ergo_tree_parse_p2pk_invalid)};

    return cmocka_run_group_tests(tests, NULL, NULL);
}
