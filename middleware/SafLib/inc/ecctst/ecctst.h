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
* @file ecctst.h
*/

#ifndef ECCTST_H
#define ECCTST_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
================================================================================================*/

#include "ecctst_types.h"
#if defined (ECCTST_ENABLE_FLASH_ECC_TEST)
#include "ecctst_fls.h"
#endif
#if defined (ECCTST_ENABLE_RAM_ECC_TEST)
#include "ecctst_ram.h"
#endif
#if (ECCTST_SAFMGR_SUPPORTED == true)
#include "safmgr_types.h"
#endif

/*==================================================================================================
*                                    EXTERNAL CONSTANTS
================================================================================================*/
#if (ECCTST_SAFMGR_SUPPORTED == true)
extern const SafMgr_TestObjectType EccTst_InjectTestObject;
#endif


/*==================================================================================================
 *                                  FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief  Service for ecc test init
 *
 * @param[in] ConfigPtr
 * @return bool    true: Ecc test initialization success
 *                 false: Ecc test initialization failed
 */
bool EccTst_Init(EccTst_ConfigType const *ConfigPtr);

/**
 * @brief Service for running all configuration ecc test of the EccTst module.
 *
 * @return bool  true: Ecc test running success
 *               false: Ecc test running failed
 */
bool EccTst_MainFunction(void);
/**
 * @brief  service for getting the ecc test result of the EccTst module.
 *
 * @return EccTst_ResultStatusType  ECCTST_NOT_TESTED:The ecc test not run or completed
 *                                  ECCTST_OK: The ecc test test result is OK
 *                                  ECCTST_NOT_OK: Flash ecc test result is not OK
 */
EccTst_ResultStatusType EccTst_GetTestResult(void);

/**
 * @brief service for getting the ecc test err details of the EccTst module.
 *
 * @param[out] EccErrorDetailPtr  Pointer to the structure of ecc error detail data.
 * @return void
 */
void EccTst_GetErrorDetail(EccTst_InjectErrDetailType *EccErrorDetailPtr);

/**
 * @brief service for de-init ecc test module
 *
 * @return bool
 */
bool EccTst_DeInit(void);

#if (ECCTST_SAFMGR_SUPPORTED == true)
/**
 * @brief service for initialization of the EccTst module for SafMgr.
 *
 * @return bool
 * @retval true initialization was successful
 * @retval false initialization was not successful
 */
bool EccTst_SafMgrInit(void);

/**
 * @brief service for de-initialization of the EccTst module for SafMgr.
 *
 * @return bool
 * @retval true de-initialization was successful
 * @retval false de-initialization was not successful
 */
bool EccTst_SafMgrDeInit(void);

/**
 * @brief service for inject test main function of the EccTst module for SafMgr.
 *
 * @return bool
 * @retval true main function was successful
 * @retval false main function was not successful
 */

bool EccTst_SafMgrInjectMain(void);

/**
 * @brief service for getting the inject test result of the EccTst module for SafMgr.
 *
 * @return SafMgr_ResultType
 * @retval SAFMGR_RESULT_OK inject test result is OK
 * @retval SAFMGR_RESULT_NOT_OK inject test result is not OK
 * @retval SAFMGR_RESULT_NOT_TESTED inject test is not completed
 */
SafMgr_ResultType  EccTst_SafMgrGetInjectRes(void);

#endif /* (ECCTST_SAFMGR_SUPPORTED == true) */

#ifdef __cplusplus
}
#endif
#endif /* ECCTST_H */
/** @} */