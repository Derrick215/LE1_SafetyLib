/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file wdgtst_app.h
 * @brief Watchdog Test application module header
 */

#ifndef WDGTST_APP_H
#define WDGTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "wdgtst_config.h"

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run the watchdog test at startup.
 * @details On first boot after POR, this function initializes the WDG test,
 *          starts it (which triggers a watchdog reset), and verifies the result.
 *          On subsequent boots (after the WDG reset), it simply verifies that
 *          the previous test passed.
 */
void WdgTst_RunTest(void);

#ifdef __cplusplus
}
#endif

#endif /* WDGTST_APP_H */
