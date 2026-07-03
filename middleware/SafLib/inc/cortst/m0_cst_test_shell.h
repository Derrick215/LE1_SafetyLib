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

#ifndef M0_CST_TEST_SHELL_H
#define M0_CST_TEST_SHELL_H


/******************************************************************************
* Includes
******************************************************************************/
#include "m0_cst_typedefs.h"


/******************************************************************************
* Defines
******************************************************************************/
/* Return values for the m0_cst_execute_core_tests function */
#define M0_CST_WRONG_RANGE              0xFF030303U
#define M0_CST_ACCUMULATED_SIGNATURE    0x598714C0U

/******************************************************************************
* Global Variables
******************************************************************************/

extern m0_cst_uint32_t m0_cst_last_executed_test_number;
extern m0_cst_vuint32_t m0_cst_accumulated_signature;
extern m0_cst_uint32_t m0_cst_fault_inject_test_index;


/******************************************************************************
* Global functions
******************************************************************************/
/**
 * @brief       This function is used to execute the core tests
 * @param[in]   start Start test ID
 * @param[in]   end End test ID
 * @return      m0_cst_uint32_t
 * @retval      M0_CST_WRONG_RANGE If the range of the tests is wrong 
 * @retval      !M0_CST_WRONG_RANGE Accumulated signature of the executed tests
 */
m0_cst_uint32_t m0_cst_execute_core_tests(m0_cst_uint32_t start, m0_cst_uint32_t end);


#endif /* M0_CST_TEST_SHELL_H */
