/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file ramtst_app.h
 * @brief RAM Test application module header
 */

#ifndef RAMTST_APP_H
#define RAMTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "ramtst_config.h"

/*==================================================================================================
 *                                  EXTERNAL FUNCTION DECLARATIONS
==================================================================================================*/
extern void RamInit1(void);
extern void VectorTableCopy(void);
extern void RamInit2(void);

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run the RAM test at startup (only on power-on reset).
 * @details This function must be called very early in main(), before any
 *          RAM-dependent initialization. On POR, it executes the RAM March
 *          test, then restores RAM contents (data/bss/vector table).
 *          It then checks the test result and halts on failure.
 */
void RamTst_RunStartupTest(void);

#ifdef __cplusplus
}
#endif

#endif /* RAMTST_APP_H */
