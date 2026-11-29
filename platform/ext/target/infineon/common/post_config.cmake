#-------------------------------------------------------------------------------
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Set platform specific configs that depend on default configs provided by TF-M.

#################################### IFX #######################################

if(IFX_MTB_BUILD AND (NOT TFM_SPM_LOG_RAW_ENABLED) AND (NOT TFM_SP_LOG_RAW_ENABLED))
    # Disable UART for TFM if it's MTB build (MTB NSPEs use own logging method)
    # and both SPM and partition logging are disabled
    set(IFX_UART_ENABLED  OFF  CACHE BOOL  "Enable UART used by SPM log, partition log and/or platform service")
else()
    # Enable UART for TFM if it's not a MTB build (e.g. tests builds, ...) or
    # either SPM or partition logging is enabled
    set(IFX_UART_ENABLED  ON   CACHE BOOL  "Enable UART used by SPM log, partition log and/or platform service")
endif()

if(TFM_PARTITION_INITIAL_ATTESTATION AND NOT SYMMETRIC_INITIAL_ATTESTATION
   AND ATTEST_ASYM_KEY_TYPE STREQUAL "MLDSA")
    # ML-DSA parameter set used by attestation must be enabled in WolfCrypt
    set(IFX_WOLFCRYPTO_MLDSA_${ATTEST_MLDSA_KEY_SIZE}_ENABLED  ON  CACHE BOOL  "Enable wolfCrypt ML-DSA-${ATTEST_MLDSA_KEY_SIZE}" FORCE)

    # Enlarge the attestation token buffer to fit the bigger ML-DSA signature
    # Do it in the post config to ensure ATTEST_MLDSA_KEY_SIZE is already set
    if(ATTEST_MLDSA_KEY_SIZE STREQUAL "44")
        set(IFX_MLDSA_MIN_TOKEN_SIZE  0xD00)
    elseif(ATTEST_MLDSA_KEY_SIZE STREQUAL "65")
        set(IFX_MLDSA_MIN_TOKEN_SIZE  0x1000)
    elseif(ATTEST_MLDSA_KEY_SIZE STREQUAL "87")
        set(IFX_MLDSA_MIN_TOKEN_SIZE  0x1600)
    endif()

    # Keep a larger token size if it is already set
    math(EXPR IFX_CUR_TOKEN_SIZE  "${PSA_INITIAL_ATTEST_MAX_TOKEN_SIZE}")
    math(EXPR IFX_MIN_TOKEN_SIZE  "${IFX_MLDSA_MIN_TOKEN_SIZE}")
    if(IFX_CUR_TOKEN_SIZE LESS IFX_MIN_TOKEN_SIZE)
        set(PSA_INITIAL_ATTEST_MAX_TOKEN_SIZE  ${IFX_MLDSA_MIN_TOKEN_SIZE}  CACHE STRING  "The maximum possible size of a token" FORCE)
    endif()
endif()
