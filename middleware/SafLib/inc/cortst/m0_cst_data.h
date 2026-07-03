/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * YUNTU Confidential. This software is owned or controlled by YUNTU and may
 * only be used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or otherwise
 * using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms. If you do not agree to be
 * bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software. The production use license in
 * Section 2.3 is expressly granted for this software.
 */

#ifndef M0_CST_TEST_DATA_H
#define M0_CST_TEST_DATA_H


/******************************************************************************
* Includes / Defines
******************************************************************************/
#include "m0_cst_typedefs.h"
#include "m0_cst_config.h"
  
/******************************************************************************
* Types
******************************************************************************/
  
/* The m0_cst_atomic_test_icst_DESC_t data type specifies a descriptor for individual atomic test. */
/**
 * @brief   Definition of the descriptor for individual atomic test.
 */
typedef struct 
{
    m0_cst_uint32_t (* atomic_test_start_address) (void);   /**< Start address of the atomic test */
    m0_cst_uint32_t expected_signature;                     /**< Expected signature of the atomic test */
    m0_cst_uint32_t raw_signature;                          /**< Raw signature of the atomic test */
} m0_cst_atomic_test_icst_DESC_t;

/*==================================================================================================
 *                                      GLOBAL VARIABLES
==================================================================================================*/
extern const m0_cst_atomic_test_icst_DESC_t m0_cst_atomic_test_desc[M0_CST_TESTS_NUM];

#endif /* M0_CST_TEST_DATA_H */
