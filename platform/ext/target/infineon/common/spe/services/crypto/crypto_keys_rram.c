/*
 * (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* The platform provides crypto_keys_rram.h describing the built-in keys (IAK
 * private, IAK public, HUK). For each key it defines the RRAM address and the
 * stored size via IFX_CRYPTO_KEYS_<KEY>_ADDR and
 * IFX_CRYPTO_KEYS_<KEY>_STORED_SIZE, plus its metadata (KEY_BITS / KEY_LEN /
 * ALGORITHM / TYPE). Whether the keys sit in a single contiguous block or at
 * independent addresses is the platform's concern; this file only reads the
 * addresses and sizes it is given.
 *
 * \ref ifx_assets_rram_read_asset reads and validates each key, expecting the
 * key material to be immediately followed by its 4-byte CRC32.
 */

#include <string.h>
#include "crypto_keys_rram.h"
#include "ifx_assets_rram.h"
#include "mbedtls/platform_util.h"
#include "tfm_builtin_key_ids.h"
#include "tfm_builtin_key_loader.h"
#include "tfm_plat_crypto_keys.h"
#include "coverity_check.h"

#ifdef TFM_PARTITION_INITIAL_ATTESTATION
#include "psa_manifest/pid.h"
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */

#define NUMBER_OF_ELEMENTS_OF(x) sizeof(x)/sizeof(*x)

#define MAPPED_TZ_NS_AGENT_DEFAULT_CLIENT_ID      0xaaaa7fffU
#define MAPPED_MAILBOX_NS_AGENT_DEFAULT_CLIENT_ID 0xaaaaffffU
#define TFM_TZ_NS_PARTITION_ID                    MAPPED_TZ_NS_AGENT_DEFAULT_CLIENT_ID
#define TFM_MBOX_NS_PARTITION_ID                  MAPPED_MAILBOX_NS_AGENT_DEFAULT_CLIENT_ID

static enum tfm_plat_err_t ifx_plat_get_huk(const void *ctx,
                                            uint8_t *buf, size_t buf_len,
                                            size_t *key_len,
                                            psa_key_bits_t *key_bits,
                                            psa_algorithm_t *algorithm,
                                            psa_key_type_t *type)
{
    size_t my_key_len = IFX_CRYPTO_KEYS_HUK_STORED_SIZE;
    (void)ctx;

    if (buf_len < my_key_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

#ifdef IFX_CRYPTO_KEYS_MOCK_HUK_VALUE
    /* IMPROVEMENT: (MXSV2BOOT-5196) the HUK is not yet provisioned in
     * hardware, so its region is empty. Return the fixed key
     * IFX_CRYPTO_KEYS_MOCK_HUK_VALUE provided by the platform's
     * crypto_keys_rram.h. Remove this block once the platform stops
     * defining IFX_CRYPTO_KEYS_MOCK_HUK_VALUE to restore RRAM reads. */
    static const uint8_t mock_huk[] = IFX_CRYPTO_KEYS_MOCK_HUK_VALUE;
    if (sizeof(mock_huk) < my_key_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }
    (void)memcpy(buf, mock_huk, my_key_len);
#else /* IFX_CRYPTO_KEYS_MOCK_HUK_VALUE */
    int32_t err = ifx_assets_rram_read_asset(IFX_CRYPTO_KEYS_HUK_ADDR, buf, my_key_len);
    if (err != ARM_DRIVER_OK) {
        /* buf may already hold key bytes read before the integrity check failed. */
        mbedtls_platform_zeroize(buf, my_key_len);
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }
#endif /* IFX_CRYPTO_KEYS_MOCK_HUK_VALUE */

    *key_bits = IFX_CRYPTO_KEYS_HUK_KEY_BITS;
    *key_len = IFX_CRYPTO_KEYS_HUK_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_HUK_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_HUK_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
}

#ifdef TFM_PARTITION_INITIAL_ATTESTATION
static enum tfm_plat_err_t ifx_plat_get_iak_priv(const void *ctx,
                                                 uint8_t *buf, size_t buf_len,
                                                 size_t *key_len,
                                                 psa_key_bits_t *key_bits,
                                                 psa_algorithm_t *algorithm,
                                                 psa_key_type_t *type)
{
    int32_t err;
    size_t my_key_len = IFX_CRYPTO_KEYS_IAK_PRIVATE_STORED_SIZE;
    (void)ctx;

    if (buf_len < my_key_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    err = ifx_assets_rram_read_asset(IFX_CRYPTO_KEYS_IAK_PRIVATE_ADDR, buf, my_key_len);
    if (err != ARM_DRIVER_OK) {
        /* buf may already hold key bytes read before the integrity check failed. */
        mbedtls_platform_zeroize(buf, my_key_len);
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    *key_bits = IFX_CRYPTO_KEYS_IAK_PRIVATE_KEY_BITS;
    *key_len = IFX_CRYPTO_KEYS_IAK_PRIVATE_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_IAK_PRIVATE_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_IAK_PRIVATE_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
}

#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
/* The ML-DSA IAK is a 32-byte seed (FIPS 204 xi); the crypto driver expands
 * the key pair from it on import, so no public key is stored. */
static enum tfm_plat_err_t ifx_plat_get_iak_mldsa_seed(const void *ctx,
                                                       uint8_t *buf, size_t buf_len,
                                                       size_t *key_len,
                                                       psa_key_bits_t *key_bits,
                                                       psa_algorithm_t *algorithm,
                                                       psa_key_type_t *type)
{
#ifdef IFX_ATTEST_MLDSA_MOCK_SEED
    static const uint8_t ifx_mldsa_iak_seed[PSA_ML_DSA_KEY_PAIR_EXPORT_SIZE] = {
        0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
        0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f,
        0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
        0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f,
    };
    (void)ctx;

    if (buf_len < sizeof(ifx_mldsa_iak_seed)) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    (void)memcpy(buf, ifx_mldsa_iak_seed, sizeof(ifx_mldsa_iak_seed));

    *key_bits = ATTEST_MLDSA_KEY_SIZE;
    *key_len = sizeof(ifx_mldsa_iak_seed);
    *algorithm = PSA_ALG_ML_DSA;
    *type = PSA_KEY_TYPE_ML_DSA_KEY_PAIR;

    return TFM_PLAT_ERR_SUCCESS;
#else /* IFX_ATTEST_MLDSA_MOCK_SEED */
    int32_t err;
    size_t my_key_len = IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_STORED_SIZE;
    (void)ctx;

    if (buf_len < my_key_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    err = ifx_assets_rram_read_asset(IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ADDR,
                                     buf, my_key_len);
    if (err != ARM_DRIVER_OK) {
        /* buf may already hold seed bytes read before the integrity check failed. */
        mbedtls_platform_zeroize(buf, my_key_len);
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    *key_bits = IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_BITS;
    *key_len = IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
#endif /* IFX_ATTEST_MLDSA_MOCK_SEED */
}
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

static enum tfm_plat_err_t ifx_plat_get_iak_pub(const void *ctx,
                                                uint8_t *buf, size_t buf_len,
                                                size_t *key_len,
                                                psa_key_bits_t *key_bits,
                                                psa_algorithm_t *algorithm,
                                                psa_key_type_t *type)
{
    int32_t err;
    size_t my_key_len = IFX_CRYPTO_KEYS_IAK_PUBLIC_STORED_SIZE;
    (void)ctx;

    if (buf_len < my_key_len) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    err = ifx_assets_rram_read_asset(IFX_CRYPTO_KEYS_IAK_PUBLIC_ADDR, buf, my_key_len);
    if (err != ARM_DRIVER_OK) {
        /* buf may already hold key bytes read before the integrity check failed. */
        mbedtls_platform_zeroize(buf, my_key_len);
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    *key_bits = IFX_CRYPTO_KEYS_IAK_PUBLIC_KEY_BITS;
    TFM_COVERITY_DEVIATE_LINE(MISRA_C_2023_Rule_12_1, "PSA_KEY_EXPORT_ECC_PUBLIC_KEY_MAX_SIZE() defined externally, cannot change it")
    *key_len = IFX_CRYPTO_KEYS_IAK_PUBLIC_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_IAK_PUBLIC_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_IAK_PUBLIC_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
}

/**
 * @brief Table describing per-user key policy for the IAK
 *
 */
static const tfm_plat_builtin_key_per_user_policy_t g_iak_per_user_policy[] = {
    { .user = TFM_SP_INITIAL_ATTESTATION, .usage = PSA_KEY_USAGE_SIGN_HASH },
#ifdef TEST_S_ATTESTATION
    { .user = TFM_SP_SECURE_TEST_PARTITION, .usage = PSA_KEY_USAGE_VERIFY_HASH },
#endif /* TEST_S_ATTESTATION */
#ifdef TEST_NS_ATTESTATION
    { .user = TFM_TZ_NS_PARTITION_ID, .usage = PSA_KEY_USAGE_VERIFY_HASH },
    { .user = TFM_MBOX_NS_PARTITION_ID, .usage = PSA_KEY_USAGE_VERIFY_HASH },
#endif /* TEST_NS_ATTESTATION */
};
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */

/**
 * @brief Table describing per-key user policies
 *
 */
static const tfm_plat_builtin_key_policy_t g_builtin_keys_policy[] = {
    { .key_id = TFM_BUILTIN_KEY_ID_HUK,
      .per_user_policy = 0,
      .usage = PSA_KEY_USAGE_DERIVE },
#ifdef TFM_PARTITION_INITIAL_ATTESTATION
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_PRIV,
      .per_user_policy = NUMBER_OF_ELEMENTS_OF(g_iak_per_user_policy),
      .policy_ptr = g_iak_per_user_policy },
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_PUB,
      .per_user_policy = 0,
      .usage = PSA_KEY_USAGE_VERIFY_HASH },
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED,
      .per_user_policy = NUMBER_OF_ELEMENTS_OF(g_iak_per_user_policy),
      .policy_ptr = g_iak_per_user_policy },
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */
};

/**
 * @brief Table describing the builtin-in keys (platform keys) available in the platform. Note
 *        that to bind the keys to the tfm_builtin_key_loader driver, the lifetime must be
 *        explicitly set to the one associated to the driver, i.e. TFM_BUILTIN_KEY_LOADER_LIFETIME
 */
TFM_COVERITY_DEVIATE_BLOCK(MISRA_C_2023_Rule_12_1, "PSA_KEY_LIFETIME_FROM_PERSISTENCE_AND_LOCATION() defined externally, cannot change it")
static const tfm_plat_builtin_key_descriptor_t g_builtin_keys_desc[] = {
    { .key_id = TFM_BUILTIN_KEY_ID_HUK,
      .slot_number = TFM_BUILTIN_KEY_SLOT_HUK,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_huk,
      .loader_key_ctx = NULL,
    },
#ifdef TFM_PARTITION_INITIAL_ATTESTATION
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_PRIV,
      .slot_number = TFM_BUILTIN_KEY_SLOT_ATTEST_PRIV,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak_priv,
      .loader_key_ctx = NULL,
    },
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED,
      .slot_number = TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak_mldsa_seed,
      .loader_key_ctx = NULL,
    },
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
    { .key_id = TFM_BUILTIN_KEY_ID_ATTEST_PUB,
      .slot_number = TFM_BUILTIN_KEY_SLOT_ATTEST_PUB,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak_pub,
      .loader_key_ctx = NULL,
    },
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */
};
TFM_COVERITY_BLOCK_END(MISRA_C_2023_Rule_12_1)

size_t tfm_plat_builtin_key_get_policy_table_ptr(const tfm_plat_builtin_key_policy_t *desc_ptr[])
{
    *desc_ptr = &g_builtin_keys_policy[0];
    return NUMBER_OF_ELEMENTS_OF(g_builtin_keys_policy);
}

size_t tfm_plat_builtin_key_get_desc_table_ptr(const tfm_plat_builtin_key_descriptor_t *desc_ptr[])
{
    *desc_ptr = &g_builtin_keys_desc[0];
    return NUMBER_OF_ELEMENTS_OF(g_builtin_keys_desc);
}
