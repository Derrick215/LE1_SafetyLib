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
 * @file wdgtst.c
 */

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "wdgtst.h"
#include "wdg_hw_access.h"
#if WDGTST_SAFMGR_SUPPORTED
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                    LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
#if WDGTST_SAFMGR_SUPPORTED
static bool WdgTst_SafMgrInjectInit(void);
static bool WdgTst_SafMgrInjectMain(void);
static SafMgr_ResultType WdgTst_SafMgrGetInjectRes(void);
#endif

/*==================================================================================================
 *                                         LOCAL CONSTANTS
==================================================================================================*/
/** @brief Table of base addresses for WDG instances. */
static WDG_Type *const Wdg_Base[WDG_INSTANCE_COUNT] = WDG_BASE_PTRS;

/*==================================================================================================
 *                                       LOCAL VARIABLES
==================================================================================================*/
/** @brief Table to save WDG callback pointers. */
static Wdg_CallbackType Wdg_Callback[WDG_INSTANCE_COUNT];

/*==================================================================================================
 *                                       GLOBAL CONSTANTS
==================================================================================================*/
/** @brief  WdgTst driver configuration structure */
extern const WdgTst_ConfigType WdgTst_Config;

#if WDGTST_SAFMGR_SUPPORTED
/** @brief   WdgTst driver fault injection test object structure */
const SafMgr_TestObjectType WdgTst_InjectTestObject =
{
    .InitFunc   = WdgTst_SafMgrInjectInit,
    .DeInitFunc = NULL,
    .MainFunc   = WdgTst_SafMgrInjectMain,
    .GetResFunc = WdgTst_SafMgrGetInjectRes,
    .GetErrFunc = NULL
};
#endif

/*==================================================================================================
 *                                       GLOBAL VARIABLES
==================================================================================================*/
/**
 * @brief   WdgTst driver state structure
 */
__attribute__((section(".bss.wdgtst"))) volatile static WdgTst_DriverStateType WdgTst_DriverState;

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/
#if WDGTST_SAFMGR_SUPPORTED
/**
 * @brief       Service for fault injection initialization of the WdgTst driver for SafMgr.
 * @return      bool
 * @retval      true Initialized successfully
 * @retval      false Initialized failed
 */
static bool WdgTst_SafMgrInjectInit(void)
{
    bool ReturnStatus = false;

    if (WDGTST_RESULT_OK != WdgTst_GetResult())
    {
        /* Clear POR reset flag. */
        RCU->RSSR = 0x1;
        WdgTst_Init(NULL);
        /* Install the WdgTst interrupt handler */
        INT_SYS_InstallHandler(WDG_IRQn, WdgTst_Isr, NULL);
    }
    if (WDGTST_INIT == WdgTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for fault injection test main function of the WdgTst driver for SafMgr.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
static bool WdgTst_SafMgrInjectMain(void)
{
    bool ReturnStatus = true;

    if (WDGTST_RESULT_OK != WdgTst_GetResult())
    {
        ReturnStatus = WdgTst_Start();
    }

    return ReturnStatus;
}

/**
 * @brief       Service for getting fault injection test result of the WdgTst driver for SafMgr.
 * @param[out]  Result Pointer to the result
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType WdgTst_SafMgrGetInjectRes(void)
{
    SafMgr_ResultType ReturnResult;

    if (WDGTST_RESULT_NOT_TESTED == WdgTst_GetResult())
    {
        ReturnResult = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (WDGTST_RESULT_OK == WdgTst_GetResult())
    {
        ReturnResult = SAFMGR_RESULT_OK;
    }
    else
    {
        ReturnResult = SAFMGR_RESULT_NOT_OK;
    }

    return ReturnResult;
}
#endif  /* WDGTST_SAFMGR_SUPPORTED */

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
static bool WdgTst_ValidateGlobalConfigCall(uint8_t Sid)
{
    bool Ret = true;

    if (WDGTST_INIT == WdgTst_DriverState.State)
    {
        if (WDGTST_SID_INIT == Sid)
        {
            Ret = false;
        }
    }
    else
    {
        if (WDGTST_SID_INIT != Sid)
        {
            Ret = false;
        }
    }

    return Ret;
}

/**
 * @brief       Complete the execution of a function impacting the configuration of the entire
 *              driver.
 * @details     Performs actions in order to ensure that after it's caller has completed the
 *              execution the driver will remain in a state allowing execution of other functions
 *              updating the configuration of the entire driver.
 * @param[in]   ValidCall The function call was previously validated
 * @param[in]   Sid The service id of the caller function
 * @return      void
 */
static void WdgTst_EndValidateGlobalConfigCall(bool ValidCall, uint8_t Sid)
{
    /* Change the state of the driver only if the previous call to
    WdgTst_ValidateGlobalConfigCall() stated that the API call is valid */
    if (true == ValidCall)
    {
        if (WDGTST_SID_DEINIT == Sid)
        {
            WdgTst_DriverState.State = WDGTST_UNINIT;
        }
        else
        {
            WdgTst_DriverState.State = WDGTST_INIT;
        }
    }
}

/**
 * @brief       Validate the configuration parameter of the WdgTst_Init API. In case an
 *              error is detected, the function will report an error to Det,
 *              depending on the environment the driver is run in.
 * @param[in]   ConfigPtr Pointer to the configuration of WdgTst driver
 * @return      bool
 * @retval      true Pointer is valid
 * @retval      false Pointer is invalid
 */
static bool WdgTst_ValidateParamPtrInit(const WdgTst_ConfigType *ConfigPtr)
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
 * @brief       Gets the Interrupt Flag.
 * @details     This function gets the Interrupt Flag (IF).
 * @param[in]   Base WDG Base pointer.
 * @return      bool
 * @retval      true if the interrupt flag is set
 * @retval      FALSE if the interrupt flag is not set
 */
static bool WDG_GetIntFlag(WDG_Type const volatile *Base)
{
    return (bool)(WDG_INTF_IF_MASK == (Base->INTF & WDG_INTF_IF_MASK));
}

/**
 * @brief       Verifies if the WDG interrupt is enabled.
 * @details     This function verifies if the WDG interrupt is enabled.
 * @param[in]   Base WDG base pointer
 * @return      bool
 * @retval      true if the interrupt is enabled
 * @retval      FALSE if the interrupt is disabled
 */
static bool WDG_IsIntEnabled(WDG_Type const volatile *Base)
{
    return (bool)(WDG_CR_IBR_MASK == (Base->CR & WDG_CR_IBR_MASK));
}

/*==================================================================================================
 *                                          ISR FUNCTIONS
==================================================================================================*/
/**
 * @brief       WDG instance interrupt handler.
 * @details     This function handles the different WDG instances interrupt.
 * @param[in]   Instance WDG hardware instance
 * @return      void
 */
static void WDG_IrqHandler(uint8_t Instance)
{
    WDG_Type *const Base = Wdg_Base[Instance];

    if (true == WDG_GetIntFlag(Base))
    {
        /* Clear interrupt flag */
        WDG_ClearIntFlag(Base);
        if ((true == WDG_IsIntEnabled(Base)) && (Wdg_Callback[Instance] != NULL))
        {
            Wdg_Callback[Instance]();
        }
    }
}

/**
 * @brief       WdgTst interrupt handler.
 * @return      void
 */
void WdgTst_Isr(void)
{
    WDG_IrqHandler(0U);
}

/**
 * @brief       WdgTst WDG interrupt callback.
 * @return      void
 */
void WdgTst_WdgCallback(void)
{
    WdgTst_DriverState.TrgMask |= (WdgTst_IntMaskType)WDGTST_INT_MASK_WDG;
}

/*==================================================================================================
 *                                        GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief       Service for WdgTst initialization.
 * @param[in]   ConfigPtr Pointer to configuration set
 * @return      void
 */
void WdgTst_Init(const WdgTst_ConfigType *ConfigPtr)
{
    bool CallIsValid;

    CallIsValid = WdgTst_ValidateGlobalConfigCall(WDGTST_SID_INIT);
    if (true == CallIsValid)
    {
        CallIsValid = WdgTst_ValidateParamPtrInit(ConfigPtr);
        if (true == CallIsValid)
        {
            /* Save configuration pointer in global variable */
            WdgTst_DriverState.Config = &WdgTst_Config;
            (void)ConfigPtr;
            WdgTst_DriverState.TrgMask = WDGTST_INT_MASK_NONE;
            WdgTst_DriverState.Result = WDGTST_RESULT_NOT_TESTED;
            Wdg_Callback[0U] = WdgTst_DriverState.Config->WdgConfig->Callback;
        }
    }
    WdgTst_EndValidateGlobalConfigCall(CallIsValid, WDGTST_SID_INIT);
}

/**
 * @brief       Service for WdgTst De-Initialization.
 * @return      void
 */
void WdgTst_DeInit(void)
{
    bool CallIsValid;

    CallIsValid = WdgTst_ValidateGlobalConfigCall(WDGTST_SID_DEINIT);
    if (true == CallIsValid)
    {
        /* Set global configuration pointer back to NULL */
        WdgTst_DriverState.Config = NULL;
        WdgTst_DriverState.TrgMask = WDGTST_INT_MASK_NONE;
        WdgTst_DriverState.Result = WDGTST_RESULT_NOT_TESTED;
        Wdg_Callback[0U] = NULL;
    }
    WdgTst_EndValidateGlobalConfigCall(CallIsValid, WDGTST_SID_DEINIT);
}

/**
 * @brief       Service for executing Watchdog Test.
 * @return      bool
 * @retval      true Executed successfully
 * @retval      false Executed failed
 */
bool WdgTst_Start(void)
{
    bool Ret;
    uint32_t Timeout;

    Ret = WdgTst_ValidateGlobalConfigCall(WDGTST_SID_START);
    if (true == Ret)
    {
        if (STATUS_SUCCESS != WDG_DRV_Init(0U, &WdgTst_DriverState.Config->WdgConfig->Config))
        {
            Ret = false;
        }
        /* Wait until WDG interrupt is responded or timeout. */
        if (true == Ret)
        {
            Timeout = WDGTST_INTERRUPT_TIMEOUT;
            while (((WdgTst_DriverState.TrgMask & WDGTST_INT_MASK_WDG) != WDGTST_INT_MASK_WDG) &&
                    (Timeout > 0U))
            {
                --Timeout;
            }
        }
    }

    return Ret;
}

/**
 * @brief       Service returns the result of the last executed Watchdog Test.
 * @return      WdgTst_ResultType
 * @retval      WDGTST_RESULT_OK Test passed
 * @retval      WDGTST_RESULT_NOT_OK Test failed
 * @retval      WDGTST_RESULT_NOT_TESTED Test not executed
 */
WdgTst_ResultType WdgTst_GetResult(void)
{
    WdgTst_ResultType RetResult = WDGTST_RESULT_NOT_TESTED;
    bool CallIsValid;

    CallIsValid = WdgTst_ValidateGlobalConfigCall(WDGTST_SID_GET_RESULT);
    if (true == CallIsValid)
    {
        if (WDGTST_INT_MASK_WDG == WdgTst_DriverState.TrgMask)
        {
            WdgTst_DriverState.Result = WDGTST_RESULT_OK;
        }
        else
        {
            WdgTst_DriverState.Result = WDGTST_RESULT_NOT_OK;
        }
        RetResult = WdgTst_DriverState.Result;
    }

    return RetResult;
}

#ifdef __cplusplus
}
#endif
