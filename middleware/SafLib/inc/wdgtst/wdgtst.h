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
 * @file wdgtst.h
 */

#ifndef WDGTST_H
#define WDGTST_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "wdgtst_types.h"
#include "wdgtst_config_defines.h"
#if WDGTST_SAFMGR_SUPPORTED
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                  GLOBAL CONSTANT DECLARATIONS
==================================================================================================*/
#if WDGTST_SAFMGR_SUPPORTED
/** @brief   WdgTst driver fault injection test object structure */
extern const SafMgr_TestObjectType WdgTst_InjectTestObject;
#endif

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief   WdgTst interrupt handler.
 * @details This function handles the WdgTst interrupt.
 * @return  void
 */
void WdgTst_Isr(void);

/**
 * @brief       Service for WdgTst initialization.
 * @param[in]   ConfigPtr Pointer to configuration set
 * @return      void
 */
void WdgTst_Init(const WdgTst_ConfigType *ConfigPtr);

/**
 * @brief       Service for WdgTst De-Initialization.
 * @return      void
 */
void WdgTst_DeInit(void);

/**
 * @brief       Service for executing Watchdog Test.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
bool WdgTst_Start(void);

/**
 * @brief       Service returns the result of the last executed Watchdog Test.
 * @return      WdgTst_ResultType
 * @retval      WDGTST_RESULT_OK Test passed
 * @retval      WDGTST_RESULT_NOT_OK Test failed
 * @retval      WDGTST_RESULT_NOT_TESTED Test not executed
 */
WdgTst_ResultType WdgTst_GetResult(void);

/**
 * @brief       WdgTst WDG interrupt callback.
 * @return      void
 */
void WdgTst_WdgCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* WDGTST_H */

/** @} */
