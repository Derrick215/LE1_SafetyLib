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

/******************************************************************************
* Includes
******************************************************************************/
#include "m0_cst_typedefs.h"
#include "m0_cst_test_shell.h"
#include "m0_cst_data.h"
#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

/******************************************************************************
* Defines
******************************************************************************/
#define M0_CST_FAULT_INJECT                        0x53481521U
#define M0_CST_DEFAULT_FAULT_INJECT_TEST_INDEX     0xFFFFFFFFU

/******************************************************************************
* Global variables
******************************************************************************/
/* This variable contains the number of the most recently executed atomic test */
m0_cst_uint32_t m0_cst_last_executed_test_number = 0xFFFFFFFFUL;
m0_cst_uint32_t m0_cst_fault_inject_value = 0x00000000UL;
m0_cst_uint32_t m0_cst_fault_inject_test_index = M0_CST_DEFAULT_FAULT_INJECT_TEST_INDEX;

/******************************************************************************
* Function implementation
******************************************************************************/
/**
 * @brief       This function is used to execute the core tests
 * @param[in]   start Start test ID
 * @param[in]   end End test ID
 * @return      m0_cst_uint32_t
 * @retval      M0_CST_WRONG_RANGE If the range of the tests is wrong 
 * @retval      !M0_CST_WRONG_RANGE Accumulated signature of the executed tests
 */
m0_cst_uint32_t m0_cst_execute_core_tests(m0_cst_uint32_t start, m0_cst_uint32_t end)
{
    m0_cst_uint32_t i;
    m0_cst_uint32_t atomic_test_result;
    m0_cst_uint32_t converted_atomic_test_result;
    m0_cst_uint32_t (* atomic_test_start_address) (void);
    m0_cst_uint32_t return_value;

    m0_cst_fault_inject_value = 0U;
    m0_cst_accumulated_signature = 0U;

    return_value = 0U;

    if ((end < start) || (end >= M0_CST_TESTS_NUM))
    {
        return_value = M0_CST_WRONG_RANGE;
    }
    else
    {
        i = start;

        while (i <= end)
        {
            m0_cst_last_executed_test_number = i;

            atomic_test_start_address = m0_cst_atomic_test_desc[i].atomic_test_start_address;

            if (i == m0_cst_fault_inject_test_index)
            {
                m0_cst_fault_inject_value = M0_CST_FAULT_INJECT;
                m0_cst_fault_inject_test_index = M0_CST_DEFAULT_FAULT_INJECT_TEST_INDEX;
            }
            /* Execute the current core test and retrieve its result... */
            atomic_test_result = atomic_test_start_address();

            /* Check whether the result of the executed test is correct or not... */
            if ((atomic_test_result & 0x80000000U) != 0U)
            {
                converted_atomic_test_result = ((atomic_test_result << 1U) | 0x00000001U);
            }
            else
            {
                converted_atomic_test_result = (atomic_test_result << 1U);
            }
            converted_atomic_test_result ^= atomic_test_result;

            if (converted_atomic_test_result != m0_cst_atomic_test_desc[i].expected_signature)
            {
                return_value = atomic_test_result;
                break;
            }
            else
            {
                return_value ^= atomic_test_result;
            }

            i ++;

        } /* while (i <= end) */

    } /* else / if ((end < start) || (end >= CST_TESTS_NUM)) */

    return return_value;
}
