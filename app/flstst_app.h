/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file flstst_app.h
 * @brief Flash Safety Test application module header
 */

#ifndef FLSTST_APP_H
#define FLSTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "flstst_config.h"
#include <stdbool.h>
#include <stdint.h>
#include "main.h"
/*==================================================================================================
 *                              GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern bool FlsTst_BgndTaskFlag;
extern bool FlsTst_DemoAbortEn;
extern bool FlsTst_DemoSuspendEn;
extern bool FlsTst_DemoResumeEn;
extern bool FlsTst_WriteSignatureMenu;
extern uint32_t FlsTst_FgndErrCnt;
extern uint32_t FlsTst_BgndErrCnt;
extern uint32_t FlsTst_InjectErrCnt;

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run the FLS inject test at startup.
 */
void FlsTst_RunInjectTest(void);

/**
 * @brief Process background test in main loop.
 */
void FlsTst_ProcessBgnd(void);

/**
 * @brief Background test completion callback.
 */
void FlsTst_BgndCallback(void);

/**
 * @brief Timer ISR handler for periodic foreground test.
 */
void FlsTst_TimerIsr(void);

/**
 * @brief Write CRC signature to flash.
 */
void FlsTst_WriteSignature(void);

/**
 * @brief Initialize pTMR for foreground test scheduling.
 */
void FlsTst_InitTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* FLSTST_APP_H */
