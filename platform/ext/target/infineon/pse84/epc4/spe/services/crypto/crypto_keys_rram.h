/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef CRYPTO_KEYS_RRAM_H
#define CRYPTO_KEYS_RRAM_H

/* Other keys are held by SE RT services; only the ML-DSA seed is read from
 * RRAM because SE RT services have no PQC support. */

/* IAK_LITE_PQC_SEED in MAIN_NVM Region 0: 32-byte ML-DSA seed (FIPS 204 xi)
 * followed by its CRC32 */
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ADDR         (0x12001164U)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_STORED_SIZE  (PSA_ML_DSA_KEY_PAIR_EXPORT_SIZE)

#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_BITS     (ATTEST_MLDSA_KEY_SIZE)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_KEY_LEN      (PSA_ML_DSA_KEY_PAIR_EXPORT_SIZE)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_ALGORITHM    (PSA_ALG_ML_DSA)
#define IFX_CRYPTO_KEYS_IAK_MLDSA_SEED_TYPE         (PSA_KEY_TYPE_ML_DSA_KEY_PAIR)

#endif /* CRYPTO_KEYS_RRAM_H */
