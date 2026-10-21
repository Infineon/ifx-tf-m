#-------------------------------------------------------------------------------
# (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

target_sources(ifx_mbedtls_acceleration
    PRIVATE
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_common.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_import.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_key_encapsulation.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_key_generation.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_public_key_export.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_sign.c
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto/ifx_wolfcrypto_transparent_signature_verify.c
        ${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/dilithium.c
        ${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/random.c
        ${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/sha256.c
        ${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/sha3.c
        $<$<BOOL:${IFX_WOLFCRYPTO_MLKEM_1024_ENABLED}>:${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/wc_mlkem.c>
        $<$<BOOL:${IFX_WOLFCRYPTO_MLKEM_1024_ENABLED}>:${IFX_WOLFCRYPTO_LIB_PATH}/wolfcrypt/src/wc_mlkem_poly.c>
)

target_compile_definitions(ifx_mbedtls_acceleration
    PUBLIC
        # Register the wolfCrypt transparent driver with TF-PSA-Crypto.
        IFX_PSA_WOLFCRYPTO_PRESENT
        $<$<C_COMPILER_ID:IAR>:SIZEOF_LONG_LONG=8>
    PRIVATE
        # Load the selected Infineon wolfCrypt user settings profile, then layer
        # the TF-M settings on top via the profile's application-settings hook.
        WOLFSSL_USER_SETTINGS
        IFX_WOLFSSL_USER_CFG_HDR=\"ifx_wolfcrypto_user_settings.h\"
)

target_compile_definitions(tfm_config
    INTERFACE
        $<$<BOOL:${IFX_WOLFCRYPTO_MLDSA_44_ENABLED}>:IFX_WOLFCRYPTO_MLDSA_44_ENABLED>
        $<$<BOOL:${IFX_WOLFCRYPTO_MLDSA_65_ENABLED}>:IFX_WOLFCRYPTO_MLDSA_65_ENABLED>
        $<$<BOOL:${IFX_WOLFCRYPTO_MLDSA_87_ENABLED}>:IFX_WOLFCRYPTO_MLDSA_87_ENABLED>
        $<$<BOOL:${IFX_WOLFCRYPTO_MLKEM_1024_ENABLED}>:IFX_WOLFCRYPTO_MLKEM_1024_ENABLED>
        $<$<BOOL:${IFX_WOLFCRYPTO_MLKEM_1024_ENABLED}>:CRYPTO_KEM_MODULE_ENABLED=1>
)

target_include_directories(ifx_mbedtls_acceleration
    PUBLIC
        ${IFX_COMMON_SOURCE_DIR}/libs/ifx_wolfcrypto/spe
        ${IFX_MBEDTLS_ACCELERATION_LIB_PATH}/mbedtls_PSA/mbedtls_psa_wolfcrypto
        ${IFX_WOLFCRYPTO_LIB_PATH}
        ${IFX_WOLFCRYPTO_LIB_PATH}/wolfssl
        ${IFX_DEV_SUPPORT_LIB_PATH}/hal/include
)
