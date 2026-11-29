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
#define IFX_CM33_NS_DATA_OFFSET                     CYMEM_CM33_0_m33ns_data_OFFSET
#define IFX_CM33_NS_DATA_ADDR                       CYMEM_CM33_0_m33ns_data_START
#define IFX_CM33_NS_DATA_SIZE                       CYMEM_CM33_0_m33ns_data_SIZE
#define IFX_CM33_NS_DATA_LOCATION                   CYMEM_CM33_0_m33ns_data_LOCATION


/*******************************************************************************
******************************** Shared memory *********************************
*******************************************************************************/


#define IFX_CM33_NS_SHARED_MEMORY_OFFSET            CYMEM_CM33_0_m33ns_shm_data_OFFSET
#define IFX_CM33_NS_SHARED_MEMORY_ADDR              CYMEM_CM33_0_m33ns_shm_data_START
#define IFX_CM33_NS_SHARED_MEMORY_SIZE              CYMEM_CM33_0_m33ns_shm_data_SIZE
#define IFX_CM33_NS_SHARED_MEMORY_LOCATION          CYMEM_CM33_0_m33ns_shm_data_LOCATION


/*******************************************************************************
******************************** Tests regions *********************************
*******************************************************************************/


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


/* Reuse isolation test regions for PSA tests to save memory */
/***************** PSA arch tests - FF server partition memory ****************/
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_OFFSET    CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_OFFSET
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_ADDR      CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_S_START
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_SIZE      CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_SIZE
#define IFX_FF_TEST_SERVER_PARTITION_MMIO_LOCATION  CYMEM_CM33_0_S_TEST_PROT_PARTITION_MEMORY_LOCATION


/* Reuse isolation test regions for PSA tests to save memory */
/***************** PSA arch tests - FF driver partition memory ****************/
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_OFFSET    CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_OFFSET
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_ADDR      CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_S_START
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_SIZE      CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_SIZE
#define IFX_FF_TEST_DRIVER_PARTITION_MMIO_LOCATION  CYMEM_CM33_0_S_TEST_AROT_PARTITION_MEMORY_LOCATION


#endif /* PROJECT_OPTIONAL_MEMORY_REGIONS_H */
