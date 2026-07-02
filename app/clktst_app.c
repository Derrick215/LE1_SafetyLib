/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file clktst_app.c
 * @brief Clock Test application module implementation
 */

#include "clktst_app.h"

void ClkTst_RunTest(void)
{
    /* Start clock test. */
    ClkTst_StartTest();
    DEV_ASSERT(CLKTST_RESULT_OK == ClkTst_GetResult());
    ClkTst_DeInit();
}
