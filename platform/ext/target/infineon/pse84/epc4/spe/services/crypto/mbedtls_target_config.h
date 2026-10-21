/*
 * (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef MBEDTLS_TARGET_CONFIG_H
#define MBEDTLS_TARGET_CONFIG_H

/* *** DO NOT CHANGE ANY SETTINGS IN THIS SECTION *** */

#if defined(IFX_PARTITION_SE_IPC_SERVICE)
/* Use stack for mxcrypto dynamic data */
#define IFX_PSA_MXCRYPTO_USE_STACK_MEM
#endif

#if IFX_MBEDTLS_ACCELERATION_ENABLED
/* Enable MXCRYPTO transparent driver */
#define IFX_PSA_MXCRYPTO_PRESENT
#endif

#if defined(IFX_PARTITION_SE_IPC_SERVICE) && !IFX_USE_SW_SHA
/* Use SE RT Services to calculate SHA256 digest */
#define IFX_PSA_SHA256_BY_SE_DPA
#endif /* IFX_PARTITION_SE_IPC_SERVICE && !IFX_USE_SW_SHA */

#if defined(IFX_PARTITION_SE_IPC_SERVICE)
/* Use SE RT Services to generate random values */
#define MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG

/*
 * MBEDTLS_ENTROPY_NV_SEED is enabled by TF-PSA-Crypto profiles, but its
 * documented requirement is !MBEDTLS_PSA_CRYPTO_EXTERNAL_RNG; see
 * lib/ext/tf-psa-crypto/tfpsacrypto_config/crypto_config_profile_large.h.
 */
#undef MBEDTLS_ENTROPY_NV_SEED

/* Use SE RT Services builtin keys */
#define IFX_PSA_CRYPTO_BUILTIN_KEYS

/* Enable support for platform built-in keys.
 * Built-in keys are stored in SE RT Services. */
#define MBEDTLS_PSA_CRYPTO_BUILTIN_KEYS

/* Use SE RT specific platform_alt.h */
#define MBEDTLS_PLATFORM_SETUP_TEARDOWN_ALT
#endif /* IFX_PARTITION_SE_IPC_SERVICE */

/*
 * Assume all buffers passed to PSA functions are owned exclusively by the
 * PSA function and are not stored in shared memory.
 */
#define MBEDTLS_PSA_ASSUME_EXCLUSIVE_BUFFERS

#if defined(IFX_WOLFCRYPTO_MLDSA_44_ENABLED) || defined(IFX_WOLFCRYPTO_MLDSA_65_ENABLED) || defined(IFX_WOLFCRYPTO_MLDSA_87_ENABLED)
/* ML-DSA key generation is only available through a driver (there is no
 * built-in software implementation in this library). */
#define PSA_WANT_KEY_TYPE_ML_DSA_KEY_PAIR_GENERATE 1
#endif

#ifdef IFX_WOLFCRYPTO_MLKEM_1024_ENABLED
/* ML-KEM key generation is only available through a driver (there is no
 * built-in software implementation in this library). */
#define PSA_WANT_KEY_TYPE_ML_KEM_KEY_PAIR_GENERATE 1
#endif

#ifdef IFX_MBEDTLS_CONFIG_PATH
/* Include project specific ifx-mbedtls configuration header */
#include IFX_MBEDTLS_CONFIG_PATH
#endif

#endif /* MBEDTLS_TARGET_CONFIG_H */
