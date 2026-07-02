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
* @file flstst.c
*/

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "flstst.h"
#include "flstst_config.h"
#include "device_registers.h"
#include "interrupt_manager.h"





/*==================================================================================================
 *                                      LOCAL MACROS
=================================================================================================*/

/*==================================================================================================
 *                                      LOCAL CONSTANTS
=================================================================================================*/
#if (FLSTST_SAFMGR_SUPPORTED == true)
/** @brief   FlsTst driver fault injection test object structure */
#if(FLSTST_INJECT_TEST_API == true)
const SafMgr_TestObjectType FlsTst_InjectTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)FlsTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = (SafMgr_MainFunctionType)FlsTst_SafMgrInjectMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)FlsTst_SafMgrGetInjectRes,
    .GetErrFunc = NULL
};
#endif
/** @brief   FlsTst driver startup test object structure */
const SafMgr_TestObjectType FlsTst_StartupTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)FlsTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = (SafMgr_MainFunctionType)FlsTst_SafMgrStartupMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)FlsTst_SafMgrGetStartupRes,
    .GetErrFunc = NULL
};

/** @brief   FlsTst driver runtime test object structure */
const SafMgr_TestObjectType FlsTst_RuntimeTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)FlsTst_SafMgrInit,
    .DeInitFunc = (SafMgr_DeInitFunctionType)FlsTst_SafMgrDeInit,
    .MainFunc   = (SafMgr_MainFunctionType)FlsTst_SafMgrRuntimeMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)FlsTst_SafMgrGetRuntimeRes,
    .GetErrFunc = NULL
};
#endif /* #if (FLSTST_SAFMGR_SUPPORTED == true) */
/*==================================================================================================
 *                                      LOCAL VARIABLES
=================================================================================================*/
/* MR12 RULE 8.4 VIOLATION: The variable will used in integration test,
* thus, couldn't adhere to M3CM Rule-8.4
*/

/* Variable to store the interval id for background test*/
uint32_t FlsTst_BgndTestIntervalId;  /*PRQA S 3408*/
#if (FLSTST_INJECT_TEST_API == true)
/* Variable to store the inject test signature address  */
static uint32_t FlsTst_InjectTestSignature;
#endif /* #if (FLSTST_INJECT_TEST_API == true) */


/* Variable FlsTst_ConfigPtr to store data of FLSTST unit */
static const FlsTst_ConfigType *FlsTst_ConfigPtr = NULL;

/* variable  to store  FlsTst execution  state  */
static volatile FlsTst_StateType FlsTst_CurrentState = FLSTST_UNINIT;
/* Variable to store the foreground test result  */
static FlsTst_TestResultFgndType FlsTst_LastFgndResult = FLSTST_NOT_TESTED;
#if (FLSTST_INJECT_TEST_API == true)
/* Variable to store the inject test result  */
static FlsTst_TestResultType FlsTst_InjectTestResult = FLSTST_RESULT_NOT_TESTED;
#endif /* #if (FLSTST_INJECT_TEST_API == true) */

/* Variable to store the test execution status*/
static uint8_t FlsTst_TestComplete;

/*  Variable to store all global variables as a structure */
FlsTst_GVarProperType FlsTst_Var; /*PRQA S 3408*/
/* Variable to store the Ecc test result  */
static FlsTst_ErrorDetailsType FlsTst_ErrDetail;
/*Variable to store the signature result for last foreground test */
FlsTst_TestSignatureFgndType FlsTst_LastFgndSignature;  /*PRQA S 3408*/
/* Variable to store all background blocks's test result for last interval */
FlsTst_BgndTestResultType FlsTst_LastBgndTestResult;  /*PRQA S 3408*/
/* Variable to store all backgournd blokcs's test result for the runnning interval*/
FlsTst_BgndTestResultType FlsTst_CurBgndTestResult; /*PRQA S 3408*/


/*==================================================================================================
 *                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
/**
 * @brief         Read Ecc err flag form EFM STS register.
 *
 * @return Boolean
 */
static inline bool FlsTst_Lld_GetEccErrFlag(void)
{
    bool TempRet = false;
    TempRet = (0U == (EFM->STS & (FLSTST_ECC_ERR_FLAGS_MASK))) ? false : true;
    return TempRet;
}

/**
 * @brief        Clear Ecc err flag in EFM STS register.
 *
 * @return void
 */
static inline void FlsTst_Lld_ClearEccErrFlag(void)
{
    EFM->STS = FLSTST_ECC_ERR_FLAGS_MASK;
}

/**
 * @brief        Read Ecc err address form EFM FADDR register.
 *
 * @return uint32_t
 */
static inline uint32_t FlsTst_Lld_GetEccErrAddress(void)
{
    return (EFM->ECCERR_ADDR);
}

/**
 * @brief          Service for reset the background test block status var.
 *
 * @return void
 */
static inline void FlsTst_ResetBgndTestVar(void)
{
    FlsTst_Var.BgndConfigIndex = FLSTST_ZERO;
    FlsTst_Var.CalculatedCrc = FLSTST_CRC32_INITIAL_VALUE;
    FlsTst_Var.ReadAddress = FlsTst_ConfigPtr->BgndBlkConfig[0].TestBlockBaseAddress;
    FlsTst_Var.BgndCheckState = FLSTST_BGND_CHECK_INIT;
    FlsTst_CurBgndTestResult.SumResultFlag = FLSTST_RESULT_NOT_TESTED;
}
#if (FLSTST_BGND_TEST_ENABLE == true)
/**
 * @brief          Service for cache the result of last completed interval.
 *
 * @return void
 */
static void FlsTst_CacheBgndTestResult(void)
{
    uint32_t LoopCnt = 0;

    if (FlsTst_CurBgndTestResult.SumResultFlag == FLSTST_RESULT_NOT_OK)
    {
        FlsTst_ErrDetail.BgndErrDetail.BgndErrIntervalId = FlsTst_CurBgndTestResult.TestIntervalId;
        FlsTst_ErrDetail.BgndErrDetail.BgndErrBlockCount = 0U;
    }

    while (LoopCnt < FlsTst_ConfigPtr->MaxBgndBlkNo)
    {
        FlsTst_LastBgndTestResult.TestResultFlag[LoopCnt] = FlsTst_CurBgndTestResult.TestResultFlag[LoopCnt];
        FlsTst_LastBgndTestResult.TestSignature[LoopCnt].Crc32Data = FlsTst_CurBgndTestResult.TestSignature[LoopCnt].Crc32Data;

        if (FLSTST_RESULT_NOT_OK == FlsTst_CurBgndTestResult.TestResultFlag[LoopCnt])
        {
            FlsTst_ErrDetail.BgndErrDetail.BgndErrBlock[FlsTst_ErrDetail.BgndErrDetail.BgndErrBlockCount].Index = LoopCnt;
            FlsTst_ErrDetail.BgndErrDetail.BgndErrBlock[FlsTst_ErrDetail.BgndErrDetail.BgndErrBlockCount].ErrSignature = \
                                                                    FlsTst_CurBgndTestResult.TestSignature[LoopCnt].Crc32Data;
            ++FlsTst_ErrDetail.BgndErrDetail.BgndErrBlockCount;
        }
        ++LoopCnt;
    }
    FlsTst_LastBgndTestResult.SumResultFlag = FlsTst_CurBgndTestResult.SumResultFlag;
    FlsTst_LastBgndTestResult.SumSignature = FlsTst_CurBgndTestResult.SumSignature;
    FlsTst_LastBgndTestResult.TestIntervalId = FlsTst_CurBgndTestResult.TestIntervalId;
}
#endif /* #if (FLSTST_BGND_TEST_ENABLE == true) */

/**
 * @brief Calculate the crc16 value.
 * 
 * @param DataPtr   Pointer to the data
 * @param Length    Length of the data
 * @param CrcRstStore   Initial crc value
 * @param FirstTimeFlag     First time to calculate crc or not
 * @return uint16_t     The result of crc16
 */
static uint16_t Crc_CalculateCRC16(const uint16_t * DataPtr, uint32_t Length, uint16_t CrcRstStore, bool FirstTimeFlag)
{
    uint16_t Ret = 0;
    uint32_t LoopCnt = 0;
    const uint16_t * TempDataPtr = DataPtr;

    if(FirstTimeFlag == true)
    {
        CRC_DRV_Configure(0,&crc16_config);
        LoopCnt = Length/2;
    }
    else
    {
        CRC_DRV_GetCrc16(0, TempDataPtr[0], true, CrcRstStore);
        TempDataPtr++;
        LoopCnt = (Length - 2)/2;
    }
    
    if(LoopCnt > 0)
    {
        CRC_DRV_WriteData16(0, TempDataPtr, LoopCnt);
    }

    Ret = CRC_DRV_GetCrcResult(0);

    return Ret;
}

/**
 * @brief        Service for calculate the crc.
 * 
 * @param DataPtr   Pointer to the data
 * @param Length    Length of the data
 * @param CrcRstStore   Initial crc value
 * @param FirstTimeFlag     First time to calculate crc or not
 * @return uint32_t     The result of crc32
 */
static uint32_t Crc_CalculateCRC32(const uint32_t * DataPtr, uint32_t Length, uint32_t CrcRstStore, bool FirstTimeFlag)
{
    uint32_t Ret = 0;
    uint32_t LoopCnt = 0;
    const uint32_t * TempDataPtr = DataPtr;

    if(FirstTimeFlag == true)
    {
        CRC_DRV_Configure(0,&crc32_config);
        LoopCnt = Length/4;
    }
    else
    {
        CRC_DRV_GetCrc32(0, TempDataPtr[0], true, CrcRstStore);
        TempDataPtr++;
        LoopCnt = (Length - 4)/4;
    }

    if(LoopCnt > 0)
    {
        CRC_DRV_WriteData32(0, TempDataPtr, LoopCnt);
    }

    Ret = CRC_DRV_GetCrcResult(0);

    return Ret;
}

/**
 * @brief           Service for calculate the crc.
 *
 * @param Algorithm      Algorithm type
 * @param StartAddress   Start address of crc calculation
 * @param Lengh          Length of crc calculation
 * @param StoredCrc      Initial crc value,if FirstTimeFlag is false,StoredCrc is the crc value of last calculation
 * @param FirstTimeFlag      true:First time to calculate crc,false:Not first time to calculate crc
 * @return uint32_t       Calculated crc value
 */
static uint32_t FlsTst_CalculateCrc(FlsTst_TestAlgorithmType Algorithm, uint32_t StartAddress, uint32_t Lengh, \
                                                uint32_t StoredCrc, bool FirstTimeFlag)
{
    /* MR12 RULE 19.2 VIOLATION: The TempCrc need to be adapted to different algorithm results,
     * thus, couldn't adhere to M3CM Rule-19.2
     */
    FlsTst_CrcConvertType TempCrc; /*PRQA S 759*/
    TempCrc.Crc32Data = FLSTST_CRC32_INITIAL_VALUE;
    /* Get the calculated CRC value from CRC unit*/
    if (FLSTST_16BIT_CRC == Algorithm)
    {
        /* MR12 RULE 11.4 VIOLATION: The parameter StartAddress is a configure and cacultle result in YTM Config tools,
         * thus, couldn't adhere to M3CM Rule-11.4
         */
        /* Select CRC16 and claculate CRC checksum*/
        TempCrc.Crc16Data = Crc_CalculateCRC16((const uint16_t *)StartAddress, Lengh, (uint16_t)StoredCrc, FirstTimeFlag);/*PRQA S 0306*/
    }
    else if (FLSTST_32BIT_CRC == Algorithm)
    {
        /* MR12 RULE 11.4 VIOLATION: The parameter StartAddress is a configure and cacultle result in YTM Config tools,
        * thus, couldn't adhere to M3CM Rule-11.4
        */
        /* Select CRC32 and claculate CRC checksum*/
        TempCrc.Crc32Data = Crc_CalculateCRC32((const uint32_t *)StartAddress, Lengh, StoredCrc, FirstTimeFlag);/*PRQA S 0306*/
    }
    else
    {
        /* No action required */
    }
    return (TempCrc.Crc32Data);
}
/**
 * @brief Get the signature from memory.
 *
 * @param SignatureAddress  Address of signature
 * @param Algorithm      Algorithm type
 * @return FlsTst_CrcConvertType  Signature value
 */

static FlsTst_CrcConvertType FlsTst_GetSignatureFromFlash(uint32_t SignatureAddress, FlsTst_TestAlgorithmType Algorithm)
{
    /* MR12 RULE 19.2 VIOLATION: The TespSignature need to be adapted to different algorithm results,
     * thus, couldn't adhere to M3CM Rule-19.2
     */
    FlsTst_CrcConvertType TespSignature;/*PRQA S 759*/
    TespSignature.Crc32Data = FLSTST_CRC32_INITIAL_VALUE;
    /* Get the signature value from the flash */
    switch (Algorithm)
    {
        /* MR12 RULE 11.4 VIOLATION: The parameter SignatureAddress is a configure and cacultle result in YTM Config tools,
            * thus, couldn't adhere to M3CM Rule- 11.4
            */
        case FLSTST_16BIT_CRC:
            TespSignature.Crc16Data = (*((FlsTst_CrcConvertType *)SignatureAddress)).Crc16Data; /*PRQA S 0306*/
            break;
        case FLSTST_32BIT_CRC:
            TespSignature.Crc32Data = (*((FlsTst_CrcConvertType *)SignatureAddress)).Crc32Data; /*PRQA S 0306*/
            break;
        default:
            /*Nothing to do*/
            break;
    }
    return TespSignature;
}

/**
 * @brief  service for reset the detail error data.
 *
 */
static void FlsTst_ResetDetailErrDta(void)
{
    FlsTst_ErrDetail.EccErrDetail.EccStatus = false;
    FlsTst_ErrDetail.EccErrDetail.EccFaultAddress = 0U;

    FlsTst_ErrDetail.BgndErrDetail.BgndErrIntervalId = 0U;
    FlsTst_ErrDetail.BgndErrDetail.BgndErrBlockCount = 0U;
    for (uint32_t LoopCnt = 0; LoopCnt < FLSTST_MAX_NUMBER_OF_BGND_BLOCKS; ++LoopCnt)
    {
        FlsTst_ErrDetail.BgndErrDetail.BgndErrBlock[LoopCnt].Index = 0U;
        FlsTst_ErrDetail.BgndErrDetail.BgndErrBlock[LoopCnt].ErrSignature = 0U;
    }
    FlsTst_ErrDetail.FgndErrDetail.FgndErrStatus = false;
    FlsTst_ErrDetail.FgndErrDetail.FgndErrBlockIndex = 0U;
    FlsTst_ErrDetail.FgndErrDetail.FgndErrSignature = 0U;
}
/**
 * @brief  Init or DeInit the test data.
 *
 */
static void FlsTst_ResetResultDta(void)
{
    /* Reset the background test variable*/
    FlsTst_BgndTestIntervalId = 0U;
    FlsTst_LastBgndTestResult.TestIntervalId = 0U;
    FlsTst_CurBgndTestResult.TestIntervalId = 0U;
    for (uint32_t LoopCnt = 0U; LoopCnt < FLSTST_MAX_NUMBER_OF_BGND_BLOCKS; ++LoopCnt)
    {
        FlsTst_LastBgndTestResult.TestResultFlag[LoopCnt] = FLSTST_RESULT_NOT_TESTED;
        FlsTst_CurBgndTestResult.TestResultFlag[LoopCnt] = FLSTST_RESULT_NOT_TESTED;

        FlsTst_LastBgndTestResult.TestSignature[LoopCnt].Crc32Data = FLSTST_CRC32_INITIAL_VALUE;
        FlsTst_CurBgndTestResult.TestSignature[LoopCnt].Crc32Data = FLSTST_CRC32_INITIAL_VALUE;
    }

    FlsTst_LastBgndTestResult.SumResultFlag = FLSTST_RESULT_NOT_TESTED;
    FlsTst_CurBgndTestResult.SumResultFlag = FLSTST_RESULT_NOT_TESTED;
    FlsTst_LastBgndTestResult.SumSignature = FLSTST_CRC32_INITIAL_VALUE;
    FlsTst_CurBgndTestResult.SumSignature = FLSTST_CRC32_INITIAL_VALUE;

    FlsTst_LastFgndSignature.FgndTestBlockId = 0U;
    FlsTst_LastFgndSignature.FgndSignatureValue = 0U;
}

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_Abort
 * Description   : Service for aborting the Flash Test.
 *
 *END**************************************************************************/
void FlsTst_Abort(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    FlsTst_CurrentState = FLSTST_ABORTED;
    
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_DeInit
 * Description   : Service for Flash Test De-Initialization.
 *
 *END**************************************************************************/
void FlsTst_DeInit(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    /* Initialize the global variable to default values */
    FlsTst_LastFgndResult = FLSTST_NOT_TESTED;
    FlsTst_Var.BgndConfigIndex = 0U;
    FlsTst_Var.CalculatedCrc = 0U;
    /* set test block start address as 0 */
    FlsTst_Var.ReadAddress = 0U;
    FlsTst_Var.BgndCheckState = FLSTST_BGND_CHECK_INIT;

    FlsTst_ResetResultDta();
    FlsTst_ResetDetailErrDta();

#if (FLSTST_INJECT_TEST_API == true)
    FlsTst_InjectTestResult = FLSTST_RESULT_NOT_TESTED;
    FlsTst_InjectTestSignature = FLSTST_CRC32_INITIAL_VALUE;
#endif

    /* Set the driver status to idle */
    FlsTst_CurrentState = FLSTST_UNINIT;
    FlsTst_TestComplete = false;
    FlsTst_ConfigPtr = NULL;
}



/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetCurrentState
 * Description   : Service returns the current Flash Test exection state.
 *
 *END**************************************************************************/
FlsTst_StateType FlsTst_GetCurrentState(void)
{
    /* Local variable to store the driver status */
    FlsTst_StateType LenStatus;

    LenStatus = FlsTst_CurrentState;

    return LenStatus;
}



/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetErrorDetails
 * Description   : Service returns error detais monitored from the Flash module.
 *
 *END**************************************************************************/
FlsTst_ErrorDetailsType FlsTst_GetErrorDetails(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    FlsTst_ErrorDetailsType LddEccTestResult ;
    uint8_t LoopCnt = 0;
    /* Initialize the return value */
    LddEccTestResult.EccErrDetail.EccStatus = false;
    LddEccTestResult.EccErrDetail.EccFaultAddress = 0x00000000U;
    LddEccTestResult.FgndErrDetail.FgndErrStatus = false;
    LddEccTestResult.FgndErrDetail.FgndErrBlockIndex = 0U;
    LddEccTestResult.FgndErrDetail.FgndErrSignature = 0U;

    LddEccTestResult.BgndErrDetail.BgndErrIntervalId = 0U;
    LddEccTestResult.BgndErrDetail.BgndErrBlockCount = 0U;
    LoopCnt = 0U;
    while (LoopCnt < FLSTST_MAX_NUMBER_OF_BGND_BLOCKS)
    {
        LddEccTestResult.BgndErrDetail.BgndErrBlock[LoopCnt].Index = 0U;
        LddEccTestResult.BgndErrDetail.BgndErrBlock[LoopCnt].ErrSignature = 0U;
        LoopCnt = LoopCnt + 1U;
    }

    /* Get the current ecc test result */
    LddEccTestResult = FlsTst_ErrDetail;
    
    return LddEccTestResult;
}
#if (FLSTST_BGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestResultBgnd
 * Description   : Service returns the Background Flash Test result.
 *
 *END**************************************************************************/
FlsTst_TestResultBgndType FlsTst_GetTestResultBgnd(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    FlsTst_TestResultBgndType LddTestResultBgnd;
    LddTestResultBgnd.BgndTestIntervalId = 0U;
    LddTestResultBgnd.BgndTestResult = FLSTST_RESULT_NOT_TESTED;
    
    /* Get the current test interval id and overall Bgnd test result  */
    LddTestResultBgnd.BgndTestIntervalId = FlsTst_LastBgndTestResult.TestIntervalId;
    LddTestResultBgnd.BgndTestResult = FlsTst_LastBgndTestResult.SumResultFlag;
    
    return LddTestResultBgnd;
}
#endif /* #if (FLSTST_BGND_TEST_ENABLE == true) */

#if (FLSTST_FGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestResultFgnd
 * Description   : Service returns the Foreground Flash Test result.
 *
 *END**************************************************************************/
FlsTst_TestResultFgndType FlsTst_GetTestResultFgnd(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    FlsTst_TestResultFgndType LddTestResultFgnd;

    LddTestResultFgnd = FLSTST_NOT_TESTED;
    /* Get the last Fgnd test result of the driver */
    LddTestResultFgnd = FlsTst_LastFgndResult;
    
    return LddTestResultFgnd;
}
#endif /* #if (FLSTST_FGND_TEST_ENABLE == true) */

#if (FLSTST_BGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestSignatureBgnd
 * Description   : Service returns the Flash Test result in background mode.
 *
 *END**************************************************************************/
FlsTst_TestSignatureBgndType FlsTst_GetTestSignatureBgnd(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    /* Local variable to store the driver bgnd test result */
    FlsTst_TestSignatureBgndType LddTestResult;

    LddTestResult.BgndTestIntervalId = 0U;
    LddTestResult.BgndSignatureValue = 0U;

    /* Check if the module is initialized */
    if (FlsTst_LastBgndTestResult.SumResultFlag != FLSTST_RESULT_NOT_TESTED)
    {
        /* Get the last test interval id */
        LddTestResult.BgndTestIntervalId = FlsTst_LastBgndTestResult.TestIntervalId;
        LddTestResult.BgndSignatureValue = FlsTst_LastBgndTestResult.SumSignature;
    }
    
    return LddTestResult;
}
#endif /* #if (FLSTST_BGND_TEST_ENABLE == true) */

#if (FLSTST_FGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestSignatureFgnd
 * Description   : Service returns the Flash Test result in foreground mode.
 *
 *END**************************************************************************/
FlsTst_TestSignatureFgndType FlsTst_GetTestSignatureFgnd(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    /* Local variable to store the driver fgnd test result status */
    FlsTst_TestSignatureFgndType LulTestResult;

    LulTestResult.FgndTestBlockId = 0U;
    LulTestResult.FgndSignatureValue = 0U;

    SDK_ENTER_CRITICAL();
    if (FlsTst_LastFgndResult != FLSTST_NOT_TESTED)
    {
        LulTestResult.FgndTestBlockId = FlsTst_LastFgndSignature.FgndTestBlockId;
        /* Load the signature of the last Fgnd check */
        LulTestResult.FgndSignatureValue = FlsTst_LastFgndSignature.FgndSignatureValue;
    }
    SDK_EXIT_CRITICAL();
    
    return LulTestResult;
}
#endif /* #if (FLSTST_FGND_TEST_ENABLE == true) */

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_Init
 * Description   : Service for Flash Test initialization.
 *
 *END**************************************************************************/
void FlsTst_Init(const FlsTst_ConfigType *ConfigPtr)
{
    /*Check the Flash Test driver has been initialized or not*/
    DEV_ASSERT(FLSTST_UNINIT == FlsTst_CurrentState);
    DEV_ASSERT(NULL==ConfigPtr);

    FlsTst_ConfigPtr = &FlsTst_Config;

    /* set the bgnd test result as not tested */
    FlsTst_LastFgndResult = FLSTST_NOT_TESTED;
    FlsTst_TestComplete = false;

    FlsTst_ResetResultDta();

    /* No action required */
    FlsTst_Var.BgndCheckState = FLSTST_BGND_CHECK_INIT;
    FlsTst_CurrentState = FLSTST_INIT;

    FlsTst_ResetDetailErrDta();

#if (FLSTST_INJECT_TEST_API == true)
    FlsTst_InjectTestResult = FLSTST_RESULT_NOT_TESTED;
    FlsTst_InjectTestSignature = FLSTST_CRC32_INITIAL_VALUE;
#endif
}

#if (FLSTST_BGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_MainFunction
 * Description   : Service for executing the Flash Test in background mode.
 *
 *END**************************************************************************/
void FlsTst_MainFunction(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    DEV_ASSERT(NULL!=FlsTst_ConfigPtr->BgndBlkConfig);
    /* Local pointer variable to hold the individual test block params */
    const FlsTst_BlockConfigType *LpFlsTstBlock;
    /* Variable to hold  number of byte to process in one call  */
    uint32_t LulByteToProcess;
    /* Local union variable to access crc value */
    /* MR12 RULE 19.2 VIOLATION: The LddCrcConvert need to be adapted to different algorithm results,
     * thus, couldn't adhere to M3CM Rule-19.2
     */
    FlsTst_CrcConvertType LddCrcConvert; /*PRQA S 759*/
    /* Variable to hold  loop count */
    uint32_t LulLoopCount;
    /* Variable to hold  number of atomic cell count */
    uint32_t LulAtomicCellCount;

    /*FLSTST State changed from FLSTST_INIT mode to RUNNING mode automatically*/
    if (FLSTST_INIT == FlsTst_CurrentState)
    {
        FlsTst_CurrentState = FLSTST_RUNNING;
        FlsTst_ResetBgndTestVar();
    }
    else
    {
        /* No action required */
    }

    if ((FLSTST_RUNNING == FlsTst_CurrentState) &&
            (FlsTst_ConfigPtr->MaxBgndBlkNo > FLSTST_ZERO))
    {
        if (true == FlsTst_TestComplete)
        {
            /* Background test blocks are tested completely */
            if (FlsTst_BgndTestIntervalId >= FLSTST_TEST_INTERVAL_ID_END_VALUE)
            {
                FlsTst_BgndTestIntervalId = FLSTST_ZERO;
            }
            else
            {
                ++FlsTst_BgndTestIntervalId;
            }
            FlsTst_TestComplete = false;
        }
        else
        {
            /* No action required */
        }
        FlsTst_CurBgndTestResult.TestIntervalId = FlsTst_BgndTestIntervalId;

        /* Load the test block parameters based on the index */
        LpFlsTstBlock = &(FlsTst_ConfigPtr->BgndBlkConfig[FlsTst_Var.BgndConfigIndex]);

        if (FLSTST_BGND_CHECK_INIT == FlsTst_Var.BgndCheckState)
        {
            /* Initialize the CRC value for new test */
            FlsTst_Var.BgndCheckState = FLSTST_BGND_CHECK_INPROGRESS;
        }
        else
        {
            /* No action required */
        }

        /* TRACE [R4,FlsTst139] */
        if (FLSTST_BGND_CHECK_INPROGRESS == FlsTst_Var.BgndCheckState)
        {
            /* Check block size is greater than no of cell to be tested in
            * one scheduled task (FlsTst_MainFunction() call), if yes load
            * maximum value configured for one scheduled task.
            */
            if (((LpFlsTstBlock->TestBlockBaseAddress +
                    LpFlsTstBlock->TestBlockSize) -
                    FlsTst_Var.ReadAddress)
                    > LpFlsTstBlock->NumberOfTestedCells)
            {
                LulByteToProcess = LpFlsTstBlock->NumberOfTestedCells;
            }
            else
            {
                LulByteToProcess = ((LpFlsTstBlock->TestBlockBaseAddress +
                                        LpFlsTstBlock->TestBlockSize) -
                                    FlsTst_Var.ReadAddress);
            }

            /* Initialize cell count to zero */
            LulLoopCount = 0;
            /*The First check of this block*/
            if (FlsTst_Var.ReadAddress == LpFlsTstBlock->TestBlockBaseAddress)
            {
                if (LulByteToProcess >= FLSTST_NUMBER_OF_TESTED_CELLS_ATOMIC)
                {
                    LulAtomicCellCount = FLSTST_NUMBER_OF_TESTED_CELLS_ATOMIC;
                }
                else
                {
                    LulAtomicCellCount = LulByteToProcess;
                }

                /* Calculate the CRC value for one cell atomic*/
                FlsTst_Var.CalculatedCrc = FlsTst_CalculateCrc(LpFlsTstBlock->TestAlgorithm,
                                            FlsTst_Var.ReadAddress,
                                            LulAtomicCellCount,
                                            0x00, true);
                FlsTst_Var.ReadAddress += LulAtomicCellCount;
                LulLoopCount = LulAtomicCellCount;
            }

            /* calculate the CRC value for new cell */
            while ((FLSTST_RUNNING == FlsTst_CurrentState) && (LulLoopCount < LulByteToProcess))
            {
                if ((LulByteToProcess - LulLoopCount) >= FLSTST_NUMBER_OF_TESTED_CELLS_ATOMIC)
                {
                    LulAtomicCellCount = FLSTST_NUMBER_OF_TESTED_CELLS_ATOMIC;
                }
                else
                {
                    LulAtomicCellCount = LulByteToProcess - LulLoopCount;
                }
                /* Calculate the CRC value for one cell atomic*/
                FlsTst_Var.CalculatedCrc = FlsTst_CalculateCrc(LpFlsTstBlock->TestAlgorithm,
                                            FlsTst_Var.ReadAddress,
                                            LulAtomicCellCount,
                                            FlsTst_Var.CalculatedCrc,
                                            false);
                FlsTst_Var.ReadAddress += LulAtomicCellCount;
                LulLoopCount += LulAtomicCellCount;
            }
            /*Check whether the block checked complete*/
            if (FlsTst_Var.ReadAddress >=
                    (LpFlsTstBlock->TestBlockBaseAddress +
                        LpFlsTstBlock->TestBlockSize))
            {
                LddCrcConvert = FlsTst_GetSignatureFromFlash(LpFlsTstBlock->SignatureAddress,
                                LpFlsTstBlock->TestAlgorithm);
                /* Check the whether calculated crc matching with stored crc */

                if (LddCrcConvert.Crc32Data == FlsTst_Var.CalculatedCrc)
                {
                    /* TRACE [R4,FlsTst160] */
                    FlsTst_CurBgndTestResult.TestResultFlag[FlsTst_Var.BgndConfigIndex] = FLSTST_RESULT_OK;
                    FlsTst_CurBgndTestResult.TestSignature[FlsTst_Var.BgndConfigIndex].Crc32Data = FlsTst_Var.CalculatedCrc;
                }
                else
                {
                    /* Report error  and change overall bgnd result status to not ok */
                    FlsTst_CurBgndTestResult.TestResultFlag[FlsTst_Var.BgndConfigIndex] = FLSTST_RESULT_NOT_OK;
                    FlsTst_CurBgndTestResult.TestSignature[FlsTst_Var.BgndConfigIndex].Crc32Data = FlsTst_Var.CalculatedCrc;
                    FlsTst_CurBgndTestResult.SumResultFlag = FLSTST_RESULT_NOT_OK;
                }

                /* Increment the test block index */
                ++FlsTst_Var.BgndConfigIndex;
                /*Check this test interval completed or not*/
                if (FlsTst_Var.BgndConfigIndex >= FlsTst_ConfigPtr->MaxBgndBlkNo)
                {
                    /*Calculta the overall sigature result*/
                    if (FlsTst_CurBgndTestResult.SumResultFlag != FLSTST_RESULT_NOT_OK)
                    {
                        FlsTst_CurBgndTestResult.SumResultFlag = FLSTST_RESULT_OK;
                    }
                    /* MR12 RULE 11.4 VIOLATION: In order to guarantee the consent of the function interface,
                                * thus, couldn't adhere to M3CM Rule-11.4
                                */
                    LddCrcConvert.Crc32Data = FlsTst_CalculateCrc(FLSTST_32BIT_CRC,
                                                (uint32_t)&FlsTst_CurBgndTestResult.TestSignature[0],/*PRQA S 0306*/
                                                sizeof(FlsTst_CurBgndTestResult.TestSignature),
                                                FLSTST_CRC32_INITIAL_VALUE,
                                                true);
                    FlsTst_CurBgndTestResult.SumSignature = LddCrcConvert.Crc32Data;

                    SDK_ENTER_CRITICAL();
                    FlsTst_CacheBgndTestResult();
                    SDK_EXIT_CRITICAL();
#if (FLSTST_TEST_COMPLETED_NOTIFICATION_SUPPORTED == true)
                    if (NULL != FlsTst_ConfigPtr->BgndCompNotifyFuncPtr)
                    {
                        FlsTst_ConfigPtr->BgndCompNotifyFuncPtr();
                    }
                    else
                    {
                        /* No action required */
                    }
#endif/*(FLSTST_TEST_COMPLETED_NOTIFICATION_SUPPORTED == true)*/
                    /*TReset index and flstst state*/
                    FlsTst_Var.BgndConfigIndex = FLSTST_ZERO;
                    /* On completion of the one test cycle call-back notification will be invoked*/
                    FlsTst_TestComplete = true;
                    FlsTst_CurrentState = FLSTST_INIT;
                }
                else
                {
                    /* No action required */
                }
                /* Load the test block parameters based on the index */
                FlsTst_Var.ReadAddress = FlsTst_ConfigPtr->BgndBlkConfig[FlsTst_Var.BgndConfigIndex].TestBlockBaseAddress;
                FlsTst_Var.BgndCheckState = FLSTST_BGND_CHECK_INIT;
            }
            else
            {
                /* No action required */
            }
        }
        else
        {
            /* No action required */
        }
    }
    else
    {
        /* No action required */
    }
}
#endif /* #if (FLSTST_BGND_TEST_ENABLE == true) */

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_Resume
 * Description   : Service for continuing the Flash Test at the point
 *                  it was suspended.
 *
 *END**************************************************************************/
void FlsTst_Resume(void)
{
    DEV_ASSERT(FLSTST_SUSPENDED == FlsTst_CurrentState);

    FlsTst_CurrentState = FLSTST_RUNNING;
    
}

#if (FLSTST_FGND_TEST_ENABLE == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_StartFgnd
 * Description   : Service for executing foreground Flash Test.
 *
 *END**************************************************************************/
void FlsTst_StartFgnd(FlsTst_BlockIdFgndType FgndBlockId)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    DEV_ASSERT(NULL!=FlsTst_ConfigPtr->FgndBlkConfig);
    DEV_ASSERT(FgndBlockId < FlsTst_ConfigPtr->MaxFgndBlkNo);

    /* Local variable to hold stored crc */
    /* MR12 RULE 19.2 VIOLATION: The LulStoredCrc need to be adapted to different algorithm results,
     * thus, couldn't adhere to M3CM Rule-19.2
     */
    FlsTst_CrcConvertType LulStoredCrc; /*PRQA S 759*/
    /* Local Pointer to FlsTstBlockConfigType configuration */
    const FlsTst_BlockConfigType *LpFlsTstBlock;
    /* Local union variable to access crc value */
    FlsTst_CrcConvertType LulCalculatedCrc; /*PRQA S 759*/

    /* Get the corresponding block parameters */
    LpFlsTstBlock = &(FlsTst_ConfigPtr->FgndBlkConfig[FgndBlockId]);

    /* Get the calculated CRC value from CRC unit and stored crc value.*/
    LulCalculatedCrc.Crc32Data = FlsTst_CalculateCrc(LpFlsTstBlock->TestAlgorithm, LpFlsTstBlock->TestBlockBaseAddress,\
                                                        LpFlsTstBlock->TestBlockSize, 0x00000000U, true);

    LulStoredCrc = FlsTst_GetSignatureFromFlash(LpFlsTstBlock->SignatureAddress, LpFlsTstBlock->TestAlgorithm);

    /* Check the calculated crc and stored crc*/
    if (LulCalculatedCrc.Crc32Data == LulStoredCrc.Crc32Data)
    {
        FlsTst_LastFgndResult = FLSTST_OK;
    }
    else
    {
        FlsTst_LastFgndResult = FLSTST_NOT_OK;
        FlsTst_ErrDetail.FgndErrDetail.FgndErrBlockIndex = FgndBlockId;
        FlsTst_ErrDetail.FgndErrDetail.FgndErrStatus = true;
        FlsTst_ErrDetail.FgndErrDetail.FgndErrSignature = LulCalculatedCrc.Crc32Data;
    }

    FlsTst_LastFgndSignature.FgndTestBlockId = FgndBlockId;
    FlsTst_LastFgndSignature.FgndSignatureValue = LulCalculatedCrc.Crc32Data;

}
#endif /* #if (FLSTST_FGND_TEST_ENABLE == true) */
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_Suspend
 * Description   : Service for suspending current operation of the Flash Test,
 *                   until FlsTst_Resume is called.
 *
 *END**************************************************************************/
void FlsTst_Suspend(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    /* Suspend bgnd check only if it is in RUNNING or INIT state */
    /* MR12 RULE 13.5 VIOLATION: The FlsTst_CurrentState is a machine state,can only be in one stete at a time,
            * thus, couldn't adhere to M3CM Rule-13.5
            */
    if ((FLSTST_INIT == FlsTst_CurrentState) || (FLSTST_RUNNING == FlsTst_CurrentState)) /*PRQA S 3415*/
    {
        FlsTst_CurrentState = FLSTST_SUSPENDED;
    }
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_TestEcc
 * Description   : Service executes a test of ECC hardware. This is only
 *                  applicable in case the hardware provices such functionality.
 *
 *END**************************************************************************/
void FlsTst_TestEcc(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);

    /* Local variable to hold the return value of the function */
    bool LenReturnValue = true;
    
    SDK_ENTER_CRITICAL();
    LenReturnValue = (false == FlsTst_Lld_GetEccErrFlag()) ? true : false;
    /* Check if any ecc errors happened */
    if (false==LenReturnValue)
    {
        FlsTst_ErrDetail.EccErrDetail.EccStatus = true;
        FlsTst_ErrDetail.EccErrDetail.EccFaultAddress = FlsTst_Lld_GetEccErrAddress();
    }
    else
    {
        FlsTst_ErrDetail.EccErrDetail.EccStatus = false;
        FlsTst_ErrDetail.EccErrDetail.EccFaultAddress = 0U;
    }

    FlsTst_Lld_ClearEccErrFlag();
    SDK_EXIT_CRITICAL();
}

#if (FLSTST_INJECT_TEST_API == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_StartInject
 * Description   :  Service for executing the Flash Test in inject mode.
 *
 *END**************************************************************************/
void FlsTst_StartInject(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    DEV_ASSERT(NULL!=FlsTst_ConfigPtr->InjectBlkConfig);

    /* Local variable to hold stored crc */
    /* MR12 RULE 19.2 VIOLATION: The Crc results need to be adapted to different algorithm results,
     * thus, couldn't adhere to M3CM Rule-19.2
     */
    FlsTst_CrcConvertType LulStoredOrgCrc ; /*PRQA S 759*/
    FlsTst_CrcConvertType LulStoredInjCrc ; /*PRQA S 759*/
    /* Local union variable to access crc value */
    FlsTst_CrcConvertType LulCalculatedCrc; /*PRQA S 759*/

    /* Get the calculated CRC value from CRC unit and stored crc value.*/
    LulCalculatedCrc.Crc32Data = FlsTst_CalculateCrc(FlsTst_ConfigPtr->InjectBlkConfig->TestAlgorithm, \
                                    FlsTst_ConfigPtr->InjectBlkConfig->InjectBlockBaseAddress, \
                                    FlsTst_ConfigPtr->InjectBlkConfig->InjectBlockSize, \
                                    0x00000000U, \
                                    true);
    /* MR12 RULE 11.4 VIOLATION: In order to guarantee the consent of the function interface,
                                * thus, couldn't adhere to M3CM Rule-11.4
                                */
    LulCalculatedCrc.Crc32Data = FlsTst_CalculateCrc(FlsTst_ConfigPtr->InjectBlkConfig->TestAlgorithm, \
                                    (uint32_t)&(FlsTst_ConfigPtr->InjectBlkConfig->InjectValue),4U, LulCalculatedCrc.Crc32Data, false);/*PRQA S 0306*/
    LulStoredInjCrc = FlsTst_GetSignatureFromFlash(FlsTst_ConfigPtr->InjectBlkConfig->InjectSignatureAddress, \
                        FlsTst_ConfigPtr->InjectBlkConfig->TestAlgorithm);
    LulStoredOrgCrc = FlsTst_GetSignatureFromFlash(FlsTst_ConfigPtr->InjectBlkConfig->OriginalSignatureAddress, \
                        FlsTst_ConfigPtr->InjectBlkConfig->TestAlgorithm);

    /* Check the calculated crc and stored crc*/
    SDK_ENTER_CRITICAL();
    if ((LulCalculatedCrc.Crc32Data == LulStoredInjCrc.Crc32Data) && (LulStoredOrgCrc.Crc32Data != LulCalculatedCrc.Crc32Data))
    {
        FlsTst_InjectTestResult = FLSTST_RESULT_OK;
    }
    else
    {
        FlsTst_InjectTestResult = FLSTST_RESULT_NOT_OK;
    }
    FlsTst_InjectTestSignature = LulCalculatedCrc.Crc32Data;
    SDK_EXIT_CRITICAL();

}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestResultInject
 * Description   :  Service for getting the result of inject test.
 *
 *END**************************************************************************/
FlsTst_TestResultType FlsTst_GetTestResultInject(void)
{   
    return FlsTst_InjectTestResult;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_GetTestSignatureInject
 * Description   : Service for getting the signature of inject test.
 *
 *END**************************************************************************/
uint32_t FlsTst_GetTestSignatureInject(void)
{
    DEV_ASSERT(FLSTST_UNINIT != FlsTst_CurrentState);
    /* Local variable to store the driver bgnd test result */
    uint32_t LddTestResult = 0;
    SDK_ENTER_CRITICAL();
    if (FlsTst_InjectTestResult != FLSTST_RESULT_NOT_TESTED)
    {
        /* Load the signature of the last Fgnd check */
        LddTestResult = FlsTst_InjectTestSignature;
    }
    SDK_EXIT_CRITICAL();
    return LddTestResult;
}

#endif /* #if (FLSTST_INJECT_TEST_API == true) */


/*==================================================================================================
 *                                       SafMgr FUNCTIONS
==================================================================================================*/
#if (FLSTST_SAFMGR_SUPPORTED==true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrInit
 * Description   : service for initialization of the FlsTst module for SafMgr.
 *
 *END**************************************************************************/
bool FlsTst_SafMgrInit(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;
    if(FLSTST_UNINIT == FlsTst_CurrentState)
    {
        FlsTst_Init(NULL);
    }

    if (FLSTST_UNINIT != FlsTst_CurrentState)
    {
        ReturnValue = true;
    }

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrDeInit
 * Description   : service for de-initialization of the FlsTst module for SafMgr.
 *
 *END**************************************************************************/
bool FlsTst_SafMgrDeInit(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;
    if(FLSTST_UNINIT != FlsTst_CurrentState)
    {
        FlsTst_DeInit();
    }

    if (FLSTST_UNINIT == FlsTst_CurrentState)
    {
        ReturnValue = true;
    }

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrStartupMain
 * Description   : service for startup test main function of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
bool FlsTst_SafMgrStartupMain(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = true;

    for (uint32_t LoopCnt = 0; LoopCnt < FlsTst_ConfigPtr->MaxFgndBlkNo; ++LoopCnt)
    {
        FlsTst_StartFgnd(LoopCnt);
    }

    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrRuntimeMain
 * Description   : service for runtime test main function of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
bool FlsTst_SafMgrRuntimeMain(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = false;

    FlsTst_MainFunction();
    /* MR12 RULE 13.5 VIOLATION: The FlsTst_CurrentState is a machine state,can only be in one stete at a time,
     * thus, couldn't adhere to M3CM Rule-13.5
     */
    if ((FLSTST_RUNNING == FlsTst_CurrentState) || (FLSTST_INIT == FlsTst_CurrentState)) /*PRQA S 3415*/
    {
        ReturnValue = true;
    }
    else
    {
        ReturnValue = false;
    }

    return ReturnValue;
}
#if (FLSTST_INJECT_TEST_API == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrInjectMain
 * Description   : service for inject test main function of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
bool FlsTst_SafMgrInjectMain(void)
{
    /* Local variable to hold the return value of the function */
    bool ReturnValue = true;

    FlsTst_StartInject();

    return ReturnValue;
}
#endif /* #if (FLSTST_INJECT_TEST_API == true) */

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrGetStartupRes
 * Description   : service for getting the startup test result of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
SafMgr_ResultType FlsTst_SafMgrGetStartupRes(void)
{
    /* Local variable to hold the return value of the function */
    SafMgr_ResultType ReturnValue = SAFMGR_RESULT_NOT_TESTED;

    if (FLSTST_NOT_TESTED == FlsTst_LastFgndResult)
    {
        ReturnValue = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (FlsTst_LastFgndResult == FLSTST_NOT_OK)
    {
        ReturnValue = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        ReturnValue = SAFMGR_RESULT_OK;
    }
    return ReturnValue;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrGetRuntimeRes
 * Description   : service for getting the runtime test result of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
SafMgr_ResultType  FlsTst_SafMgrGetRuntimeRes(void)
{
    /* Local variable to hold the return value of the function */
    SafMgr_ResultType ReturnValue = SAFMGR_RESULT_NOT_TESTED;

    if (FLSTST_RESULT_NOT_TESTED == FlsTst_LastBgndTestResult.SumResultFlag)
    {
        ReturnValue = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (FlsTst_LastBgndTestResult.SumResultFlag == FLSTST_RESULT_NOT_OK)
    {
        ReturnValue = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        ReturnValue = SAFMGR_RESULT_OK;
    }
    return ReturnValue;
}
#if (FLSTST_INJECT_TEST_API == true)

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrGetInjectRes
 * Description   : service for getting the inject test result of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
SafMgr_ResultType  FlsTst_SafMgrGetInjectRes(void)
{
    /* Local variable to hold the return value of the function */
    SafMgr_ResultType ReturnValue = SAFMGR_RESULT_NOT_TESTED;

    if (FLSTST_RESULT_NOT_TESTED == FlsTst_InjectTestResult)
    {
        ReturnValue = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (FlsTst_InjectTestResult == FLSTST_RESULT_NOT_OK)
    {
        ReturnValue = SAFMGR_RESULT_NOT_OK;
    }
    else
    {
        ReturnValue = SAFMGR_RESULT_OK;
    }
    return ReturnValue;
}
#endif /* #if (FLSTST_INJECT_TEST_API == true) */

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrStartupGetErr
 * Description   : service for getting the startup test err details of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
void FlsTst_SafMgrStartupGetErr(FlsTst_FrngErrDetailType *FrngErrDetail)
{
    DEV_ASSERT(NULL != FrngErrDetail);

    *FrngErrDetail = FlsTst_ErrDetail.FgndErrDetail;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrRuntimeGetErr
 * Description   : service for getting the runtime test err details of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
void FlsTst_SafMgrRuntimeGetErr(FlsTst_BgndErrDetailType * BgndErrDetail)
{
    DEV_ASSERT(NULL != BgndErrDetail);

    *BgndErrDetail = FlsTst_ErrDetail.BgndErrDetail;
}

#if (FLSTST_INJECT_TEST_API == true)
/*FUNCTION**********************************************************************
 *
 * Function Name : FlsTst_SafMgrInjectGetErr
 * Description   : service for getting the inject test err details of the
 *                 FlsTst module for SafMgr.
 *
 *END**************************************************************************/
void FlsTst_SafMgrInjectGetErr(FlsTst_InjectErrDetailType *InjectErrDetail)
{
    DEV_ASSERT(NULL != InjectErrDetail);

    if (FlsTst_InjectTestResult == FLSTST_RESULT_NOT_OK)
    {
        InjectErrDetail->Status = true;
        InjectErrDetail->InjectErrSignature = FlsTst_InjectTestSignature;
    }
    else
    {
        InjectErrDetail->Status = false;
        InjectErrDetail->InjectErrSignature = 0;
    }
}
#endif /* #if (FLSTST_INJECT_TEST_API == true) */
#endif /* #if (FLSTST_SAFMGR_SUPPORTED==true) */
#ifdef __cplusplus
}
#endif

/** @} */