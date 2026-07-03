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
 * @file ramtst.h
 */

#ifndef RAMTST_H
#define RAMTST_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "ramtst_types.h"
#include "ramtst_config_defines.h"
#if RAMTST_SAFMGR_SUPPORTED
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                  GLOBAL CONSTANT DECLARATIONS
==================================================================================================*/
#if RAMTST_SAFMGR_SUPPORTED
/** @brief   SafMgr driver startup test object structure */
extern const SafMgr_TestObjectType RamTst_StartupTestObject;
#endif

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief       Service returns the result of the last executed RAM Test.
 * @return      RamTst_ResultType
 */
RamTst_ResultType RamTst_GetResult(void);
/**
 * @brief       Service to start the RAM Test.
 * @details     This function is used to start the RAM Test.
 * @return      void
 */
void RamTst_Main(void);

#ifdef __cplusplus
}
#endif

#endif /* RAMTST_H */

/** @} */
