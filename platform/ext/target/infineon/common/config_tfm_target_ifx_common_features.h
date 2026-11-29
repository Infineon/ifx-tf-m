/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*
 * Feature driven configuration shared by all Infineon platforms.
 *
 * Include this first in a platform config header so that enabled features
 * establish their dependencies (e.g. increased stack sizes) before the
 * platform applies its own configuration.
 *
 * Definitions here are enforced: each option is checked against the
 * requirement of the enabled feature and, if unset or insufficient, is
 * overridden (with a #warning when an explicit value is replaced).
 */

#ifndef CONFIG_TFM_TARGET_IFX_COMMON_FEATURES_H
#define CONFIG_TFM_TARGET_IFX_COMMON_FEATURES_H

#if defined(TEST_NS_IFX_IRQ_TEST_MASKED) && (TEST_NS_IFX_IRQ_TEST_MASKED == 1)
#ifndef CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT
/* Mask Non-Secure interrupts when executing in secure state */
#define CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT          1
#elif CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT == 0
#warning "CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT is set to 0 while TEST_NS_IFX_IRQ_TEST_MASKED is enabled, overriding to 1"
#undef CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT
#define CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT          1
#endif /* CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT */
#elif defined(TEST_NS_IFX_IRQ_TEST_UNMASKED) && (TEST_NS_IFX_IRQ_TEST_UNMASKED == 1)
#ifndef CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT
/* Do not mask Non-Secure interrupts when executing in secure state. */
#define CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT          0
#elif CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT == 1
#warning "CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT is set to 1 while TEST_NS_IFX_IRQ_TEST_UNMASKED is enabled, overriding to 0"
#undef CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT
#define CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT          0
#endif /* CONFIG_TFM_SECURE_THREAD_MASK_NS_INTERRUPT */
#endif /* defined(TEST_NS_IFX_IRQ_TEST_MASKED) && (TEST_NS_IFX_IRQ_TEST_MASKED == 1) */

/* Code coverage requires more stack */
#if TEST_NS_IFX_CODE_COVERAGE
#ifndef IFX_SE_IPC_SERVICE_STACK_SIZE
#define IFX_SE_IPC_SERVICE_STACK_SIZE          0x1000
#elif IFX_SE_IPC_SERVICE_STACK_SIZE < 0x1000
#warning "IFX SE IPC Service stack size IFX_SE_IPC_SERVICE_STACK_SIZE too small, increased to 0x1000"
#undef IFX_SE_IPC_SERVICE_STACK_SIZE
#define IFX_SE_IPC_SERVICE_STACK_SIZE          0x1000
#endif /* IFX_SE_IPC_SERVICE_STACK_SIZE */

#ifndef PLATFORM_SP_STACK_SIZE
#define PLATFORM_SP_STACK_SIZE          0x1000
#elif PLATFORM_SP_STACK_SIZE < 0x1000
#warning "TFM Platform Service stack size PLATFORM_SP_STACK_SIZE too small, increased to 0x1000"
#undef PLATFORM_SP_STACK_SIZE
#define PLATFORM_SP_STACK_SIZE          0x1000
#endif /* PLATFORM_SP_STACK_SIZE */

#ifndef ATTEST_STACK_SIZE
#define ATTEST_STACK_SIZE                      0x1000
#elif ATTEST_STACK_SIZE < 0x1000
#warning "Attestation partition stack size ATTEST_STACK_SIZE too small, increased to 0x1000"
#undef ATTEST_STACK_SIZE
#define ATTEST_STACK_SIZE                      0x1000
#endif /* ATTEST_STACK_SIZE */
#endif /* TEST_NS_IFX_CODE_COVERAGE */

/* Define NR_MULTI_CALL_CHILD for tests where it is needed. */
#if IFX_MTB_MAILBOX && defined(TFM_MULTI_CORE_TEST) && !IFX_LINKER_SCRIPT
#include "mtb_srf_config.h"

/* NR_MULTI_CALL_CHILD: set to 2 * MTB_SRF_POOL_SIZE to produce a heavier
 * multithreaded workload for tests. Doubling the pool size increases concurrent
 * child threads per pool entry to better stress synchronization and resource
 * handling in multi-core / multi-thread test scenarios.
 */
#define NR_MULTI_CALL_CHILD     (MTB_SRF_POOL_SIZE * 2)

/* Multi core tests stack sizes */
#ifndef MULTI_CALL_LIGHT_TEST_STACK_SIZE
#define MULTI_CALL_LIGHT_TEST_STACK_SIZE      0x400
#endif /* MULTI_CALL_LIGHT_TEST_STACK_SIZE */
#ifndef MULTI_CALL_HEAVY_TEST_STACK_SIZE
#define MULTI_CALL_HEAVY_TEST_STACK_SIZE      0x600
#endif /* MULTI_CALL_HEAVY_TEST_STACK_SIZE */
#endif /* defined(IFX_MTB_SRF) && defined(TFM_MULTI_CORE_TEST) && !IFX_LINKER_SCRIPT */

/* WolfCrypt PQC operations require a larger Crypto engine buffer, sized by
 * the largest ML-DSA parameter set enabled in the build. ML-DSA signing has
 * the highest peak: the driver's key context plus the signing intermediates
 * need 20.3 KB for ML-DSA-44, 27.3 KB for ML-DSA-65 and 34.8 KB for ML-DSA-87,
 * including allocator headers. Each size leaves room for other allocations
 * of the Crypto partition. */
#if IFX_WOLFCRYPTO_ENABLED
#if defined(IFX_WOLFCRYPTO_MLDSA_87_ENABLED)
#define IFX_WOLFCRYPTO_ENGINE_BUF_SIZE  0xA000 /* 40 KB */
#elif defined(IFX_WOLFCRYPTO_MLDSA_65_ENABLED)
#define IFX_WOLFCRYPTO_ENGINE_BUF_SIZE  0x8000 /* 32 KB */
#else /* defined(IFX_WOLFCRYPTO_MLDSA_87_ENABLED) */
#define IFX_WOLFCRYPTO_ENGINE_BUF_SIZE  0x6000 /* 24 KB */
#endif /* defined(IFX_WOLFCRYPTO_MLDSA_87_ENABLED) */
#ifndef CRYPTO_ENGINE_BUF_SIZE
#define CRYPTO_ENGINE_BUF_SIZE          IFX_WOLFCRYPTO_ENGINE_BUF_SIZE
#elif CRYPTO_ENGINE_BUF_SIZE < IFX_WOLFCRYPTO_ENGINE_BUF_SIZE
#warning "CRYPTO_ENGINE_BUF_SIZE too small, increased to IFX_WOLFCRYPTO_ENGINE_BUF_SIZE"
#undef CRYPTO_ENGINE_BUF_SIZE
#define CRYPTO_ENGINE_BUF_SIZE          IFX_WOLFCRYPTO_ENGINE_BUF_SIZE
#endif /* CRYPTO_ENGINE_BUF_SIZE */
#endif /* IFX_WOLFCRYPTO_ENABLED */

/* ML-DSA attestation requires more stack due to larger key lengths */
#ifdef ATTEST_ASYM_KEY_TYPE_MLDSA
#ifndef ATTEST_STACK_SIZE
#define ATTEST_STACK_SIZE               0xC00
#elif ATTEST_STACK_SIZE < 0xC00
#warning "Attestation partition stack size ATTEST_STACK_SIZE too small, increased to 0xC00"
#undef ATTEST_STACK_SIZE
#define ATTEST_STACK_SIZE               0xC00
#endif /* ATTEST_STACK_SIZE */

/* Crypto iovec buffer must fit the ML-DSA signature and the full COSE
 * to-be-signed input */
#ifndef CRYPTO_IOVEC_BUFFER_SIZE
#define CRYPTO_IOVEC_BUFFER_SIZE        0x1800
#elif CRYPTO_IOVEC_BUFFER_SIZE < 0x1800
#warning "CRYPTO_IOVEC_BUFFER_SIZE too small, increased to 0x1800"
#undef CRYPTO_IOVEC_BUFFER_SIZE
#define CRYPTO_IOVEC_BUFFER_SIZE        0x1800
#endif /* CRYPTO_IOVEC_BUFFER_SIZE */
#endif /* ATTEST_ASYM_KEY_TYPE_MLDSA */

#endif /* CONFIG_TFM_TARGET_IFX_COMMON_FEATURES_H */
