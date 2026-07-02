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

/**
 * @file clktst.h
 */

#ifndef CLKTST_H
#define CLKTST_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                          INCLUDE FILES
==================================================================================================*/
#include "clktst_types.h"
#include "device_registers.h"

/*==================================================================================================
 *                                         GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief ClkTst initialize function.
 */
void ClkTst_Init(const ClkTst_ConfigType *ConfigPtr);

/**
 * @brief ClkTst deinitialize function.
 */
void ClkTst_DeInit(void);

/**
 * @brief ClkTst main function.
 */
void ClkTst_StartTest(void);

/**
 * @brief inject the error defined in configuration.
 */
void ClkTst_SetInject(void);

/**
 * @brief Clear the error injected by ClkTst_SetInject().
 *
 */
void ClkTst_ClearInject(void);

/**
 * @brief Return the result of ClkTst.
 */
ClkTst_ResultType ClkTst_GetResult(void);

#ifdef __cplusplus
}
#endif

#endif /* End of file ClkTst.h */
