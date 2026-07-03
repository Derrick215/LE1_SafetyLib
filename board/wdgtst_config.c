/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * @file wdgtst_config.c
 * @brief
 *
 */


#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "wdgtst_types.h"

/*==================================================================================================
 *                                       FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief WdgTst Wdg callback.
 */
void WdgTst_WdgCallback(void);

/*==================================================================================================
 *                                      GLOBAL CONSTANTS
==================================================================================================*/
static const Wdg_ConfigType WdgTst_WdgConfig =
{
    .Config =
    {
        .clockSource = WDG_LPO_CLOCK,
        .opMode =
        {
            .deepsleep = true,
            .debug = false
        },
        .updateEnable = true,
        .intEnable = true,
        .winEnable = true,
        .windowValue = 0U,
        .timeoutValue = 0x300U,
        .apbErrorResetEnable = true
    },
    .Callback = WdgTst_WdgCallback
};

/**
 * @brief   WdgTst Configuration
 */
const WdgTst_ConfigType WdgTst_Config =
{
    .WdgConfig = &WdgTst_WdgConfig,
};

#ifdef __cplusplus
}
#endif

/** @} */
