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

/*!
 * @file cortst.c
 */

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "cortst.h"
#if CORTST_SAFMGR_SUPPORTED
#include "cortst_config.h"

/*==================================================================================================
 *                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
static bool CorTst_SafMgrStartupMain(void);
static bool CorTst_SafMgrRuntimeMain(void);
static SafMgr_ResultType CorTst_SafMgrStartupGetRes(void);
static SafMgr_ResultType CorTst_SafMgrRuntimeGetRes(void);

/*==================================================================================================
 *                                        GLOBAL CONSTANTS
==================================================================================================*/
/** @brief   CorTst driver startup test object structure */
const SafMgr_TestObjectType CorTst_StartupTestObject =
{
    .InitFunc   = NULL,
    .DeInitFunc = NULL,
    .MainFunc   = CorTst_SafMgrStartupMain,
    .GetResFunc = CorTst_SafMgrStartupGetRes,
    .GetErrFunc = NULL
};

/** @brief   CorTst driver runtime test object structure */
const SafMgr_TestObjectType CorTst_RuntimeTestObject =
{
    .InitFunc   = NULL,
    .DeInitFunc = NULL,
    .MainFunc   = CorTst_SafMgrRuntimeMain,
    .GetResFunc = CorTst_SafMgrRuntimeGetRes,
    .GetErrFunc = NULL
};

/*==================================================================================================
 *                                       GLOBAL VARIABLES
==================================================================================================*/
/**
 * @brief   Test result of the CorTst driver for SafMgr.
 */
static SafMgr_ResultType CorTst_StartupResult = SAFMGR_RESULT_NOT_TESTED;
static SafMgr_ResultType CorTst_RuntimeResult = SAFMGR_RESULT_NOT_TESTED;

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/
/**
 * @brief       Service for startup test main function of the CorTst driver for SafMgr.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
static bool CorTst_SafMgrStartupMain(void)
{
    uint32_t Signature;

    Signature = m0_cst_execute_core_tests(0U, M0_CST_TESTS_NUM - 1U);
    if (M0_CST_ACCUMULATED_SIGNATURE != Signature)
    {
        CorTst_StartupResult = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        CorTst_StartupResult = SAFMGR_RESULT_OK;
    }

    return true;
}

/**
 * @brief       Service for runtime test main function of the CorTst driver for SafMgr.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
static bool CorTst_SafMgrRuntimeMain(void)
{
    static uint8_t TestId = 0U;
    uint32_t Signature;

    /* Run only one atomic test once. */
    Signature = m0_cst_execute_core_tests(TestId, TestId);
    if (m0_cst_atomic_test_desc[TestId].raw_signature != Signature)
    {
        CorTst_RuntimeResult = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        CorTst_RuntimeResult = SAFMGR_RESULT_OK;
    }

    /* Start another atomic test. */
    ++TestId;
    if (M0_CST_TESTS_NUM == TestId)
    {
        TestId = 0U;
    }

    return true;
}

/**
 * @brief       Service for getting startup test result of the CorTst driver for SafMgr.
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType CorTst_SafMgrStartupGetRes(void)
{
    return CorTst_StartupResult;
}

/**
 * @brief       Service for getting runtime test result of the CorTst driver for SafMgr.
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType CorTst_SafMgrRuntimeGetRes(void)
{
    return CorTst_RuntimeResult;
}

#endif /* CORTST_SAFMGR_SUPPORTED */

#ifdef __cplusplus
}
#endif
