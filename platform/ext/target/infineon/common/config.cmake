#-------------------------------------------------------------------------------
# (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

set(IFX_GENERATED_DIR "${CMAKE_BINARY_DIR}/generated" CACHE PATH "Path to the root directory of files generated during the build of SPE")

#################################### IFX #######################################

set(IFX_PLATFORM_DEFAULT_DEVICE_ID          ON          CACHE BOOL      "Use default implementation of API defined in tfm_plat_device_id.h provided by IFX platform")
set(IFX_PLATFORM_DEFAULT_OTP                ON          CACHE BOOL      "Use default OTP implementation provided by IFX platform")

set(IFX_FAULTS_INFO_DUMP                    OFF         CACHE BOOL      "Enable printing of Infineon Fault information")

set(IFX_MTB_MAILBOX                         OFF         CACHE BOOL      "Whether to use Infineon MTB mailbox implementation")

set(TEST_NS_IFX_CODE_COVERAGE               OFF         CACHE BOOL      "Whether to enable code coverage.")

set(IFX_MTB_SCMI                            OFF         CACHE BOOL      "Enable MTB SCMI functionality")

if ((IFX_SE_IPC_SERVICE_TYPE STREQUAL "FULL") AND (TFM_PARTITION_CRYPTO OR TFM_PARTITION_PLATFORM OR TFM_PARTITION_INITIAL_ATTESTATION))
    # Enable Infineon SE IPC Service
    set(IFX_PARTITION_SE_IPC_SERVICE        ON)
endif()

# MTB SCMI is implemented through MTB SRF
if(IFX_MTB_SCMI)
    set(IFX_MTB_SRF                         ON          CACHE BOOL      "Enable MTB SRF functionality")
endif()

# MTB SRF is implemented through IFX Extensions Partition
if(IFX_MTB_SRF)
    set(IFX_EXT_SP                          ON          CACHE BOOL      "Whether to enable IFX_EXTENSIONS_PARTITION")
endif()

# Default value for IFX_EXT_SP
set(IFX_EXT_SP                              OFF         CACHE BOOL      "Whether to enable IFX_EXTENSIONS_PARTITION")

set(IFX_PRINT_CORE_PREFIX                   OFF         CACHE BOOL      "Enable printing of core prefix in stdout")

set(IFX_MTB_SRF                             OFF         CACHE BOOL      "Enable MTB SRF functionality")

if(ATTEST_ASYM_KEY_TYPE STREQUAL "MLDSA")
    # ML-DSA is implemented by WolfCrypt
    set(IFX_WOLFCRYPTO_ENABLED              ON          CACHE BOOL      "Enable wolfcrypto transparent driver acceleration")
endif()

# IMPROVEMENT: (TFM-4894, TFM-4895, TFM-4896, TFM-4897, TFM-4898) Test-only
# placeholder seed. Remove once all platforms read the device-provisioned
# ML-DSA attestation seed.
set(IFX_ATTEST_MLDSA_MOCK_SEED              OFF         CACHE BOOL      "Use a fixed test-only ML-DSA attestation seed instead of the provisioned one")

if (NOT TFM_EXTRA_GENERATED_FILE_LIST_PATH)
    set(TFM_EXTRA_GENERATED_FILE_LIST_PATH  ""          CACHE PATH      "List of Paths to extra generated file list. Appended to standard TFM generated file list.")
endif()

# Infineon specific generated files
# Default to Infineon secure linker templates, but allow overriding from cache.
set(TFM_LINKER_FILES_BASE_PATH "${IFX_COMMON_SOURCE_DIR}/toolchain" CACHE STRING "Path to folder with TFM linker script files")

configure_file("${IFX_COMMON_SOURCE_DIR}/generated_file_list.yaml.in"
               "${IFX_GENERATED_DIR}/platform/ext/target/infineon/generated_file_list.yaml"
               @ONLY)

list(APPEND TFM_EXTRA_GENERATED_FILE_LIST_PATH "${IFX_GENERATED_DIR}/platform/ext/target/infineon/generated_file_list.yaml")
if(TFM_ISOLATION_LEVEL EQUAL 3)
    # Isolation level 3 specific generated files
    configure_file("${IFX_COMMON_SOURCE_DIR}/generated_file_list_l3.yaml.in"
                   "${IFX_GENERATED_DIR}/platform/ext/target/infineon/generated_file_list_l3.yaml"
                   @ONLY)

    list(APPEND TFM_EXTRA_GENERATED_FILE_LIST_PATH "${IFX_GENERATED_DIR}/platform/ext/target/infineon/generated_file_list_l3.yaml")
endif()

set(IFX_BSP_DEVICE_SUPPORT_LIBS "${IFX_COMMON_SOURCE_DIR}/deploy/mtb-personalities/props.json" CACHE STRING "List of additional device support libraries")

################################## Isolation ###################################

if (IFX_ISOLATION_PC_SWITCHING)
    # Protection Context switching uses platform arch hooks
    set(PLATFORM_ARCH_HOOKS                 ON)
endif()

################################### Drivers ####################################

if("FLASH" IN_LIST IFX_PLATFORM_DRIVERS_LIST)
    set(IFX_FLASH_DRIVER_ENABLED            ON          CACHE BOOL      "Enable building flash driver source files")
endif()
if("RRAM" IN_LIST IFX_PLATFORM_DRIVERS_LIST)
    set(IFX_RRAM_DRIVER_ENABLED             ON          CACHE BOOL      "Enable building rram driver source files")
endif()
if("SMIF_MMIO" IN_LIST IFX_PLATFORM_DRIVERS_LIST)
    set(IFX_SMIF_MMIO_DRIVER_ENABLED        ON          CACHE BOOL      "Enable building smif mmio driver source files")
endif()
if("SMIF_XIP" IN_LIST IFX_PLATFORM_DRIVERS_LIST)
    set(IFX_SMIF_XIP_DRIVER_ENABLED         ON          CACHE BOOL      "Enable building smif xip driver source files")
endif()

# IMPROVEMENT: (MXSV2BOOT-8770) Remove this option once the underlying BootROM issue is resolved
set(IFX_FLASH_RWW_WORKAROUND_ENABLED        OFF         CACHE BOOL      "Enable verification retry workaround for transient BootROM program errors")

################################### Platform ###################################

set(CONFIG_TFM_ENABLE_FP                    ON          CACHE BOOL      "Enable FPU (Floating Point Unit)")

set(PLATFORM_DEFAULT_ATTEST_HAL             OFF         CACHE BOOL      "Use default attest hal implementation. Should not be used in production.")
set(PLATFORM_DEFAULT_CRYPTO_KEYS            OFF         CACHE BOOL      "Use default crypto keys implementation.")
set(PLATFORM_DEFAULT_IAK                    OFF         CACHE BOOL      "Use default initial attestation_key.")
set(PLATFORM_DEFAULT_ITS_HAL                OFF         CACHE BOOL      "Use default ITS HAL implementation.")
set(PLATFORM_DEFAULT_NV_COUNTERS            OFF         CACHE BOOL      "Use default NV counters implementation. Should not be used in production.")
set(PLATFORM_DEFAULT_NV_SEED                OFF         CACHE BOOL      "Use default NV seed implementation. Should not be used in production.")
set(PLATFORM_DEFAULT_OTP                    OFF         CACHE BOOL      "Use trusted on-chip flash to implement OTP memory")
set(PLATFORM_DEFAULT_OTP_WRITEABLE          OFF         CACHE BOOL      "Use OTP memory with write support")
set(PLATFORM_DEFAULT_PROVISIONING           OFF         CACHE BOOL      "Use default provisioning implementation")
set(PLATFORM_DEFAULT_PS_HAL                 OFF         CACHE BOOL      "Use default Protected Storage HAL implementation.")
set(PLATFORM_DEFAULT_ROTPK                  OFF         CACHE BOOL      "Use default root of trust public key.")
set(PLATFORM_DEFAULT_UART_STDOUT            OFF         CACHE BOOL      "Use default uart stdout implementation.")
set(TFM_DUMMY_PROVISIONING                  OFF         CACHE BOOL      "Provision with dummy values. NOT to be used in production")

set(PLATFORM_SVC_HANDLERS                   ON)
set(PLATFORM_EXCEPTION_INFO                 ${IFX_FAULTS_INFO_DUMP} CACHE BOOL      "Whether platform provides platform-specific exception info store/dump")

################################# Dependencies #################################

set(CMSIS_GIT_REMOTE                        "https://github.com/Infineon/cmsis.git" CACHE STRING "The URL to retrieve CMSIS from")
set(CMSIS_TAG                               "release-v6.1.1" CACHE STRING "The version of CMSIS to use")
set(CMSIS_PATCH_DIR                         "${CMAKE_CURRENT_LIST_DIR}/libs/cmsis/patch" CACHE PATH "Path to Infineon CMSIS patches")
# Infineon CMSIS stores its components directly at the repository root.
set(CMSIS_SOURCE_SUBDIR                     "" CACHE STRING "Path to CMSIS components relative to CMSIS_PATH")

set(TF_PSA_CRYPTO_PATH                      "DOWNLOAD"  CACHE PATH      "Path to TF-PSA-Crypto (or DOWNLOAD to fetch automatically")
set(TF_PSA_CRYPTO_VERSION                   "release-v1.2.200" CACHE STRING "The version of TF-PSA-Crypto to use")
set(TF_PSA_CRYPTO_GIT_REMOTE                "https://github.com/Infineon/ifx-tf-psa-crypto" CACHE STRING "The URL to retrieve TF-PSA-Crypto from.")
set(TF_PSA_CRYPTO_FORCE_PATCH               ON          CACHE BOOL      "Always apply TF-PSA-Crypto patches")
set(TF_PSA_CRYPTO_PATCH_DIR                 "${CMAKE_CURRENT_LIST_DIR}/libs/tf-psa-crypto/patch" CACHE PATH "Path to Infineon TF-PSA-Crypto patches")

set(IFX_MBEDTLS_ACCELERATION_ENABLED        OFF        CACHE BOOL      "Enable crypto accelerator")
# TRNG used for FIH delay generation and NV seed. By default it is provided by the accelerator.
set(IFX_TRNG_TYPE                           "${IFX_MBEDTLS_ACCELERATOR_TYPE}" CACHE STRING "Specifies type of TRNG for a project")
set(IFX_WOLFCRYPTO_ENABLED                  OFF        CACHE BOOL      "Enable wolfcrypto transparent driver acceleration")
if(IFX_WOLFCRYPTO_ENABLED)
    set(IFX_WOLFCRYPTO_MLDSA_44_ENABLED     ON         CACHE BOOL      "Enable wolfCrypt ML-DSA-44")
    set(IFX_WOLFCRYPTO_MLDSA_65_ENABLED     ON         CACHE BOOL      "Enable wolfCrypt ML-DSA-65")
    set(IFX_WOLFCRYPTO_MLDSA_87_ENABLED     ON         CACHE BOOL      "Enable wolfCrypt ML-DSA-87")
    set(IFX_WOLFCRYPTO_MLKEM_1024_ENABLED   ON         CACHE BOOL      "Enable wolfCrypt ML-KEM-1024")
endif()

if(IFX_CRYPTO_SE_RT)
    set(MBEDTLS_PSA_CRYPTO_PLATFORM_FILE    "${IFX_COMMON_SOURCE_DIR}/libs/tf-psa-crypto/ifx_crypto_platform.h")
endif()

############################# Platform services ################################

set(TFM_MANIFEST_LIST                       "${CMAKE_CURRENT_LIST_DIR}/spe/manifest/tfm_manifest_list.yaml" CACHE PATH "Platform specific Secure Partition manifests file")

# Note that we can't add ifx_se_ipc_service here because it depends on ifx_se_rt_services_utils_s
# and so CMake has to be aware of that library before seeing the ifx_se_ipc_service CMakeLists.txt
set(TFM_EXTRAS_REPO_EXTRA_PARTITIONS    "ifx_ext_sp" CACHE STRING "List of extra secure partition directory name(s)")
set(TFM_EXTRAS_REPO_EXTRA_MANIFEST_LIST  "partitions/ifx_ext_sp/ifx_ext_sp_manifest_list.yaml;partitions/ifx_se_ipc_service/ifx_se_ipc_service_manifest_list.yaml" CACHE STRING "List of extra secure partition manifests")

# TFM_EXTRAS_REPO_PATH defaults are loaded later (config_base.cmake). When this
# file is parsed, the value can still be empty. In auto-download mode,
# fetch_remote_library() downloads tf-m-extras into ${CMAKE_BINARY_DIR}/lib/ext.
if (NOT DEFINED TFM_EXTRAS_REPO_PATH OR TFM_EXTRAS_REPO_PATH STREQUAL "" OR TFM_EXTRAS_REPO_PATH STREQUAL "DOWNLOAD")
    set(IFX_TFM_EXTRAS_EFFECTIVE_PATH       "${CMAKE_BINARY_DIR}/lib/ext/tf-m-extras-src")
else()
    set(IFX_TFM_EXTRAS_EFFECTIVE_PATH       "${TFM_EXTRAS_REPO_PATH}")
endif()

set(IFX_EXT_SP_PATH                         "${IFX_TFM_EXTRAS_EFFECTIVE_PATH}/partitions/ifx_ext_sp" CACHE PATH "Path to IFX Extensions Partition")
set(IFX_SE_IPC_SERVICE_PATH                 "${IFX_TFM_EXTRAS_EFFECTIVE_PATH}/partitions/ifx_se_ipc_service" CACHE PATH "Path to IFX SE IPC Service partition")

################################# Advanced options #############################

if (IFX_MBEDTLS_ACCELERATION_ENABLED)
    if (IFX_MBEDTLS_ACCELERATOR_TYPE STREQUAL "CRYPTOLITE")
        set(CRYPTO_HW_ACCELERATOR_CONFIG "${IFX_COMMON_SOURCE_DIR}/spe/services/crypto/mbedtls_accel_configs/crypto_hw_cryptolite_config.h" CACHE PATH "Mbed-TLS acceleration library config")
    elseif(IFX_MBEDTLS_ACCELERATOR_TYPE STREQUAL "MXCRYPTO")
        set(CRYPTO_HW_ACCELERATOR_CONFIG "${IFX_COMMON_SOURCE_DIR}/spe/services/crypto/mbedtls_accel_configs/crypto_hw_mxcrypto_config.h" CACHE PATH "Mbed-TLS acceleration library config")
    endif()
endif()

################################################################################

include(${IFX_COMMON_SOURCE_DIR}/shared/config.cmake)
include(${IFX_COMMON_SOURCE_DIR}/tests/config.cmake OPTIONAL)
