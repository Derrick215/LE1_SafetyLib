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
 * @file clktst.c
 */

#ifdef __cplusplus
extern "C"
{
#endif
/*==================================================================================================
                                          INCLUDE FILES
==================================================================================================*/
#include "clktst.h"
#include "clktst_config.h"
#include "scu_hw_access.h"
#include "cmu_hw_access.h"

#if (CLKTST_SAFMGR_SUPPORT == true)
#include "safmgr_types.h"
#endif

/*==================================================================================================
 *                                         GLOBAL VARIABLES
==================================================================================================*/
#if (CLKTST_SAFMGR_SUPPORT == true)
static bool ClkTst_SafMgrInit(void);
static bool ClkTst_SafMgrDeInit(void);
static bool ClkTst_SafMgrMainFunction(void);
/**
 * @brief This function serves as a bridge between ClkTst and SafMgr.
 * @details This function is used to format ClkTst_ResultType to SafMgr_ResultType.
 * @return SafMgr_ResultType
 */
static SafMgr_ResultType ClkTst_SafMgrGetResult(void);
#endif
/*==================================================================================================
 *                                      GLOBAL CONSTANTS
==================================================================================================*/
/** @brief  ClkTst driver configuration structure */
extern const ClkTst_ConfigType clktstConfig[CMU_CMP_COUNT];

#if (CLKTST_SAFMGR_SUPPORT == true)
const SafMgr_TestObjectType ClkTst_InjectTestObject =
{
    .InitFunc   = ClkTst_SafMgrInit,
    .DeInitFunc = ClkTst_SafMgrDeInit,
    .MainFunc   = ClkTst_SafMgrMainFunction,
    .GetResFunc = ClkTst_SafMgrGetResult,
    .GetErrFunc = NULL,
};
#endif

/*==================================================================================================
                                                LOCAL MACROS
==================================================================================================*/
#define CLKTST_WAIT_TIMEOUT 100000U

/*==================================================================================================
 *                                          LOCAL VARIABLES
==================================================================================================*/
/* Global variable storing the state of the ClkTst module. */
static ClkTst_StateType gClktstState;

/* Global variable storing the test result of the ClkTst module. */
static ClkTst_DetailResultType gClktstResult;

/* Global pointer pointing to the ClkTst configuration. */
static const ClkTst_ConfigType *gClkTstConfigPtr;

/* Global variable storing the test results for each item in the ClkTst module. */
static ClkTst_ItemResultType gClktstChannelResult[CMU_CMP_COUNT];

static uint32_t ClkTst_CmuCtrlRegisterVal;


/** Global array indicating whether the relative clock is enabled by ClkTst. When the ClkTst module
  * finishes testing, the clocks enabled by ClkTst will be disabled. */
static bool ClkTst_SetupList[CMU_CMP_COUNT];

/*==================================================================================================
 *                                          LOCAL FUNCTIONS
==================================================================================================*/
/**
 * @brief Wait for the FXOSC clock to be valid.
 * @details This function is used to wait for the FXOSC clock to become valid. If the FXOSC does not
 *          become valid in time, it returns false; otherwise, it returns true.
 * @return true: The FXOSC becomes valid within the specified time.
 * @return false: Timeout waiting for the FXOSC to become valid.
 */
static bool ClkTst_WaitFXOSCValid(void)
{
    uint32_t timeoutLoopCnt;
    for(timeoutLoopCnt = 0; timeoutLoopCnt < CLKTST_WAIT_TIMEOUT; timeoutLoopCnt++){
        if (SCU_GetFXOSCValid(SCU))
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief Wait for the FIRC clock to be valid.
 * @details This function is used to wait for the FIRC clock to become valid. If the FIRC does not
 *          become valid in time, it returns false; otherwise, it returns true.
 * @return true: The FIRC becomes valid within the specified time.
 * @return false: Timeout waiting for the FIRC to become valid.
 */
static bool ClkTst_WaitFIRCValid(void)
{
    uint32_t timeoutLoopCnt;
    for(timeoutLoopCnt = 0; timeoutLoopCnt < CLKTST_WAIT_TIMEOUT; timeoutLoopCnt++){
        if (SCU_GetFIRCValid(SCU))
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief Initialize the result for each channel.
 * @details This function is used to initialize the test result for each channel in the clktst module.
 */
static void ClkTst_InitChannelResult(void)
{
    gClktstResult.result = CLKTST_RESULT_NOT_TESTED;
    gClktstResult.channelResult = &gClktstChannelResult[0];

    for (uint8_t idx = 0; idx < CMU_CMP_COUNT; idx++) {
        gClktstResult.channelResult[idx] = CLKTST_ITEM_NOT_TESTED;
        ClkTst_SetupList[idx] = false;
    }
}

/**
 * @brief Set up relative clock for ClkTst.
 * 
 * @details ClkTst checks whether the CMU can detect clock faults. To accomplish this, we need to
 *          enable the relative clock for CMU to check.
 * @param clockId Indicates which clock needs to be enabled.
 * @return true if enabling the clock is successful.
 * @return false if enabling the clock encounters an error.
 */
static bool ClkTst_SetupClock(ClkTst_ClockID clockId)
{
    bool res = true;
    switch (clockId)
    {
        case CLKTST_CLK_ID_FIRC:
        {
            /* Enable the disabled clock, and record. */
            if (false == SCU_GetFIRCValid(SCU))
            {
                ClkTst_SetupList[CLKTST_CLK_ID_FIRC] = true;
                SCU_EnableFirc(SCU, true);
                res = ClkTst_WaitFIRCValid();
            }
            break;
        }
        case CLKTST_CLK_ID_FXOSC:
        {
            /* Enable the disabled clock, and record. */
            if (false == SCU_GetFXOSCValid(SCU))
            {
                ClkTst_SetupList[CLKTST_CLK_ID_FXOSC] = true;
                SCU_EnableFxosc(SCU, true);
                SCU_SetFxoscBypassMode(SCU, false);
                res = ClkTst_WaitFXOSCValid();
            }
            break;
        }
        default:
            break;
    }
    return res;
}

/**
 * @brief Configures clock settings with ClkTst configuration.
 * 
 * @details This function checks the ClkTst configuration to determine which clocks need to be 
 *          ensured enabled. If a clock is not enabled, it enables it.
 * @return true if successful.
 * @return false if an error occurs.
 */
static bool ClkTst_SetupAllChannel(void)
{
    bool res = true;
    /* all channel */
    for (uint8_t channel = 0; channel < CMU_CMP_COUNT; channel++)
    {
        /* if the cmu channel is used for test */
        if (true == gClkTstConfigPtr[channel])
        {
            res = ClkTst_SetupClock((ClkTst_ClockID)channel);
        }
    }

    /* Store the Cmu Ctrl register value */
    ClkTst_CmuCtrlRegisterVal = CMU0->CTRL;

    /* reset the cmu ctrl value to default */
    CMU0->CTRL = 0;
    return res;
}

/**
 * @brief Teardown the clock settings set up by the function `ClkTst_SetupAllChannel()`.
 * 
 * @details The function `ClkTst_SetupAllChannel()` sets up relative clocks for ClkTst. This function
 *          is intended to tear down those setups.
 */
static void ClkTst_TeardownAllChannel(void)
{
    /* all channel */
    for (uint8_t channel = 0; channel < CMU_CMP_COUNT; channel++)
    {
        /* if the cmu channel is enabled by clktst */
        if (true == ClkTst_SetupList[channel])
        {
            /* switch the clock to call different function */
            switch ((ClkTst_ClockID)channel)
            {
                case CLKTST_CLK_ID_FIRC:
                {
                    ClkTst_SetupList[CLKTST_CLK_ID_FIRC] = false;
                    SCU_EnableFirc(SCU, false);
                    break;
                }
                default:
                {
                    ClkTst_SetupList[CLKTST_CLK_ID_FXOSC] = false;
                    SCU_EnableFxosc(SCU, false);
                    
                    break;
                }
            }
        }
    }
    CMU0->CTRL = ClkTst_CmuCtrlRegisterVal;
}

/**
 * @brief Enable or disable the CMU channels configured in the ClkTst configuration.
 * 
 * @details This function needs to be called after the function `ClkTst_SetInject()`.
 * @param enable enable or disable the CMU channel.
 */
static void CLkTst_SetCmuChsEnable(bool enable)
{
    /* all channel */
    for (uint8_t channel = 0; channel < CMU_CMP_COUNT; channel++)
    {
        /* if the cmu channel is used for test */
        if (true == gClkTstConfigPtr[channel])
        {
            CMU_SetChEnable(CMU0, channel, enable);
        }
    }
}

/**
 * @brief Set ClkTst result after test
 * 
 * @details This function need to be called after ClkTst finished.
 */
static void ClkTst_SetResult(void)
{
    /* Get the CMU_STS register value */
    const uint32_t regVal = CMU0->STS;
    /* Set value */
    gClktstResult.result = CLKTST_RESULT_OK;
    for (uint8_t idx = 0; idx < CMU_CMP_COUNT; ++idx)
    {
        /* OUTRNG */
        const uint32_t preValue = gClkTstConfigPtr[idx]?1U:0U;

        /** 
         * The test should check the status of all channels. A tested channel is predicted to have the 
         * flag 1, while an untested channel is predicted to have the flag 0. 
         */
        if (((regVal >> idx) & 1U) == preValue)
        {
            gClktstResult.channelResult[idx] = CLKTST_ITEM_PASS;
        }
        else
        {
            gClktstResult.channelResult[idx] = CLKTST_ITEM_FAILED;
            gClktstResult.result = CLKTST_RESULT_NOT_OK;
        }
    
    }
    /* Clear CMU flag */
    CMU0->STS = 0xFFFFFFFF;
}
/*==================================================================================================
 *                                         GLOBAL FUNCTIONS
==================================================================================================*/
void ClkTst_Init(const ClkTst_ConfigType *ConfigPtr)
{
    if (CLKTST_UNINIT == gClktstState) 
    {
        gClktstState = CLKTST_INITED;
        ClkTst_InitChannelResult();
        gClkTstConfigPtr = &clktstConfig[0];
        CMU0->STS = 0xFFFFFFFF;
    }
}

void ClkTst_DeInit(void)
{
    if (CLKTST_INITED == gClktstState)
    {
        gClktstState = CLKTST_UNINIT;
        gClkTstConfigPtr = NULL;
        for (uint8_t idx = 0; idx < CMU_CMP_COUNT; idx++)
        {
            ClkTst_SetupList[idx] = false;
        }
        gClktstResult.channelResult = NULL;
    }
}

void ClkTst_StartTest(void)
{
    if (gClktstState == CLKTST_INITED)
    {
        bool res = false;
        /* set up */
        res = ClkTst_SetupAllChannel();
        /* if setup clock with error, jump the test function */
        if (true == res)
        {
            ClkTst_SetInject();
            CLkTst_SetCmuChsEnable(true);
            
            /**
             * When the Core clock frequency is 48MHz, it requires approximately 3500 NOPs' time to wait
             * for the cmu to generate a flag.
             */
            for (uint16_t cnt = 0; cnt < 1000; cnt++)
            {
                /* Use the `__NOP()` to wait for CMU work done */
                __NOP();
                __NOP();
                __NOP();
                __NOP();
            }

            /* teardown */
            CLkTst_SetCmuChsEnable(false);
            ClkTst_ClearInject();
            ClkTst_TeardownAllChannel();
        }

        /* update result */
        ClkTst_SetResult();
    }
    else
    {
        /** ClkTst is not initialized, pass */
    }
}

void ClkTst_SetInject(void)
{
    for (uint8_t channel = 0; channel < CMU_CMP_COUNT; channel++)
    {
        if (true == gClkTstConfigPtr[channel])
        {
            CMU_SetChCmpHigh(CMU0, channel, 0x0000U);
            CMU_SetChCmpLow(CMU0, channel, 0xFFFFU);
        }
    }
}

void ClkTst_ClearInject(void)
{
    for (uint8_t channel = 0; channel < CMU_CMP_COUNT; channel++)
    {
        /* The CMU CMP default value is 0xFFFF and 0x0000 */
        CMU_SetChCmpHigh(CMU0, channel, 0xFFFFU);
        CMU_SetChCmpLow(CMU0, channel, 0x0000U);
    }
}

ClkTst_ResultType ClkTst_GetResult(void)
{
    return gClktstResult.result;
}

#if (CLKTST_SAFMGR_SUPPORT == true)
static bool ClkTst_SafMgrInit(void)
{
    bool Res = true;
    if (CLKTST_UNINIT == gClktstState)
    {
        ClkTst_Init(NULL);
    }
    else
    {
        Res = false;
    }
    return Res;
}

static bool ClkTst_SafMgrDeInit(void)
{
    bool Res = true;
    if (CLKTST_INITED == gClktstState)
    {
        ClkTst_DeInit();
    }
    else
    {
        Res = false;
    }
    return Res;
}

static bool ClkTst_SafMgrMainFunction(void)
{
    bool Res = true;
    if (CLKTST_INITED == gClktstState)
    {
        ClkTst_StartTest();
    }
    else
    {
        Res = false;
    }
    return Res;
}

static SafMgr_ResultType ClkTst_SafMgrGetResult(void)
{
    SafMgr_ResultType Res = SAFMGR_RESULT_NOT_TESTED;
    switch (gClktstResult.result)
    {
    case CLKTST_RESULT_OK:
        Res = SAFMGR_RESULT_OK;
        break;
    case CLKTST_RESULT_NOT_OK:
        Res = SAFMGR_RESULT_NOT_OK;
        break;
    default:
        Res = SAFMGR_RESULT_NOT_TESTED;
        break;
    }
    return Res;
}

#endif

#ifdef __cplusplus
}
#endif

/* End of file ClkTst.c */
