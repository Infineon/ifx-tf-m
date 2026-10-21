#-------------------------------------------------------------------------------
# (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

fetch_remote_library(
    LIB_NAME                ifx_wolfcrypto
    LIB_SOURCE_PATH_VAR     IFX_WOLFCRYPTO_LIB_PATH
    LIB_BASE_DIR            "${IFX_LIB_BASE_DIR}"
    LIB_PATCH_DIR           ${CMAKE_CURRENT_LIST_DIR}/patch
    FETCH_CONTENT_ARGS
        GIT_REPOSITORY      ${IFX_WOLFCRYPTO_LIB_GIT_REMOTE}
        GIT_TAG             ${IFX_WOLFCRYPTO_LIB_VERSION}
        GIT_SHALLOW         TRUE
        GIT_PROGRESS        TRUE
        GIT_SUBMODULES      ""
)
