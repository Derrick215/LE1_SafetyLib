/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file cortst_app.c
 * @brief Core Test application module implementation
 */

#include "cortst_app.h"
#include "devassert.h"

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/

void CorTst_RunStartupTest(void)
{
    m0_cst_uint32_t Signature;

    /* Execute all core tests (startup mode) and get accumulated signature */
    Signature = m0_cst_execute_core_tests(0U, (m0_cst_uint32_t)(M0_CST_TESTS_NUM - 1U));

    /* Verify the accumulated signature matches the expected value */
    DEV_ASSERT(M0_CST_ACCUMULATED_SIGNATURE == Signature);

    /* Suppress unused variable warning when DEV_ASSERT is compiled out */
    (void)Signature;
}

void CorTst_RunRuntimeTest(void)
{
    static m0_cst_uint8_t TestId = 0U;
    m0_cst_uint32_t Signature;

    /* Execute a single atomic core test */
    Signature = m0_cst_execute_core_tests((m0_cst_uint32_t)TestId, (m0_cst_uint32_t)TestId);

    /* Verify the test signature matches the expected value for this test */
    DEV_ASSERT(m0_cst_atomic_test_desc[TestId].raw_signature == Signature);

    /* Advance to next test, wrapping around */
    TestId++;
    if (TestId >= (m0_cst_uint8_t)M0_CST_TESTS_NUM)
    {
        TestId = 0U;
    }

    /* Suppress unused variable warning when DEV_ASSERT is compiled out */
    (void)Signature;
}
