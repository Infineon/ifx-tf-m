#-------------------------------------------------------------------------------
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

add_subdirectory(${IFX_COMMON_SOURCE_DIR}/spe common)

############################### Platform Secure ###############################

target_include_directories(platform_s
    PUBLIC
        ${IFX_COMMON_SOURCE_DIR}/spe/v80m
        ${IFX_FAMILY_SOURCE_DIR}/shared
        ${IFX_FAMILY_SOURCE_DIR}/config
        ${IFX_FAMILY_SOURCE_DIR}/spe
)

############################### PDL code to run from SRAM ############################

target_sources(flash_drivers
    PRIVATE
        ${IFX_PDL_LIB_PATH}/drivers/source/cy_smif.c
        ${IFX_PDL_LIB_PATH}/drivers/source/cy_smif_sfdp.c
        ${IFX_PDL_LIB_PATH}/drivers/source/cy_smif_memnum.c
        ${IFX_PDL_LIB_PATH}/drivers/source/cy_smif_memslot.c
        ${IFX_PDL_LIB_PATH}/drivers/source/cy_smif_hb_flash.c
)

################################ tfm_spm #############################################

target_sources(tfm_spm
    PRIVATE
        ${IFX_COMMON_SOURCE_DIR}/spe/v80m/target_cfg.c
        ${IFX_COMMON_SOURCE_DIR}/spe/v80m/tfm_hal_platform.c
        ${IFX_COMMON_SOURCE_DIR}/spe/faults/faults_cat1d.c
        protection/protection_data.c
)

target_include_directories(tfm_spm
    PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/protection
)

############################# Secure Application ##############################

target_compile_definitions(tfm_s_scatter
    PRIVATE
        ${IFX_PDL_PART_NUMBER}
        $<$<BOOL:${IFX_CM33_NS_PRESENT}>:IFX_CM33_NS_PRESENT=1>
        $<$<BOOL:${IFX_CM55_NS_PRESENT}>:IFX_CM55_NS_PRESENT=1>
)

############################ WolfCrypt Integration #############################

if(IFX_WOLFCRYPTO_ENABLED)
    target_sources(ifx_mbedtls_acceleration
        PRIVATE
            ${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/port/cypress/psoc6_crypto.c
    )

    target_compile_definitions(ifx_mbedtls_acceleration
        PRIVATE
            # Keep large PQC key contexts out of the Crypto partition heap.
            IFX_PSA_WOLFCRYPTO_USE_STATIC_MEM
    )

    target_include_directories(ifx_mbedtls_acceleration
        PUBLIC
            ${IFX_WOLFCRYPTO_LIB_PATH}/wolfssl/wolfcrypt/port/infineon/pse8x
    )
endif()
