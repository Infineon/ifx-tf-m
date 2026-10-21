#-------------------------------------------------------------------------------
# (c) 2024-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

fetch_remote_library(
    LIB_NAME                ifx_mbedtls_acceleration
    LIB_SOURCE_PATH_VAR     IFX_MBEDTLS_ACCELERATION_LIB_PATH
    # By using ${IFX_LIB_BASE_DIR} as LIB_BASE_DIR repo will only be downloaded once
    # and then reused by subsequent builds. This speeds up the build.
    LIB_BASE_DIR            "${IFX_LIB_BASE_DIR}"
    FETCH_CONTENT_ARGS
        GIT_REPOSITORY      ${IFX_MBEDTLS_ACCELERATION_LIB_GIT_REMOTE}
        GIT_TAG             ${IFX_MBEDTLS_ACCELERATION_LIB_VERSION}
        GIT_SHALLOW         TRUE
        GIT_PROGRESS        TRUE
        GIT_SUBMODULES      ""
)

# Apply platform and common patches as one set. If drift recovery resets the
# dependency checkout, the complete set must be reapplied together.
file(GLOB IFX_MBEDTLS_ACCELERATION_PATCHES
    LIST_DIRECTORIES false
    "${IFX_MBEDTLS_ACCELERATION_PATCH_DIR}/*.patch")
file(GLOB IFX_MBEDTLS_ACCELERATION_COMMON_PATCHES
     LIST_DIRECTORIES false
     "${CMAKE_CURRENT_LIST_DIR}/patch/*.patch")
list(APPEND IFX_MBEDTLS_ACCELERATION_PATCHES
    ${IFX_MBEDTLS_ACCELERATION_COMMON_PATCHES})
if(IFX_MBEDTLS_ACCELERATION_PATCHES)
    apply_patches("${IFX_MBEDTLS_ACCELERATION_LIB_PATH}"
               "${IFX_MBEDTLS_ACCELERATION_PATCHES}")
endif()

#-------------------------------------------------------------------------------

add_subdirectory(spe)
