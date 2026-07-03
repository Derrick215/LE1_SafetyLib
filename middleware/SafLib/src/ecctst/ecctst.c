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

#ifdef __cplusplus
extern "C" {
#endif


/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "ecctst_config.h"
#include "device_registers.h"


/*=================================================================================================
 *                                      LOCAL MACROS
=================================================================================================*/

/*=================================================================================================
 *                                      LOCAL CONSTANTS
=================================================================================================*/
#if (ECCTST_SAFMGR_SUPPORTED == true)
/** @brief   EccTst driver fault injection test object structure */
const SafMgr_TestObjectType EccTst_InjectTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)EccTst_SafMgrInit,
    .DeInitFunc = EccTst_DeInit,
    .MainFunc   = (SafMgr_MainFunctionType)EccTst_SafMgrInjectMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)EccTst_SafMgrGetInjectRes,
    .GetErrFunc = NULL
};
#endif 
/*=================================================================================================
 *                                      LOCAL VARIABLES
=================================================================================================*/
static const EccTst_ConfigType *EccTst_ConfigPtr = NULL;
/*=================================================================================================
 *                                      GLOBAL VARIABLES
=================================================================================================*/

/*=================================================================================================
 *                                       LOCAL FUNCTIONS
=================================================================================================*/

/*=================================================================================================
 *                                       GLOBAL FUNCTIONS
=================================================================================================*/
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Init
 * Description   : service for initialization of the EccTst module.
 *
 *END**************************************************************************/
bool EccTst_Init(EccTst_ConfigType const *ConfigPtr)
{
    DEV_ASSERT(ConfigPtr == NULL);
    DEV_ASSERT(EccTst_ConfigPtr == NULL);
    /* Local variable to hold the return value of the function */
    bool retVal = (bool)true;
    if (NULL != EccTst_ConfigPtr)
    {
        retVal =false;
    }
    if (true == retVal)
    {

        if (NULL != ConfigPtr)
        {
            retVal = false;
        }
        else
        {
            EccTst_ConfigPtr = &EccTst_Config;
        }
    }
    if (true == retVal)
    {
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
        /* Initialize flash ecc test */
        retVal = EccTst_Lld_Fls_Init(EccTst_ConfigPtr->FlsEccConfig);
#endif /* #if defined(ECCTST_ENABLE_FLASH_ECC_TEST) */

#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
        /* Initialize ram ecc test */
        retVal |= EccTst_Lld_Ram_Init(EccTst_ConfigPtr->RamEccConfig);
#endif /* #if defined(ECCTST_ENABLE_RAM_ECC_TEST) */
    }
    return retVal;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_MainFunction
 * Description   : service for running all configuration ecc test of the EccTst module.
 *
 *END**************************************************************************/
bool EccTst_MainFunction(void)
{
    /* Local variable to hold the return value of the function */
    bool retValue = true;
    if (NULL == EccTst_ConfigPtr)
    {
        retValue = false;
    }
    else
    {
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
        /* Execute flash ecc test */
        // retValue = EccTst_Lld_Fls_MainFunction();
#endif /* #if defined(ECCTST_ENABLE_FLASH_ECC_TEST) */

#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
        /* Execute ram ecc test */
#ifdef ECCTST_ENABLE_USER_MODE_SUPPORT
        retValue = (bool)(retValue | OsIf_Trusted_Call_Return(EccTst_Lld_Ram_MainFunction));
#else
        retValue |= EccTst_Lld_Ram_MainFunction();
#endif /* #ifdef ECCTST_ENABLE_USER_MODE_SUPPORT */
#endif /* #if defined(ECCTST_ENABLE_RAM_ECC_TEST) */
    }
    return retValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_GetTestResult
 * Description   : service for getting the ecc test result of the EccTst module.
 *
 *END**************************************************************************/
EccTst_ResultStatusType EccTst_GetTestResult(void)
{
    /* Local variable to hold the return value of the function */
    EccTst_ResultStatusType retValue = ECCTST_OK;
    uint8_t ErrObj = 0U;
    if (NULL == EccTst_ConfigPtr)
    {
        retValue = ECCTST_NOT_TESTED;
    }
    else
    {
        /* Get flash ecc test result  is not tested or not*/
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
        FlsEcc_ResultStatusType FlsEccTempRst = EccTst_Lld_Fls_GetTestResult();
        if (FLSECC_NOT_TESTED == FlsEccTempRst)
        {
            ErrObj |= (uint8_t)ECCTST_FLASH_ECC;
        }
        else if (FLSECC_NOT_OK == FlsEccTempRst)
        {
            retValue = ECCTST_NOT_OK;
        }
        else
        {
            /*do nothing*/
        }
#endif /* #if defined(ECCTST_ENABLE_FLASH_ECC_TEST) */

        /* Get ram ecc test result  is not tested or not*/
#if defined(ECCTST_ENABLE_RAM_ECC_TEST)

        if (false == EccTst_Lld_Ram_GetTestResult())
        {
            retValue = ECCTST_NOT_OK;
        }
#endif
        /*mux judge the result is not tested or not*/
        if (0U != ErrObj)
        {
            retValue = ECCTST_NOT_TESTED;
        }
    }
    return retValue;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_GetErrorDetail
 * Description   : service for getting error detail information of the EccTst module.
 *
 *END**************************************************************************/
void EccTst_GetErrorDetail(EccTst_InjectErrDetailType *EccErrorDetailPtr)
{
    DEV_ASSERT(EccErrorDetailPtr == NULL);

    /* Get flash ecc test error detail information */
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
    EccTst_Lld_Fls_GetErrorDetail(&EccErrorDetailPtr->FlsEccResultDetails);
#endif /* #if defined(ECCTST_ENABLE_FLASH_ECC_TEST) */

#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
    EccTst_Lld_Ram_GetErrorDetail(&EccErrorDetailPtr->RamEccResultDetails);
#endif /* #if defined(ECCTST_ENABLE_RAM_ECC_TEST) */ 
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_DeInit
 * Description   : service for getting the ecc test result of the EccTst module.
 *
 *END**************************************************************************/
bool EccTst_DeInit(void)
{
    /* Local variable to hold the return value of the function */
    bool retValue = true;
    if (NULL == EccTst_ConfigPtr)
    {
        retValue = false;
    }
    else
    {
        /* De-init the flash ecc test */
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
        EccTst_Lld_Fls_DeInit();
#endif /* #if defined(ECCTST_ENABLE_FLASH_ECC_TEST) */

#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
#ifdef ECCTST_ENABLE_USER_MODE_SUPPORT
        (void)OsIf_Trusted_Call_Return(EccTst_Lld_Ram_DeInit);
#else
        retValue = EccTst_Lld_Ram_DeInit();
#endif /* #ifdef ECCTST_ENABLE_USER_MODE_SUPPORT */

#endif /* #if defined(ECCTST_ENABLE_RAM_ECC_TEST) */
        EccTst_ConfigPtr = NULL;
    }
    return retValue;
}



#if (ECCTST_SAFMGR_SUPPORTED==true)

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_SafMgrInit
 * Description   : service for initialization of the EccTst module for SafMgr.
 *
 *END**************************************************************************/
bool EccTst_SafMgrInit(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;

    ReturnValue = EccTst_Init(NULL);

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_SafMgrDeInit
 * Description   : service for de-initialization of the EccTst module for SafMgr.
 *
 *END**************************************************************************/
bool EccTst_SafMgrDeInit(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;

    ReturnValue = EccTst_DeInit();

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_SafMgrInjectMain
 * Description   : service for inject test main function of the
 *                 EccTst module for SafMgr.
 *
 *END**************************************************************************/
bool EccTst_SafMgrInjectMain(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;

    ReturnValue = EccTst_MainFunction();

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_SafMgrGetInjectRes
 * Description   : service for getting the inject test result of the
 *                 EccTst module for SafMgr.
 *
 *END**************************************************************************/
SafMgr_ResultType  EccTst_SafMgrGetInjectRes(void)
{
    /* Local variable to hold the return value of the function */
    SafMgr_ResultType ReturnValue = SAFMGR_RESULT_NOT_TESTED;
    EccTst_ResultStatusType Temp = ECCTST_NOT_TESTED;

    Temp = EccTst_GetTestResult();
    if (ECCTST_NOT_TESTED == Temp)
    {
        ReturnValue = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (ECCTST_NOT_OK == Temp)
    {
        ReturnValue = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        ReturnValue = SAFMGR_RESULT_OK;
    }

    return ReturnValue;
}

#endif /* #if (ECCTST_SAFMGR_SUPPORTED==true) */

#ifdef __cplusplus
}
#endif

/** @} */
