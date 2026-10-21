#-------------------------------------------------------------------------------
# (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
# Technologies AG. All rights reserved.
#
# SPDX-License-Identifier: BSD-3-Clause
#
#-------------------------------------------------------------------------------

# Validate EPC level
tfm_invalid_config(NOT IFX_EPC STREQUAL "epc2" AND NOT IFX_EPC STREQUAL "epc4")

# This variable points to the root folder of the platform
set(IFX_PLATFORM_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/${IFX_EPC})

# This variable points to the root folder of the platform family
set(IFX_FAMILY_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR})
set(IFX_COMMON_SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../common)

include(${IFX_COMMON_SOURCE_DIR}/shared/core_defs.cmake)

set(IFX_CORE ${IFX_CM33})

include(${IFX_COMMON_SOURCE_DIR}/spe/cpuarch.cmake)
