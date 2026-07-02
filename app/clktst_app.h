/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file clktst_app.h
 * @brief Clock Test application module header
 */

#ifndef CLKTST_APP_H
#define CLKTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "clktst_config.h"

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run the clock test (start test, check result, de-init).
 */
void ClkTst_RunTest(void);

#ifdef __cplusplus
}
#endif

#endif /* CLKTST_APP_H */
