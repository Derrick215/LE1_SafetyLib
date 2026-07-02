/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file ecctst_app.c
 * @brief ECC Test application module implementation
 */

#include "ecctst_app.h"

void EccTst_RunTest(void)
{
    EccTst_ResultStatusType TempRst = ECCTST_NOT_TESTED;
    EccTst_InjectErrDetailType TempErrDetail;

    /* Run ECC test. */
    EccTst_MainFunction();
    TempRst = EccTst_GetTestResult();
    if (TempRst != ECCTST_OK)
    {
        EccTst_GetErrorDetail(&TempErrDetail);
        while (1)
        {}
    }
    EccTst_DeInit();
}
