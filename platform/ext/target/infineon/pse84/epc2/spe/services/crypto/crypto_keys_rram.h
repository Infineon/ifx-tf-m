/*
 * (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CRYPTO_KEYS_RRAM_H
#define CRYPTO_KEYS_RRAM_H

#include <stdint.h>

typedef struct {
    uint8_t iak_private[32];            /* PSA_KEY_EXPORT_ECC_KEY_PAIR_MAX_SIZE(256) */
    uint8_t iak_private_checksum[4];    /* CRC32 */
    uint8_t iak_public[65];             /* PSA_KEY_EXPORT_ECC_PUBLIC_KEY_MAX_SIZE(256) */
    uint8_t iak_public_checksum[4];     /* CRC32 */
    uint8_t huk[32];                    /* PSA_KEY_EXPORT_ECC_KEY_PAIR_MAX_SIZE(256) */
    uint8_t huk_checksum[4];            /* CRC32 */
} ifx_plat_epc2_keys_t;

#define IFX_CRYPTO_KEYS_PTR                   ((ifx_plat_epc2_keys_t *)0x1200132EU)

/* Keys live in one contiguous block; derive each key's address and stored size
 * from the overlay struct. */
#define IFX_CRYPTO_KEYS_HUK_ADDR                 ((uint32_t)IFX_CRYPTO_KEYS_PTR->huk)
#define IFX_CRYPTO_KEYS_HUK_STORED_SIZE          (sizeof(IFX_CRYPTO_KEYS_PTR->huk))
#define IFX_CRYPTO_KEYS_IAK_PRIVATE_ADDR         ((uint32_t)IFX_CRYPTO_KEYS_PTR->iak_private)
#define IFX_CRYPTO_KEYS_IAK_PRIVATE_STORED_SIZE  (sizeof(IFX_CRYPTO_KEYS_PTR->iak_private))
#define IFX_CRYPTO_KEYS_IAK_PUBLIC_ADDR          ((uint32_t)IFX_CRYPTO_KEYS_PTR->iak_public)
#define IFX_CRYPTO_KEYS_IAK_PUBLIC_STORED_SIZE   (sizeof(IFX_CRYPTO_KEYS_PTR->iak_public))

#define IFX_CRYPTO_KEYS_HUK_KEY_BITS          (256)
#define IFX_CRYPTO_KEYS_HUK_KEY_LEN           (PSA_KEY_EXPORT_ECC_KEY_PAIR_MAX_SIZE(256U))
#define IFX_CRYPTO_KEYS_HUK_ALGORITHM         (PSA_ALG_HKDF(PSA_ALG_SHA_256))
#define IFX_CRYPTO_KEYS_HUK_TYPE              (PSA_KEY_TYPE_DERIVE)

#define IFX_CRYPTO_KEYS_IAK_PRIVATE_KEY_BITS  (256)
#define IFX_CRYPTO_KEYS_IAK_PRIVATE_KEY_LEN   (PSA_KEY_EXPORT_ECC_KEY_PAIR_MAX_SIZE(256U))
#define IFX_CRYPTO_KEYS_IAK_PRIVATE_ALGORITHM (PSA_ALG_ECDSA(PSA_ALG_SHA_256))
#define IFX_CRYPTO_KEYS_IAK_PRIVATE_TYPE      (PSA_KEY_TYPE_ECC_KEY_PAIR(PSA_ECC_FAMILY_SECP_R1))

#define IFX_CRYPTO_KEYS_IAK_PUBLIC_KEY_BITS   (256)
#define IFX_CRYPTO_KEYS_IAK_PUBLIC_KEY_LEN    (PSA_KEY_EXPORT_ECC_PUBLIC_KEY_MAX_SIZE(256U))
#define IFX_CRYPTO_KEYS_IAK_PUBLIC_ALGORITHM  (PSA_ALG_ECDSA(PSA_ALG_SHA_256))
#define IFX_CRYPTO_KEYS_IAK_PUBLIC_TYPE       (PSA_KEY_TYPE_ECC_PUBLIC_KEY(PSA_ECC_FAMILY_SECP_R1))

/* IAK_LITE_PQC_SEED in MAIN_NVM Region 0, separate from the block above:
 * 32-byte ML-DSA seed (FIPS 204 xi) followed by its CRC32 */
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ADDR         (0x12001164U)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_STORED_SIZE  (PSA_ML_DSA_KEY_PAIR_EXPORT_SIZE)

#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_BITS     (ATTEST_MLDSA_KEY_SIZE)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_LEN      (PSA_ML_DSA_KEY_PAIR_EXPORT_SIZE)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ALGORITHM    (PSA_ALG_ML_DSA)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_TYPE         (PSA_KEY_TYPE_ML_DSA_KEY_PAIR)

#endif /* CRYPTO_KEYS_RRAM_H */
