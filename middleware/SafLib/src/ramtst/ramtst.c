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
 * @file ramtst.c
 */

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "ramtst.h"

/*==================================================================================================
 *                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#if RAMTST_SAFMGR_SUPPORTED
static SafMgr_ResultType RamTst_SafMgrStartupGetRes(void);
#endif

/*==================================================================================================
 *                                        GLOBAL CONSTANTS
==================================================================================================*/
#if RAMTST_SAFMGR_SUPPORTED
/** @brief   RamTst driver startup test object structure */
const SafMgr_TestObjectType RamTst_StartupTestObject =
{
    .InitFunc   = NULL,
    .DeInitFunc = NULL,
    .MainFunc   = NULL,
    .GetResFunc = RamTst_SafMgrStartupGetRes,
    .GetErrFunc = NULL
};
#endif

/*==================================================================================================
 *                                       GLOBAL VARIABLES
==================================================================================================*/
/**
 * @brief   RamTst driver state structure
 */
__attribute__((section(".bss.ramtst"))) volatile static RamTst_ResultType RamTst_Result;

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/
#if RAMTST_SAFMGR_SUPPORTED
/**
 * @brief       Service for getting startup test result of the RamTst driver for SafMgr.
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType RamTst_SafMgrStartupGetRes(void)
{
    SafMgr_ResultType ReturnResult;

    if (RAMTST_OK == RamTst_Result.TestStatus)
    {
        ReturnResult = SAFMGR_RESULT_OK;
    }
    else if (RAMTST_NOT_OK == RamTst_Result.TestStatus)
    {
        ReturnResult = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        ReturnResult = SAFMGR_RESULT_NOT_TESTED;
    }

    return ReturnResult;
}
#endif /* RAMTST_SAFMGR_SUPPORTED */

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief       Service returns the result of the last executed RAM Test.
 * @return      RamTst_ResultType
 */
RamTst_ResultType RamTst_GetResult(void)
{
    return RamTst_Result;
}

#ifdef __cplusplus
}
#endif
