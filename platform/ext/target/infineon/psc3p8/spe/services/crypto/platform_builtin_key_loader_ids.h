/*
 * (c) 2025-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef PLATFORM_BUILTIN_KEY_LOADER_IDS_H
#define PLATFORM_BUILTIN_KEY_LOADER_IDS_H

#include "config_tfm.h"
#include "tfm_builtin_key_ids.h"

#ifdef __cplusplus
extern "C" {
#endif

/* The largest key size in bytes, that we can import */
#ifdef IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE
#define TFM_BUILTIN_MAX_KEY_LEN 133 /* SECP521R1 IAK public key */
#else /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */
#define TFM_BUILTIN_MAX_KEY_LEN 66  /* SECP521R1 IAK private key */
#endif /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */

enum psa_drv_slot_number_t {
    TFM_BUILTIN_KEY_SLOT_HUK = 0,
    TFM_BUILTIN_KEY_SLOT_ATTEST_PRIV,
#ifdef IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE
    TFM_BUILTIN_KEY_SLOT_ATTEST_PUB,
#endif /* IFX_CRYPTO_KEYS_IAK_PUBLIC_AVAILABLE */
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED,
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
    TFM_BUILTIN_KEY_SLOT_MAX,
};

#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
#define TFM_BUILTIN_KEY_SLOT_IAK     TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED
#else /* ATTEST_ASYM_KEY_TYPE_MLDSA */
#define TFM_BUILTIN_KEY_SLOT_IAK     TFM_BUILTIN_KEY_SLOT_ATTEST_PRIV
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

#ifdef __cplusplus
}
#endif

#endif /* PLATFORM_BUILTIN_KEY_LOADER_IDS_H */
