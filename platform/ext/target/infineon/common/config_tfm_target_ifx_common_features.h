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

#endif /* CONFIG_TFM_TARGET_IFX_COMMON_FEATURES_H */
