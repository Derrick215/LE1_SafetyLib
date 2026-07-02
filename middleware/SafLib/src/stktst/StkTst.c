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
 * @file stktst.c
 */

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "stktst.h"
#include "stktst_types.h"
#if STKTST_SAFMGR_SUPPORT
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#if STKTST_SAFMGR_SUPPORT
static bool StkTst_SafMgrInit(void);
static bool StkTst_SafMgrDeInit(void);
static bool StkTst_SafMgrInjectMain(void);
static bool StkTst_SafMgrMain(void);
static SafMgr_ResultType StkTst_SafMgrGetRes(void);
#endif

/*==================================================================================================
 *                                      GLOBAL CONSTANTS
==================================================================================================*/

/** @brief  StkTst driver configuration structure */
extern const StkTst_ConfigType StkTst_Config;

#if STKTST_SAFMGR_SUPPORT
/** @brief   StkTst driver fault injection test object structure */
const SafMgr_TestObjectType StkTst_InjectTestObject =
{
    .InitFunc   = StkTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = StkTst_SafMgrInjectMain,
    .GetResFunc = StkTst_SafMgrGetRes,
    .GetErrFunc = NULL
};

/** @brief   StkTst driver startup test object structure */
const SafMgr_TestObjectType StkTst_StartupTestObject =
{
    .InitFunc   = StkTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = StkTst_SafMgrMain,
    .GetResFunc = StkTst_SafMgrGetRes,
    .GetErrFunc = NULL
};

/** @brief   StkTst driver runtime test object structure */
const SafMgr_TestObjectType StkTst_RuntimeTestObject =
{
    .InitFunc   = StkTst_SafMgrInit,
    .DeInitFunc = StkTst_SafMgrDeInit,
    .MainFunc   = StkTst_SafMgrMain,
    .GetResFunc = StkTst_SafMgrGetRes,
    .GetErrFunc = NULL
};
#endif

/*==================================================================================================
 *                                       GLOBAL VARIABLES
==================================================================================================*/

/**
 * @brief   StkTst driver state structure
 */
static StkTst_DriverStateType StkTst_DriverState =
{
    .InjEn = false,
    .State = STKTST_UNINIT,
    .Result = STKTST_RESULT_NOT_TESTED,
    .Config = NULL
};

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/
#if STKTST_SAFMGR_SUPPORT
/**
 * @brief       Service for initialization of the StkTst driver for SafMgr.
 * @return      bool
 * @retval      true Initialized successfully
 * @retval      false Initialized failed
 */
static bool StkTst_SafMgrInit(void)
{
    bool ReturnStatus = false;

    if (STKTST_INIT != StkTst_DriverState.State)
    {
        StkTst_Init(NULL);
    }
    if (STKTST_INIT == StkTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for de-initialization of the StkTst driver for SafMgr.
 * @return      bool
 * @retval      true De-initialized successfully
 * @retval      false De-initialized failed
 */
static bool StkTst_SafMgrDeInit(void)
{
    bool ReturnStatus = false;

    if (STKTST_UNINIT != StkTst_DriverState.State)
    {
        StkTst_DeInit();
    }
    if (STKTST_UNINIT == StkTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for fault injection test main function of the StkTst driver for SafMgr.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
static bool StkTst_SafMgrInjectMain(void)
{
    bool ReturnStatus = true;

    ReturnStatus = StkTst_InjectFault();
    if (true == ReturnStatus)
    {
        StkTst_MainFunction();
    }

    return ReturnStatus;
}

/**
 * @brief       Service for non-injection test main function of the StkTst driver for SafMgr.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
static bool StkTst_SafMgrMain(void)
{
    bool ReturnStatus = false;

    StkTst_MainFunction();
    if (STKTST_INIT == StkTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for getting test result of the StkTst driver for SafMgr.
 * @param[out]  Result Pointer to the result
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType StkTst_SafMgrGetRes(void)
{
    SafMgr_ResultType ReturnResult = SAFMGR_RESULT_NOT_TESTED;

    if (STKTST_RESULT_NOT_TESTED == StkTst_DriverState.Result)
    {
        ReturnResult = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (STKTST_RESULT_OK == StkTst_DriverState.Result)
    {
        ReturnResult = SAFMGR_RESULT_OK;
    }
    else
    {
        ReturnResult = SAFMGR_RESULT_NOT_OK;
    }

    return ReturnResult;
}
#endif  /* STKTST_SAFMGR_SUPPORT == STD_ON */

/**
 * @brief       Validate the call of a function impacting the configuration of the entire driver.
 * @details     Before executing, a function which changes the configuration of the entire driver
 *              shall check if:
 *              1. It is not preempting itself
 *              2. It is not preempting another function that changes the configuration of the
 *                 entire driver
 *              3. It is not preempting a function that changes the configuration of one of the
 *                 driver's channels
 *              In any of the above cases, the function will report an error to Det,
 *              depending on the environment the driver is run in.
 * @param[in]   Sid Id of the service calling this function
 * @return      bool
 * @retval      true Caller of the function can continue its execution
 * @retval      false Caller of the function should drop execution
 */
static bool StkTst_ValidateGlobalConfigCall(uint8_t Sid)
{
    bool Ret = true;

    if (STKTST_INIT == StkTst_DriverState.State)
    {
        if (STKTST_SID_INIT == Sid)
        {
            Ret = false;
        }
    }
    else
    {
        if (STKTST_SID_INIT != Sid)
        {
            Ret = false;
        }
    }

    return Ret;
}

/**
 * @brief       Completes the execution of a function impacting the configuration of the entire
 *              driver.
 * @details     Performs actions in order to ensure that after it's caller has completed the
 *              execution the driver will remain in a state allowing execution of other functions
 *              updating the configuration of the entire driver.
 * @param[in]   ValidCall The function call was previously validated
 * @param[in]   Sid The service id of the caller function
 * @return      void
 */
static void StkTst_EndValidateGlobalConfigCall(bool ValidCall, uint8_t Sid)
{
    /* Change the state of the driver only if the previous call to
    StkTst_ValidateGlobalConfigCall() stated that the API call is valid */
    if (true == ValidCall)
    {
        if (STKTST_SID_DEINIT == Sid)
        {
            StkTst_DriverState.State = STKTST_UNINIT;
        }
        else
        {
            StkTst_DriverState.State = STKTST_INIT;
        }
    }
}

/**
 * @brief       Validate the configuration parameter of the StkTst_Init API. In case an
 *              error is detected, the function will report an error to Det,
 *              depending on the environment the driver is run in.
 * @param[in]   ConfigPtr Pointer to the configuration of StkTst driver
 * @return      bool
 * @retval      true Pointer is valid
 * @retval      false Pointer is invalid
 */
static bool StkTst_ValidateParamPtrInit(const StkTst_ConfigType *ConfigPtr)
{
    bool Ret = true;

    /* For pre-compile, check DET error if the received config pointer is not NULL */
    if (NULL != ConfigPtr)
    {
        Ret = false;
    }

    return Ret;
}

/**
 * @brief       Service for StkTst Pad Stack.
 * @param[in]   PadValue Pad Value
 * @return      void
 */
 static void StkTst_PadStack(StkTst_PadType PadValue)
{
    volatile StkTst_AddrType *Addr = (volatile StkTst_AddrType *)StkTst_DriverState.Config->BotAddr;

    for (StkTst_SizeType Index = 0; Index < StkTst_DriverState.Config->DetSize; Index += sizeof(StkTst_AddrType))
    {
        --Addr;
        *Addr = PadValue;
    }
}

/**
 * @brief       Service for StkTst get signature.
 * @return      StkTst_SignType Signature
 */
static StkTst_SignType StkTst_GetSign(void)
{
    StkTst_SignType RetSign = 0U;
    volatile const StkTst_AddrType *Addr = (volatile const StkTst_AddrType *)StkTst_DriverState.Config->BotAddr;

    for (StkTst_SizeType Index = 0; Index < StkTst_DriverState.Config->DetSize; Index += sizeof(StkTst_AddrType))
    {
        --Addr;
        RetSign += *Addr;
    }
    if (true == StkTst_DriverState.InjEn)
    {
        StkTst_DriverState.InjEn = (bool)false;
        RetSign += StkTst_DriverState.Config->InjValue;
    }

    return RetSign;
}

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief       Service for StkTst initialization.
 * @param[in]   ConfigPtr Pointer to configuration set
 * @return      void
 */
void StkTst_Init(const StkTst_ConfigType *ConfigPtr)
{
    bool CallIsValid;

    CallIsValid = StkTst_ValidateGlobalConfigCall(STKTST_SID_INIT);
    if (true == CallIsValid)
    {
        CallIsValid = StkTst_ValidateParamPtrInit(ConfigPtr);
        if (true == CallIsValid)
        {
            /* Save configuration pointer in global variable */
            StkTst_DriverState.Config = &StkTst_Config;
            (void)ConfigPtr;
            StkTst_DriverState.InjEn = (bool)false;
            StkTst_DriverState.Result = STKTST_RESULT_NOT_TESTED;
            /* Pad the detection region with fixed value. */
            StkTst_PadStack(StkTst_DriverState.Config->PadValue);
        }
    }
    StkTst_EndValidateGlobalConfigCall(CallIsValid, STKTST_SID_INIT);
}


/**
 * @brief       Service for StkTst De-Initialization.
 * @return      void
 */
void StkTst_DeInit(void)
{
    bool CallIsValid;

    CallIsValid = StkTst_ValidateGlobalConfigCall(STKTST_SID_DEINIT);
    if (true == CallIsValid)
    {
        /* Pad the detection region with zero. */
        StkTst_PadStack(0U);
        /* Set global configuration pointer back to NULL */
        StkTst_DriverState.Config = NULL;
        StkTst_DriverState.InjEn = (bool)false;
        StkTst_DriverState.Result = STKTST_RESULT_NOT_TESTED;
    }
    StkTst_EndValidateGlobalConfigCall(CallIsValid, STKTST_SID_DEINIT);
}

/**
 * @brief       Service for StkTst fault injection.
 * @return      bool
 * @retval      true Fault injected successfully
 * @retval      false Fault not injected
 */
bool StkTst_InjectFault(void)
{
    bool ReturnStatus;

    ReturnStatus = StkTst_ValidateGlobalConfigCall(STKTST_SID_INJECT_FAULT);
    if (true == ReturnStatus)
    {
        StkTst_DriverState.InjEn = (bool)true;
    }

    return ReturnStatus;
}

/**
 * @brief       Cyclically called by scheduler to perform processing of Stack Test.
 * @return      void
 */
void StkTst_MainFunction(void)
{
    StkTst_SignType Sign;
    bool CallIsValid;

    CallIsValid = StkTst_ValidateGlobalConfigCall(STKTST_SID_MAIN_FUNCTION);
    if (true == CallIsValid)
    {
        Sign = StkTst_GetSign();
        if ((StkTst_DriverState.Config->OrgSign == Sign) ||
                (StkTst_DriverState.Config->InjSign == Sign))
        {
            StkTst_DriverState.Result = STKTST_RESULT_OK;
        }
        else
        {
            StkTst_DriverState.Result = STKTST_RESULT_NOT_OK;
        if (StkTst_DriverState.Config->OvfCbk != NULL)
            {

                StkTst_DriverState.Config->OvfCbk();
            }
        }
    }
}

/**
 * @brief       Service to get result of the last executed Stack Test.
 * @return      StkTst_ResultType
 * @retval      STKTST_RESULT_NOT_TESTED Test not executed
 * @retval      STKTST_RESULT_OK Test passed
 * @retval      STKTST_RESULT_NOT_OK Test failed
 */
StkTst_ResultType StkTst_GetResult(void)
{
    StkTst_ResultType RetResult = STKTST_RESULT_NOT_TESTED;
    bool CallIsValid;

    CallIsValid = StkTst_ValidateGlobalConfigCall(STKTST_SID_GET_RESULT);
    if (true == CallIsValid)
    {
        RetResult = StkTst_DriverState.Result;
    }

    return RetResult;
}


#ifdef __cplusplus
}
#endif

/** @} */
