/*
 * (c) 2026, Infineon Technologies AG, or an affiliate of Infineon
 * Technologies AG. All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 */

/* Memory regions which are not required to build TF-M without non-secure
 * application and without tests.
 *
 * Unlike project_memory_layout.h, regions here use hardcoded memory personality
 * macro names. They are specific to TF-M test builds and are not meant to be
 * configured by the user. */

#ifndef PROJECT_OPTIONAL_MEMORY_REGIONS_H
#define PROJECT_OPTIONAL_MEMORY_REGIONS_H

/*******************************************************************************
**************************** Non-secure data regions ***************************
*******************************************************************************/


/***************************** CM33 NS data area ******************************/
#define IFX_CM33_NS_DATA_OFFSET                     CYMEM_CM33_0_m33_data_OFFSET
#define IFX_CM33_NS_DATA_ADDR                       CYMEM_CM33_0_m33_data_START
#define IFX_CM33_NS_DATA_SIZE                       CYMEM_CM33_0_m33_data_SIZE
#define IFX_CM33_NS_DATA_LOCATION                   CYMEM_CM33_0_m33_data_LOCATION


/***************************** CM55 NS data area ******************************/
#define IFX_CM55_NS_DATA_SIZE                       CYMEM_CM55_0_m55_data_SIZE
#define IFX_CM55_NS_DATA_LOCATION                   CYMEM_CM55_0_m55_data_LOCATION
#if (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_DTCM_INTERNAL) || (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_ITCM_INTERNAL)
/* When CM55 internal memory is used - use *_INTERNAL memory aliases */
#define IFX_CM55_NS_DATA_OFFSET                     CYMEM_CM55_0_m55_data_INTERNAL_OFFSET
#define IFX_CM55_NS_DATA_ADDR                       CYMEM_CM55_0_m55_data_INTERNAL_START
#else /* (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_DTCM_INTERNAL) || (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_ITCM_INTERNAL) */
/* Otherwise - use normal memory aliases */
#define IFX_CM55_NS_DATA_OFFSET                     CYMEM_CM55_0_m55_data_OFFSET
#define IFX_CM55_NS_DATA_ADDR                       CYMEM_CM55_0_m55_data_START
#endif /* (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_DTCM_INTERNAL) || (IFX_CM55_NS_DATA_LOCATION == IFX_MEMORY_TYPE_CM55_ITCM_INTERNAL) */


/*******************************************************************************
******************************** Shared memory *********************************
*******************************************************************************/


#define IFX_CM33_NS_SHARED_MEMORY_OFFSET            CYMEM_CM33_0_m33_allocatable_shared_OFFSET
#define IFX_CM33_NS_SHARED_MEMORY_ADDR              CYMEM_CM33_0_m33_allocatable_shared_START
#define IFX_CM33_NS_SHARED_MEMORY_SIZE              CYMEM_CM33_0_m33_allocatable_shared_SIZE
#define IFX_CM33_NS_SHARED_MEMORY_LOCATION          CYMEM_CM33_0_m33_allocatable_shared_LOCATION


#define IFX_CM55_NS_SHARED_MEMORY_OFFSET            CYMEM_CM55_0_m55_allocatable_shared_OFFSET
#define IFX_CM55_NS_SHARED_MEMORY_ADDR              CYMEM_CM55_0_m55_allocatable_shared_START
#define IFX_CM55_NS_SHARED_MEMORY_SIZE              CYMEM_CM55_0_m55_allocatable_shared_SIZE
#define IFX_CM55_NS_SHARED_MEMORY_LOCATION          CYMEM_CM55_0_m55_allocatable_shared_LOCATION


/*******************************************************************************
******************************** Tests regions *********************************
*******************************************************************************/


/***************** PSA arch tests - FF server partition memory ****************/
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_OFFSET    CYMEM_CM33_0_S_FF_TEST_SERVER_PARTITION_MMIO_OFFSET
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_ADDR      CYMEM_CM33_0_S_FF_TEST_SERVER_PARTITION_MMIO_S_START
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_SIZE      CYMEM_CM33_0_S_FF_TEST_SERVER_PARTITION_MMIO_SIZE
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_LOCATION  CYMEM_CM33_0_S_FF_TEST_SERVER_PARTITION_MMIO_LOCATION


/***************** PSA arch tests - FF driver partition memory ****************/
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_OFFSET    CYMEM_CM33_0_S_FF_TEST_DRIVER_PARTITION_MMIO_OFFSET
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_ADDR      CYMEM_CM33_0_S_FF_TEST_DRIVER_PARTITION_MMIO_S_START
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_SIZE      CYMEM_CM33_0_S_FF_TEST_DRIVER_PARTITION_MMIO_SIZE
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_LOCATION  CYMEM_CM33_0_S_FF_TEST_DRIVER_PARTITION_MMIO_LOCATION


/******************** Test memory region for isolation test *******************/
#define IFX_TEST_PROT_PARTITION_MEMORY_OFFSET       CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_OFFSET
#define IFX_TEST_PROT_PARTITION_MEMORY_ADDR         CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_S_START
#define IFX_TEST_PROT_PARTITION_MEMORY_SIZE         CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_SIZE
#define IFX_TEST_PROT_PARTITION_MEMORY_LOCATION     CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_LOCATION


/******************** Test memory region for isolation test *******************/
#define IFX_TEST_AROT_PARTITION_MEMORY_OFFSET       CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_OFFSET
#define IFX_TEST_AROT_PARTITION_MEMORY_ADDR         CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_S_START
#define IFX_TEST_AROT_PARTITION_MEMORY_SIZE         CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_SIZE
#define IFX_TEST_AROT_PARTITION_MEMORY_LOCATION     CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_LOCATION


#if defined(CYMEM_CM33_0_S_CUSTOM_PARTITION_MEMORY_OFFSET)
/******************** Test memory region for isolation test *******************/
#define IFX_TEST_CUSTOM_PARTITION_MEMORY_OFFSET       CYMEM_CM33_0_S_CUSTOM_PARTITION_MEMORY_OFFSET
#define IFX_TEST_CUSTOM_PARTITION_MEMORY_ADDR         CYMEM_CM33_0_S_CUSTOM_PARTITION_MEMORY_S_START
#define IFX_TEST_CUSTOM_PARTITION_MEMORY_SIZE         CYMEM_CM33_0_S_CUSTOM_PARTITION_MEMORY_SIZE
#define IFX_TEST_CUSTOM_PARTITION_MEMORY_LOCATION     CYMEM_CM33_0_S_CUSTOM_PARTITION_MEMORY_LOCATION
#endif


#endif /* PROJECT_OPTIONAL_MEMORY_REGIONS_H */
