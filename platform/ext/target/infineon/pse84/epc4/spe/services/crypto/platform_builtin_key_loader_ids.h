/*
 * (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef PLATFORM_BUILTIN_KEY_LOADER_IDS_H
#define PLATFORM_BUILTIN_KEY_LOADER_IDS_H

#include "config_tfm.h"

#ifdef __cplusplus
extern "C" {
#endif

enum psa_drv_slot_number_t {
    TFM_BUILTIN_KEY_SLOT_HUK = 0,
    TFM_BUILTIN_KEY_SLOT_OEM_ROT,
    TFM_BUILTIN_KEY_SLOT_SERVICES_UPD,
    TFM_BUILTIN_KEY_SLOT_IFX_ROT,
    TFM_BUILTIN_KEY_SLOT_DEVICE,
    TFM_BUILTIN_KEY_SLOT_ATTEST_PRIV,
    TFM_BUILTIN_KEY_SLOT_ATTEST_PUB,
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED,
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
    TFM_BUILTIN_KEY_SLOT_MAX,
};

#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
/* ML-DSA has no stored public key: it is recomputed from the seed on import */
#define TFM_BUILTIN_KEY_SLOT_IAK     TFM_BUILTIN_KEY_SLOT_ATTEST_MLDSA_SEED
#else /* ATTEST_ASYM_KEY_TYPE_MLDSA */
#define TFM_BUILTIN_KEY_SLOT_IAK     TFM_BUILTIN_KEY_SLOT_ATTEST_PUB
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

#ifdef __cplusplus
}
#endif

#endif /* PLATFORM_BUILTIN_KEY_LOADER_IDS_H */
