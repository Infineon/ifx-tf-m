#-------------------------------------------------------------------------------
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

################################## Isolation ###################################

# Unmasked non-secure IRQ are not-supported for EPC4
tfm_invalid_config(TEST_NS_IFX_IRQ_TEST_UNMASKED)

################################# Attestation ##################################

# SE RT Services attestation token does not support ML-DSA
tfm_invalid_config(TFM_PARTITION_INITIAL_ATTESTATION AND IFX_INITIAL_ATTESTATION_SE_RT
                   AND NOT SYMMETRIC_INITIAL_ATTESTATION AND ATTEST_ASYM_KEY_TYPE STREQUAL "MLDSA")
