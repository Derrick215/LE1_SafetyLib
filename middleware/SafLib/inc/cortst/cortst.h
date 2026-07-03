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
 * @file cortst.h
 */

#ifndef CORTST_H
#define CORTST_H

#ifdef __cplusplus
extern "C"
{
#endif

/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "m0_cst_config.h"
#if CORTST_SAFMGR_SUPPORTED
#include "safmgr_types.h"

/*==================================================================================================
 *                                  GLOBAL CONSTANT DECLARATIONS
==================================================================================================*/
/** @brief   SafMgr driver startup test object structure */
extern const SafMgr_TestObjectType CorTst_StartupTestObject;
/** @brief   CorTst driver runtime test object structure */
extern const SafMgr_TestObjectType CorTst_RuntimeTestObject;
#endif

#endif /* CORTST_H */

/** @} */
