/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/*
 * Default configuration shared by all Infineon platforms.
 *
 * Include this last in a platform config header so that any value not set by
 * an enabled feature or the platform itself falls back to a common default.
 *
 * Definitions here only provide fallbacks: each option is guarded by #ifndef
 * and left untouched if a feature or the platform already defined it.
 */

#ifndef CONFIG_TFM_TARGET_IFX_COMMON_DEFAULTS_H
#define CONFIG_TFM_TARGET_IFX_COMMON_DEFAULTS_H

#ifndef ITS_BUF_SIZE
/*
 * Size of the ITS internal data transfer buffer
 * (Default to the max asset size so that all requests can be handled in one iteration.)
 * It should speed up operations and reduce number of erase cycles.
 */
#define ITS_BUF_SIZE                            ITS_MAX_ASSET_SIZE
#endif /* ITS_BUF_SIZE */

/* Set the initial attestation token profile */
#if (!ATTEST_TOKEN_PROFILE_PSA_IOT_1) && \
	(!ATTEST_TOKEN_PROFILE_PSA_2_0_0) && \
	(!ATTEST_TOKEN_PROFILE_ARM_CCA)
#define ATTEST_TOKEN_PROFILE_PSA_2_0_0         1
#endif /* (!ATTEST_TOKEN_PROFILE_PSA_IOT_1) && \
	      (!ATTEST_TOKEN_PROFILE_PSA_2_0_0) && \
	      (!ATTEST_TOKEN_PROFILE_ARM_CCA) */

#ifndef LOG_PRIV_BUFFER_SIZE
/* Buffer size used by tfm_log.h API. */
#define LOG_PRIV_BUFFER_SIZE                    128U
#endif /* LOG_PRIV_BUFFER_SIZE */

#ifndef LOG_UNPRIV_BUFFER_SIZE
/* Buffer size used by tfm_log_unpriv.h API. */
#define LOG_UNPRIV_BUFFER_SIZE                  128U
#endif /* LOG_UNPRIV_BUFFER_SIZE */

/* Default IFX SE IPC Service stack */
#ifndef IFX_SE_IPC_SERVICE_STACK_SIZE
#define IFX_SE_IPC_SERVICE_STACK_SIZE           0x400
#endif /* IFX_SE_IPC_SERVICE_STACK_SIZE */

#endif /* CONFIG_TFM_TARGET_IFX_COMMON_DEFAULTS_H */
