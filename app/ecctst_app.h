/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file ecctst_app.h
 * @brief ECC Test application module header
 */

#ifndef ECCTST_APP_H
#define ECCTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "ecctst_config.h"

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run the ECC test (execute test, check result, de-init).
 */
void EccTst_RunTest(void);

#ifdef __cplusplus
}
#endif

#endif /* ECCTST_APP_H */
