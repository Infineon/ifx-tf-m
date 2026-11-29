/*
 * (c) 2023-2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

#ifndef PROJECT_MEMORY_LAYOUT_H
#define PROJECT_MEMORY_LAYOUT_H

#ifdef __cplusplus
extern "C" {
#endif

/*******************************************************************************
*********************************** Includes ***********************************
*******************************************************************************/

#include "cymem_memory_locations.h"
#include "ifx_tfm_image_config.h"
#include "ifx_utils.h"
#include "mxs22.h"

#ifdef IFX_LINKER_SCRIPT
/* Include generated memory layout files with linker script compatible syntax */
#if defined(__ARMCC_VERSION)
#if DOMAIN_S
#include "cymem_armlink_CM33_0_S.sct"
#elif DOMAIN_NS
#if IFX_CORE == IFX_CM33
#include "cymem_armlink_CM33_0.sct"
#elif IFX_CORE == IFX_CM55
#include "cymem_armlink_CM55_0.sct"
#endif /* IFX_CORE == IFX_CM33 */
#endif /* DOMAIN_S */
#elif defined(__GNUC__)
#if DOMAIN_S
#include "cymem_gnu_CM33_0_S.ld"
#elif DOMAIN_NS
#if IFX_CORE == IFX_CM33
#include "cymem_gnu_CM33_0.ld"
#elif IFX_CORE == IFX_CM55
#include "cymem_gnu_CM55_0.ld"
#endif /* IFX_CORE == IFX_CM33 */
#endif /* DOMAIN_S */
#elif defined(__ICCARM__)
#if DOMAIN_S
#include "cymem_ilinkarm_CM33_0_S.icf"
#elif DOMAIN_NS
#if IFX_CORE == IFX_CM33
#include "cymem_ilinkarm_CM33_0.icf"
#elif IFX_CORE == IFX_CM55
#include "cymem_ilinkarm_CM55_0.icf"
#endif /* IFX_CORE == IFX_CM33 */
#endif /* DOMAIN_S */
#endif /* defined(__GNUC__) */
#else /* IFX_LINKER_SCRIPT */
/* Include generated memory layout files */
#include "cymem_CM33_0_S.h"
#include "cymem_CM33_0.h"
#include "cymem_CM55_0.h"
#endif /* IFX_LINKER_SCRIPT */


/*******************************************************************************
****************************** Helper definitions ******************************
*******************************************************************************/

#define IFX_RRAM_SBUS_BASE               CY_RRAM_NS_SBUS_BASE
#define IFX_RRAM_CBUS_BASE               CY_RRAM_NS_CBUS_BASE
#define IFX_RRAM_SIZE                    CY_RRAM_SIZE

#define IFX_SOCMEM_RAM_SBUS_BASE         CY_SOCMEM_RAM_NS_SBUS_BASE
#define IFX_SOCMEM_RAM_CBUS_BASE         CY_SOCMEM_RAM_NS_CBUS_BASE
#define IFX_SOCMEM_RAM_SIZE              CY_SOCMEM_RAM_SIZE

#define IFX_XIP_PORT0_SBUS_BASE          CY_XIP_PORT0_NS_SBUS_BASE
#define IFX_XIP_PORT0_CBUS_BASE          CY_XIP_PORT0_NS_CBUS_BASE
#define IFX_XIP_PORT0_SIZE               CY_XIP_PORT0_SIZE

#define IFX_XIP_PORT1_SBUS_BASE          CY_XIP_PORT1_NS_SBUS_BASE
#define IFX_XIP_PORT1_CBUS_BASE          CY_XIP_PORT1_NS_CBUS_BASE
#define IFX_XIP_PORT1_SIZE               CY_XIP_PORT1_SIZE

#define IFX_SRAM0_SBUS_BASE              CY_SRAM_NS_SBUS_BASE
#define IFX_SRAM0_CBUS_BASE              CY_SRAM_NS_CBUS_BASE
#define IFX_SRAM0_SIZE                   (CY_SRAM_SIZE / CY_IP_MXSRAMC_INSTANCES)

#define IFX_SRAM1_SBUS_BASE              (IFX_SRAM0_SBUS_BASE + IFX_SRAM0_SIZE)
#define IFX_SRAM1_CBUS_BASE              (IFX_SRAM0_CBUS_BASE + IFX_SRAM0_SIZE)
#define IFX_SRAM1_SIZE                   (CY_SRAM_SIZE / CY_IP_MXSRAMC_INSTANCES)


/*******************************************************************************
******************************** Memory layout *********************************
*******************************************************************************/


/* IMPORTANT NOTE: _OFFSET/_START/_SIZE provided by configurator are defines for
 * .h/.c files but linker symbols for .ld/.sct/.icf files, so #ifdef for memory
 * areas can not be based on them, thus _LOCATION (which is always a define)
 * should used.
 *
 * Regions in this file must be built with IFX_CYMEM_NAME from region names
 * (IFX_..._REGION) generated into ifx_tfm_image_config.h by Edge Protect
 * solution personality, so that they are fully configurable by the user.
 * Memory personality macro names must not be hardcoded here.
 *
 * Region names have defaults for backward compatibility with designs that use
 * Edge Protect solution personality 1.x, which does not generate them.
 */


/*******************************************************************************
****************************** Partition regions *******************************
*******************************************************************************/


/******************************** TFM ITS area ********************************/
#ifndef IFX_TFM_ITS_REGION
#define IFX_TFM_ITS_REGION                          TFM_ITS
#endif /* IFX_TFM_ITS_REGION */
#define IFX_TFM_ITS_OFFSET                          IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_ITS_REGION, _OFFSET)
#define IFX_TFM_ITS_ADDR                            IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_ITS_REGION, _S_START)
#define IFX_TFM_ITS_SIZE                            IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_ITS_REGION, _SIZE)
#define IFX_TFM_ITS_LOCATION                        IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_ITS_REGION, _LOCATION)


/******************************** TFM PS area *********************************/
#ifndef IFX_TFM_PS_REGION
#define IFX_TFM_PS_REGION                           TFM_PS
#endif /* IFX_TFM_PS_REGION */
#define IFX_TFM_PS_OFFSET                           IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_PS_REGION, _OFFSET)
#define IFX_TFM_PS_ADDR                             IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_PS_REGION, _S_START)
#define IFX_TFM_PS_SIZE                             IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_PS_REGION, _SIZE)
#define IFX_TFM_PS_LOCATION                         IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_PS_REGION, _LOCATION)


/****************************** NV counters area ******************************/
#ifndef IFX_TFM_NV_COUNTERS_AREA_REGION
#define IFX_TFM_NV_COUNTERS_AREA_REGION             TFM_NV_COUNTERS
#endif /* IFX_TFM_NV_COUNTERS_AREA_REGION */
#define IFX_TFM_NV_COUNTERS_AREA_OFFSET             IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_NV_COUNTERS_AREA_REGION, _OFFSET)
#define IFX_TFM_NV_COUNTERS_AREA_ADDR               IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_NV_COUNTERS_AREA_REGION, _S_START)
#define IFX_TFM_NV_COUNTERS_AREA_SIZE               IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_NV_COUNTERS_AREA_REGION, _SIZE)
#define IFX_TFM_NV_COUNTERS_AREA_LOCATION           IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_NV_COUNTERS_AREA_REGION, _LOCATION)


/*******************************************************************************
****************************** Execution regions *******************************
*******************************************************************************/


/************************* TFM image execution region *************************/
#ifndef IFX_TFM_IMAGE_EXECUTE_REGION
#define IFX_TFM_IMAGE_EXECUTE_REGION                IFX_TFM_IMAGE_EXECUTE_REGION_NAME
#endif /* IFX_TFM_IMAGE_EXECUTE_REGION */
/* C-Bus aliasing is used for code execution */
/* Edge Protect solution personality 1.x generates these macros itself */
#ifndef IFX_TFM_IMAGE_EXECUTE_OFFSET
#define IFX_TFM_IMAGE_EXECUTE_OFFSET                IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_IMAGE_EXECUTE_REGION, _OFFSET)
#define IFX_TFM_IMAGE_EXECUTE_ADDR                  IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_IMAGE_EXECUTE_REGION, _C_S_START)
#define IFX_TFM_IMAGE_EXECUTE_SIZE                  IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_IMAGE_EXECUTE_REGION, _SIZE)
#define IFX_TFM_IMAGE_EXECUTE_LOCATION              IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_IMAGE_EXECUTE_REGION, _LOCATION)
#endif /* IFX_TFM_IMAGE_EXECUTE_OFFSET */


/*********************** CM33 NS image execution region ***********************/
#ifndef IFX_CM33_NS_IMAGE_EXECUTE_REGION
#define IFX_CM33_NS_IMAGE_EXECUTE_REGION            m33_nvm
#endif /* IFX_CM33_NS_IMAGE_EXECUTE_REGION */
/* C-Bus aliasing is used for code execution */
#define IFX_CM33_NS_IMAGE_EXECUTE_OFFSET            IFX_CYMEM_NAME(CYMEM_CM33_0_, IFX_CM33_NS_IMAGE_EXECUTE_REGION, _OFFSET)
#define IFX_CM33_NS_IMAGE_EXECUTE_ADDR              IFX_CYMEM_NAME(CYMEM_CM33_0_, IFX_CM33_NS_IMAGE_EXECUTE_REGION, _C_START)
#define IFX_CM33_NS_IMAGE_EXECUTE_SIZE              IFX_CYMEM_NAME(CYMEM_CM33_0_, IFX_CM33_NS_IMAGE_EXECUTE_REGION, _SIZE)
#define IFX_CM33_NS_IMAGE_EXECUTE_LOCATION          IFX_CYMEM_NAME(CYMEM_CM33_0_, IFX_CM33_NS_IMAGE_EXECUTE_REGION, _LOCATION)


/*********************** CM55 NS image execution region ***********************/
#ifndef IFX_CM55_NS_IMAGE_EXECUTE_REGION
#define IFX_CM55_NS_IMAGE_EXECUTE_REGION            m55_nvm
#endif /* IFX_CM55_NS_IMAGE_EXECUTE_REGION */
/* CM55 does not have C-Bus so use S-Bus for code execution */
#define IFX_CM55_NS_IMAGE_EXECUTE_OFFSET            IFX_CYMEM_NAME(CYMEM_CM55_0_, IFX_CM55_NS_IMAGE_EXECUTE_REGION, _OFFSET)
#define IFX_CM55_NS_IMAGE_EXECUTE_ADDR              IFX_CYMEM_NAME(CYMEM_CM55_0_, IFX_CM55_NS_IMAGE_EXECUTE_REGION, _START)
#define IFX_CM55_NS_IMAGE_EXECUTE_SIZE              IFX_CYMEM_NAME(CYMEM_CM55_0_, IFX_CM55_NS_IMAGE_EXECUTE_REGION, _SIZE)
#define IFX_CM55_NS_IMAGE_EXECUTE_LOCATION          IFX_CYMEM_NAME(CYMEM_CM55_0_, IFX_CM55_NS_IMAGE_EXECUTE_REGION, _LOCATION)


/*******************************************************************************
********************************* Data regions *********************************
*******************************************************************************/


/******************************* TFM data area ********************************/
#ifndef IFX_TFM_DATA_REGION
#define IFX_TFM_DATA_REGION                         m33s_data
#endif /* IFX_TFM_DATA_REGION */
#define IFX_TFM_DATA_OFFSET                         IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_DATA_REGION, _OFFSET)
#define IFX_TFM_DATA_ADDR                           IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_DATA_REGION, _S_START)
#define IFX_TFM_DATA_SIZE                           IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_DATA_REGION, _SIZE)
#define IFX_TFM_DATA_LOCATION                       IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_DATA_REGION, _LOCATION)


/*******************************************************************************
*************************** Boot shared data region ****************************
*******************************************************************************/


/************************** Boot shared data region ***************************/
#ifndef IFX_TFM_BOOT_SHARED_DATA_REGION
#define IFX_TFM_BOOT_SHARED_DATA_REGION             m33s_shared
#endif /* IFX_TFM_BOOT_SHARED_DATA_REGION */
#define IFX_TFM_BOOT_SHARED_DATA_OFFSET             IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_BOOT_SHARED_DATA_REGION, _OFFSET)
#define IFX_TFM_BOOT_SHARED_DATA_ADDR               IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_BOOT_SHARED_DATA_REGION, _S_START)
#define IFX_TFM_BOOT_SHARED_DATA_SIZE               IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_BOOT_SHARED_DATA_REGION, _SIZE)
#define IFX_TFM_BOOT_SHARED_DATA_LOCATION           IFX_CYMEM_NAME(CYMEM_CM33_0_S_, IFX_TFM_BOOT_SHARED_DATA_REGION, _LOCATION)


#include "project_optional_memory_regions.h"


#ifdef __cplusplus
}
#endif

#endif /* PROJECT_MEMORY_LAYOUT_H */
