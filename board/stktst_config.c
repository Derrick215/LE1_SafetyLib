/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * @file stktst_config.c
 * @brief
 *
 */


#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "stktst_config.h"
#include "stktst.h"

/*==================================================================================================
 *                                      GLOBAL CONSTANTS
==================================================================================================*/
extern uint32_t STACK_end[];
extern uint32_t STACK_start[];

/**
 * @brief   StkTst Configuration
 */
const StkTst_ConfigType StkTst_Config =
{
    .TopAddr = (uint32_t)(STACK_end),
    .BotAddr = (uint32_t)(STACK_start),
    .PadValue = 0xDEADBEAFU,
    .InjValue = 0xA5A55A5AU,
    .DetSize = 16U,
    .OrgSign = 0x7AB6FABCU,
    .InjSign = 0x205C5516U,
    .OvfCbk = StkTst_StackOverflowCallback
};

#ifdef __cplusplus
}
#endif

/** @} */
