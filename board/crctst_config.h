/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file crctst_cfg.h
 * @brief 
 * 
 */


#ifndef CRCTST_CONFIG_H
#define CRCTST_CONFIG_H

#ifdef __cplusplus
extern "C"{
#endif

/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "crctst.h"

/*==================================================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/*==================================================================================================
*                                       DEFINITIONS AND MACROS
==================================================================================================*/
/**
* @brief   Define register signature in flash support.
* @details If support,the register signature will be store in flash or in ram.
*/
#define CRCTST_SIGINFLASH_SUPPORT                  (false)

/*==================================================================================================
*                              external function declarations
==================================================================================================*/
  extern void TestCRC_Complete(void);/**< Pointer to the Crc Test completion callback function */
/*==================================================================================================
*                              global variable declarations
==================================================================================================*/
extern CrcTst_ConfigType CrcTst_Config;

#ifdef __cplusplus
}
#endif
#endif