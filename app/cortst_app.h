/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file cortst_app.h
 * @brief Core Test application module header
 */

#ifndef CORTST_APP_H
#define CORTST_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "cortst_config.h"

/*==================================================================================================
 *                                    FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief Run all core tests at startup and verify the accumulated signature.
 * @details Executes the full core test suite (test 0 to M0_CST_TESTS_NUM - 1)
 *          and asserts that the accumulated signature matches the expected value.
 */
void CorTst_RunStartupTest(void);

/**
 * @brief Run a single core test in runtime mode.
 * @details Executes one atomic core test at the given index, verifies its
 *          signature, and auto-advances to the next test ID on the next call.
 *          Tests cycle from 0 to M0_CST_TESTS_NUM - 1.
 */
void CorTst_RunRuntimeTest(void);

#ifdef __cplusplus
}
#endif

#endif /* CORTST_APP_H */
