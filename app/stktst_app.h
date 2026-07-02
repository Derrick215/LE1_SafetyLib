/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file stktst_app.h
 * @brief Stack Test application module header
 */

#ifndef STKTST_APP_H
#define STKTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "stktst_config.h"

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Stack overflow callback, invoked when stack overflow is detected.
 */
void StkTst_StackOverflowCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* STKTST_APP_H */
