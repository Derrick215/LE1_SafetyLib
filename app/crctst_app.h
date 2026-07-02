/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file crctst_app.h
 * @brief CRC Test application module header
 */

#ifndef CRCTST_APP_H
#define CRCTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "crctst_config.h"
#include <stdint.h>

/*==================================================================================================
 *                              GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern uint8_t CrcTst_BgndComplete;
extern uint8_t CrcTst_BgndTimeOut;

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief CRC test completion callback.
 */
void TestCRC_Complete(void);

/**
 * @brief Main CRC test function, runs foreground/injection/background tests.
 */
void Mcal_TestCrc(void);

#ifdef __cplusplus
}
#endif

#endif /* CRCTST_APP_H */
