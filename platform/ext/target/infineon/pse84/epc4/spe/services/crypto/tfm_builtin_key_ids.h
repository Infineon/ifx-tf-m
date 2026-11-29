/*
 * (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * Copyright (c) 2022, Arm Limited. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef TFM_BUILTIN_KEY_IDS_H
#define TFM_BUILTIN_KEY_IDS_H

#include "psa/crypto.h"

#include "config_tfm.h"

/**
 * \brief The persistent key identifiers for TF-M builtin keys.
 *
 * The value of TFM_BUILTIN_KEY_ID_MIN (and therefore of the whole range) is
 * completely arbitrary except for being inside the PSA builtin keys range.
 *
 */

/* MBEDTLS_PSA_KEY_ID_BUILTIN_MIN is defined in crypto_extra.h from MbedTLS
 * but the problem is that TFM version of crypto_extra.h does not have this
 * define. So Crypto service which uses MbedTLS crypto_extra.h has this defined
 * but other partitions and NSPE don't. Thus define
 * MBEDTLS_PSA_KEY_ID_BUILTIN_MIN when needed. */
#ifndef MBEDTLS_PSA_KEY_ID_BUILTIN_MIN
#define MBEDTLS_PSA_KEY_ID_BUILTIN_MIN          ((psa_key_id_t)0x7fff0000)
#endif

enum tfm_builtin_key_id_t {
    TFM_BUILTIN_KEY_ID_MIN = MBEDTLS_PSA_KEY_ID_BUILTIN_MIN,
    TFM_BUILTIN_KEY_ID_OEM_ROT,
    TFM_BUILTIN_KEY_ID_SERVICES_UPD,
    TFM_BUILTIN_KEY_ID_IFX_ROT,
    TFM_BUILTIN_KEY_ID_DEVICE,
    TFM_BUILTIN_KEY_ID_ATTEST_PRIV,
    TFM_BUILTIN_KEY_ID_ATTEST_PUB,
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
    TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED,
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */
    TFM_BUILTIN_KEY_ID_MAX
};

#define TFM_BUILTIN_KEY_ID_HUK TFM_BUILTIN_KEY_ID_MIN
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
/* With ML-DSA the attestation key is the key pair expanded from the seed */
#define TFM_BUILTIN_KEY_ID_IAK TFM_BUILTIN_KEY_ID_ATTEST_MLDSA_SEED
#else /* ATTEST_ASYM_KEY_TYPE_MLDSA */
#define TFM_BUILTIN_KEY_ID_IAK TFM_BUILTIN_KEY_ID_ATTEST_PUB
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

#endif /* TFM_BUILTIN_KEY_IDS_H */
