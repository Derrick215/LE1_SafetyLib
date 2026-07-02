/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * YUNTU Confidential. This software is owned or controlled by YUNTU and may
 * only be used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or otherwise
 * using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms. If you do not agree to be
 * bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software. The production use license in
 * Section 2.3 is expressly granted for this software.
 */
/*!
* @file ecctst_fls.h
*/
#ifndef ECCTST_FLS_H
#define ECCTST_FLS_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
================================================================================================*/

#include "ecctst_types.h"


/*==================================================================================================
 *                                             FUNCTIONS
==================================================================================================*/
/**
 * @brief Flash ecc test initialization.
 *
 * @param FlsEccTstConfigPtr  Flash ecc test configuration pointer
 * @return bool   true: Flash ecc test initialization success
 *                false: Flash ecc test initialization failed
 */
bool EccTst_Lld_Fls_Init(FlsEcc_ConfigType const *FlsEccTstConfigPtr);

/**
 * @brief Flash ecc test main function.
 *
 * @return Std_ReturnType   true: Flash ecc test execution success
 *                          false: Flash ecc test execution failed
 */
bool EccTst_Lld_Fls_MainFunction(void);

/**
 * @brief Get flash ecc test result.
 *
 * @return FlsEcc_ResultStatusType  FLSECC_NOT_TESTED: Flash ecc test is not running
 *                                  FLSECC_OK: Flash ecc test result is OK
 *                                  FLSECC_NOT_OK: Flash ecc test result is not OK
 */
FlsEcc_ResultStatusType EccTst_Lld_Fls_GetTestResult(void);

/**
 * @brief Get flash ecc test error detail.
 *
 * @param[out] ErrorDetailsPtr   Flash ecc test error details pointer
 * @return void
 */
void EccTst_Lld_Fls_GetErrorDetail(FlsEcc_ResultType *ErrorDetailsPtr);

/**
 * @brief Flash ecc test error interrupt process.
 *
 * @return void
 */
void EccTst_Lld_Fls_EccErrIrqProcess(void);

/**
 * @brief Flash ecc test de-init
 *
 * @return void
 */
void EccTst_Lld_Fls_DeInit(void);

#ifdef __cplusplus
}
#endif
#endif /* ECCTST_FLS_H */
/** @} */