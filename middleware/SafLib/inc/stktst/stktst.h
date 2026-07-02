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
 * @file stktst.h
 */

#ifndef STKTST_H
#define STKTST_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "stktst_types.h"
#include "stktst_config_defines.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#if STKTST_SAFMGR_SUPPORT
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                  GLOBAL CONSTANT DECLARATIONS
==================================================================================================*/
#if STKTST_SAFMGR_SUPPORT
/** @brief   StkTst driver fault injection test object structure */
extern const SafMgr_TestObjectType StkTst_InjectTestObject;
/** @brief   SafMgr driver startup test object structure */
extern const SafMgr_TestObjectType StkTst_StartupTestObject;
/** @brief   StkTst driver runtime test object structure */
extern const SafMgr_TestObjectType StkTst_RuntimeTestObject;
#endif

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief       Service for StkTst initialization.
 * @param[in]   ConfigPtr Pointer to configuration set
 * @return      void
 */
void StkTst_Init(const StkTst_ConfigType *ConfigPtr);

/**
 * @brief       Service for StkTst De-Initialization.
 * @return      void
 */

void StkTst_DeInit(void);

/**
 * @brief       Service for StkTst fault injection.
 * @return      bool
 * @retval      true Fault injected successfully
 * @retval      false Fault not injected
 */
bool StkTst_InjectFault(void);

/**
 * @brief       Cyclically called by scheduler to perform processing of Stack Test.
 * @return      void
 */
void StkTst_MainFunction(void);

/**
 * @brief       Service to get result of the last executed Stack Test.
 * @return      StkTst_ResultType
 * @retval      STKTST_RESULT_NOT_TESTED Test not executed
 * @retval      STKTST_RESULT_OK Test passed
 * @retval      STKTST_RESULT_NOT_OK Test failed
 */
StkTst_ResultType StkTst_GetResult(void);


#ifdef __cplusplus
}
#endif

#endif /* STKTST_H */

/** @} */
