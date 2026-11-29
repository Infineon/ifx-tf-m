/*
 * (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#include "tfm_utils.h"
#include "crypto_keys_flash.h"
#include "psa_manifest/pid.h"
#include "tfm_builtin_key_ids.h"
#include "tfm_builtin_key_loader.h"
#include "tfm_plat_crypto_keys.h"
#include "coverity_check.h"
#include "ifx_spe_config.h"

#include <string.h>
#include <stdbool.h>

#if defined(TEST_NS_ATTESTATION) || \
    (defined(PSA_API_TEST_INITIAL_ATTESTATION) && defined(SYMMETRIC_INITIAL_ATTESTATION))
/* The NS attestation test client is mapped to the TZ NS agent default client ID. */
#define MAPPED_TZ_NS_AGENT_DEFAULT_CLIENT_ID 0xaaaa7fffU
#endif /* TEST_NS_ATTESTATION || (PSA_API_TEST_INITIAL_ATTESTATION && SYMMETRIC_INITIAL_ATTESTATION) */

#ifdef TEST_NS_ATTESTATION
#define IFX_IAK_TEST_NS_PARTITION_ID         MAPPED_TZ_NS_AGENT_DEFAULT_CLIENT_ID
#endif /* TEST_NS_ATTESTATION */

#if defined(PSA_API_TEST_INITIAL_ATTESTATION) && defined(SYMMETRIC_INITIAL_ATTESTATION)
#define IFX_IAK_PSA_API_TEST_NS_PARTITION_ID MAPPED_TZ_NS_AGENT_DEFAULT_CLIENT_ID
#endif /* PSA_API_TEST_INITIAL_ATTESTATION && SYMMETRIC_INITIAL_ATTESTATION */

static inline bool ifx_is_key_empty(const uint8_t *key_data, size_t key_len) {
    uint8_t sum = 0;
    for (size_t i = 0; i < key_len; ++i) {
        sum |= key_data[i];
    }
    return (sum == 0u);
}

static enum tfm_plat_err_t ifx_plat_get_huk(const void *ctx,
                                            uint8_t *buf, size_t buf_len,
                                            size_t *key_len,
                                            psa_key_bits_t *key_bits,
                                            psa_algorithm_t *algorithm,
                                            psa_key_type_t *type)
{
    size_t key_size = IFX_CRYPTO_KEYS_HUK_STORED_SIZE;
    (void)ctx;

    if (buf_len < key_size) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    /* Perform minimal check for empty (zero) key as empty key is not valid.
     * Empty key indicates that key was not provisioned. */
    if (ifx_is_key_empty(IFX_CRYPTO_KEYS_HUK_ADDR, key_size)) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    (void)memcpy(buf, IFX_CRYPTO_KEYS_HUK_ADDR, key_size);

    *key_bits = IFX_CRYPTO_KEYS_HUK_KEY_BITS;
    *key_len = IFX_CRYPTO_KEYS_HUK_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_HUK_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_HUK_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
}

#ifdef TFM_PARTITION_INITIAL_ATTESTATION
static enum tfm_plat_err_t ifx_plat_get_iak(const void *ctx,
                                            uint8_t *buf, size_t buf_len,
                                            size_t *key_len,
                                            psa_key_bits_t *key_bits,
                                            psa_algorithm_t *algorithm,
                                            psa_key_type_t *type)
{
    size_t key_size;
    (void)ctx;

#if IFX_MULTIPLE_IAK_KEY_TYPES
    /* Key type defines the IAK location and size, so check it first */
    if (IFX_CRYPTO_KEYS_IAK_IS_VALID(IFX_CRYPTO_KEYS_IAK_KEY_TYPE) == false) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }
#endif /* IFX_MULTIPLE_IAK_KEY_TYPES */

    key_size = IFX_CRYPTO_KEYS_IAK_STORED_SIZE;

    if (buf_len < key_size) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    /* Perform minimal check for empty (zero) key as empty key is not valid.
     * Empty key indicates that key was not provisioned. */
    if (ifx_is_key_empty(IFX_CRYPTO_KEYS_IAK_ADDR, key_size)) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    (void)memcpy(buf, IFX_CRYPTO_KEYS_IAK_ADDR, key_size);

#if IFX_MULTIPLE_IAK_KEY_TYPES
    *key_bits = IFX_CRYPTO_KEYS_IAK_KEY_BITS_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
    *key_len = IFX_CRYPTO_KEYS_IAK_KEY_LEN_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
    *algorithm = IFX_CRYPTO_KEYS_IAK_ALGORITHM_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
    *type = IFX_CRYPTO_KEYS_IAK_TYPE_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
#else /* IFX_MULTIPLE_IAK_KEY_TYPES */
    *key_bits = IFX_CRYPTO_KEYS_IAK_KEY_BITS;
    *key_len = IFX_CRYPTO_KEYS_IAK_KEY_LEN;
    *algorithm = IFX_CRYPTO_KEYS_IAK_ALGORITHM;
    *type = IFX_CRYPTO_KEYS_IAK_TYPE;
#endif /* IFX_MULTIPLE_IAK_KEY_TYPES */

    return TFM_PLAT_ERR_SUCCESS;
}

#ifdef IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE
static enum tfm_plat_err_t ifx_plat_get_iak_pub(const void *ctx,
                                                uint8_t *buf, size_t buf_len,
                                                size_t *key_len,
                                                psa_key_bits_t *key_bits,
                                                psa_algorithm_t *algorithm,
                                                psa_key_type_t *type)
{
    size_t key_size;
    (void)ctx;

    /* Key type defines the public key size and its parameters */
    if (IFX_CRYPTO_KEYS_IAK_IS_VALID(IFX_CRYPTO_KEYS_IAK_KEY_TYPE) == false) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    key_size = IFX_CRYPTO_KEYS_IAK_PUBLIC_STORED_SIZE;

    if (buf_len < key_size) {
        return TFM_PLAT_ERR_INVALID_INPUT;
    }

    /* Empty key indicates that public key was not provisioned */
    if (ifx_is_key_empty(IFX_CRYPTO_KEYS_IAK_PUBLIC_ADDR, key_size)) {
        return TFM_PLAT_ERR_SYSTEM_ERR;
    }

    (void)memcpy(buf, IFX_CRYPTO_KEYS_IAK_PUBLIC_ADDR, key_size);

    *key_bits = IFX_CRYPTO_KEYS_IAK_KEY_BITS_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
    *key_len = key_size;
    *algorithm = IFX_CRYPTO_KEYS_IAK_ALGORITHM_BY_TYPE(IFX_CRYPTO_KEYS_IAK_KEY_TYPE);
    *type = IFX_CRYPTO_KEYS_IAK_PUBLIC_TYPE;

    return TFM_PLAT_ERR_SUCCESS;
}
#endif /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */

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
    /* IMPROVEMENT: (TFM-4896, TFM-4897) Read the device-provisioned ML-DSA
     * attestation seed. */
    (void)ctx;
    (void)buf;
    (void)buf_len;
    (void)key_len;
    (void)key_bits;
    (void)algorithm;
    (void)type;

    return TFM_PLAT_ERR_UNSUPPORTED;
#endif /* IFX_ATTEST_MLDSA_MOCK_SEED */
}
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

/**
 * @brief Table describing per-user key policy for the IAK
 *
 */
static const tfm_plat_builtin_key_per_user_policy_t g_iak_per_user_policy[] = {
#ifdef SYMMETRIC_INITIAL_ATTESTATION
    { .user = TFM_SP_INITIAL_ATTESTATION,
      .usage = PSA_KEY_USAGE_SIGN_HASH | PSA_KEY_USAGE_EXPORT },
#else
    { .user = TFM_SP_INITIAL_ATTESTATION, .usage = PSA_KEY_USAGE_SIGN_HASH },
#endif /* SYMMETRIC_INITIAL_ATTESTATION */
#ifdef TEST_S_ATTESTATION
    { .user = TFM_SP_SECURE_TEST_PARTITION, .usage = PSA_KEY_USAGE_VERIFY_HASH },
#endif /* TEST_S_ATTESTATION */
#ifdef TEST_NS_ATTESTATION
    { .user = IFX_IAK_TEST_NS_PARTITION_ID, .usage = PSA_KEY_USAGE_VERIFY_HASH },
#endif /* TEST_NS_ATTESTATION */
#if defined(PSA_API_TEST_INITIAL_ATTESTATION) && defined(SYMMETRIC_INITIAL_ATTESTATION)
    { .user = IFX_IAK_PSA_API_TEST_NS_PARTITION_ID, .usage = PSA_KEY_USAGE_VERIFY_MESSAGE },
#endif /* PSA_API_TEST_INITIAL_ATTESTATION && SYMMETRIC_INITIAL_ATTESTATION */
};
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */

/**
 * @brief Table describing per-key user policies
 *
 */
static const tfm_plat_builtin_key_policy_t g_builtin_keys_policy[] = {
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_HUK,
      .per_user_policy = 0,
      .usage = PSA_KEY_USAGE_DERIVE },
#ifdef TFM_PARTITION_INITIAL_ATTESTATION
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_PRIV,
      .per_user_policy = ARRAY_SIZE(g_iak_per_user_policy),
      .policy_ptr = g_iak_per_user_policy },
#ifdef IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_PUB,
      .per_user_policy = 0,
      .usage = PSA_KEY_USAGE_VERIFY_HASH },
#endif /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED,
      .per_user_policy = ARRAY_SIZE(g_iak_per_user_policy),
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
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_HUK,
      .slot_number = (psa_drv_slot_number_t)TFM_BUILTIN_KEY_SLOT_HUK,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_huk,
      .loader_key_ctx = NULL,
    },
#ifdef TFM_PARTITION_INITIAL_ATTESTATION
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_PRIV,
      .slot_number = (psa_drv_slot_number_t)TFM_BUILTIN_KEY_SLOT_ATTEST_PRIV,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak,
      .loader_key_ctx = NULL,
    },
#ifdef IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_PUB,
      .slot_number = (psa_drv_slot_number_t)TFM_BUILTIN_KEY_SLOT_ATTEST_PUB,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak_pub,
      .loader_key_ctx = NULL,
    },
#endif /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    { .key_id = (uint32_t)TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED,
      .slot_number = (psa_drv_slot_number_t)TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED,
      .lifetime = TFM_BUILTIN_KEY_LOADER_LIFETIME,
      .loader_key_func = ifx_plat_get_iak_mldsa_seed,
      .loader_key_ctx = NULL,
    },
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
#endif /* TFM_PARTITION_INITIAL_ATTESTATION */
};
TFM_COVERITY_BLOCK_END(MISRA_C_2023_Rule_12_1)

size_t tfm_plat_builtin_key_get_policy_table_ptr(const tfm_plat_builtin_key_policy_t *desc_ptr[])
{
    *desc_ptr = &g_builtin_keys_policy[0];
    return ARRAY_SIZE(g_builtin_keys_policy);
}

size_t tfm_plat_builtin_key_get_desc_table_ptr(const tfm_plat_builtin_key_descriptor_t *desc_ptr[])
{
    *desc_ptr = &g_builtin_keys_desc[0];
    return ARRAY_SIZE(g_builtin_keys_desc);
}
