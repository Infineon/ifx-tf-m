#-------------------------------------------------------------------------------
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

if (TFM_PARTITION_CRYPTO)
    target_include_directories(platform_crypto_keys
        PUBLIC
            ${CMAKE_CURRENT_LIST_DIR}/spe/services/crypto
    )

    target_include_directories(psa_interface
        INTERFACE
            $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/spe/services/crypto>
    )

    target_compile_definitions(crypto_service_tfpsacrypto_config
        INTERFACE
            $<$<BOOL:${IFX_USE_SW_SHA}>:IFX_USE_SW_SHA=1>
    )

    if (NOT SYMMETRIC_INITIAL_ATTESTATION AND ATTEST_ASYM_KEY_TYPE STREQUAL "MLDSA")
        # SE RT services have no PQC support, so TF-M handles PQC keys on its own
        target_sources(platform_crypto_keys
            PRIVATE
                ${IFX_COMMON_SOURCE_DIR}/drivers/assets/ifx_assets_rram.c
        )

        target_include_directories(platform_crypto_keys
            PRIVATE
                ${IFX_COMMON_SOURCE_DIR}/drivers/assets
                ${IFX_COMMON_SOURCE_DIR}/drivers/flash
                ${IFX_COMMON_SOURCE_DIR}/drivers/flash/rram
        )
    endif()
endif()

if (TFM_PARTITION_INITIAL_ATTESTATION AND NOT IFX_INITIAL_ATTESTATION_SE_RT)
    # TF-M creates the token, so the implementation ID is read from SFLASH
    target_sources(tfm_psa_rot_partition_attestation
        PRIVATE
            ${IFX_COMMON_SOURCE_DIR}/drivers/assets/ifx_assets_rram.c
    )

    target_include_directories(tfm_psa_rot_partition_attestation
        PRIVATE
            ${IFX_COMMON_SOURCE_DIR}/drivers/flash
            ${IFX_COMMON_SOURCE_DIR}/drivers/flash/rram
    )
endif()
