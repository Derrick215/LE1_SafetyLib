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

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "ecctst_fls.h"
#include "device_registers.h"
#include "interrupt_manager.h"

/*==================================================================================================
 *                                      LOCAL MACROS
==================================================================================================*/

/*==================================================================================================
 *                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
 *                                      LOCAL VARIABLES
==================================================================================================*/
static FlsEcc_ConfigType const * FlsEcc_ConfigPtr = NULL;
FlsEcc_RunningStatusType FlsEcc_Status;
FlsEcc_ResultType FlsEcc_Result; 
static FlsEcc_ResultStatusType FlsEcc_SumResult = FLSECC_NOT_TESTED;
/*==================================================================================================
 *                                      GLOBAL VARIABLES
==================================================================================================*/
static void FlsEcc_SetFDBERR(void) __attribute__((section(".code_ram"),noinline)) ;
static void FlsEcc_ClearFDBERR(void) __attribute__((section(".code_ram"),noinline)) ;
static void EccTst_Lld_Fls_TestInject(uint32_t TestAddr) __attribute__((section(".code_ram"),noinline)) ;
void EFM_Ecc_IRQHandler(void) __attribute__((section(".code_ram"),noinline)) ;
void FLASH_ECC_Fault_Handler(void) __attribute__((section(".code_ram"),noinline)) ;
/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/

static void FlsEcc_SetFDBERR(void)
{
    EFM->ERR_INJECT_CTRL = EFM_ERR_INJECT_CTRL_ECCERR_INJ_EN(3U);
}

static void FlsEcc_ClearFDBERR(void)
{
    EFM->ERR_INJECT_CTRL = 0x00000000U;
}

static void EccTst_Lld_Fls_TestInject(uint32_t TestAddr)
{
    uint32_t TempAddr = TestAddr;
    volatile uint8_t TempData = 0;
    /* MR12 RULE 11.4 VIOLATION: The parameter TestAddr is a configure and cacultle result in YTM Config tools,
    * thus, couldn't adhere to M3CM Rule-11.4
    */
    FlsEcc_SetFDBERR();
    TempData = *((uint8_t *)TempAddr);/*PRQA S 0306*/
    TempData = TempData+1U;
    FlsEcc_ClearFDBERR();
}


/**
 * @brief  Enable or disable the UNRECOVERRIE interrupt
 *
 * @param[in] Enable
 * @return void
 */
static inline void FlsEcc_SetUNRECOVERRIE(bool Enable)
{
    if(true == Enable)
    {
        EFM->CTRL |= EFM_CTRL_UNRECOVERRIE_MASK;
    }
    else
    {
        EFM->CTRL &= ~EFM_CTRL_UNRECOVERRIE_MASK;
    }
}
/**
 * @brief           Read flash two bit ecc error flag
 * @details         This function will read flash one bit ecc error flags
 * @return          bool
*/
bool FlsEcc_GetTwoBitEccErrFlag(void)
{
    return ((bool)((EFM->STS & EFM_STS_UNRECOVERR_MASK) >> EFM_STS_UNRECOVERR_SHIFT));
}
/**
 * @brief   Clear flash two bit ecc error flag
 * @details This function will clear flash ecc error flags
 * @return  void
 */
void FlsEcc_ClearTwoBitEccErrFlag(void)
{
    EFM->STS = EFM_STS_UNRECOVERR_MASK;
}

static inline FlsEcc_AddressType FlsEcc_GetEccErrAddr(void)
{
    return (FlsEcc_AddressType)EFM->ECCERR_ADDR;
}

/**
 * @brief Init the ecc error interrupt
 *
 * @param[in] EccIntcEnable
 * @return void
 */
static void EccTst_Lld_EccErrIntcInit(bool EccIntcEnable)
{
    if(true == EccIntcEnable)
    {
        /*Enable the flash ecc error interrupt*/
        FlsEcc_SetUNRECOVERRIE(true);
    }
    else
    {
        /*Disable the flash ecc error interrupt*/
        FlsEcc_SetUNRECOVERRIE(false);
    }
}

/**
 * @brief Init the data of the ecc test
 *
 * @param[in] void
 * @return void
 */
static void EccTst_Lld_Fls_DataInit(void)
{
    uint8_t BlockCount = 0;
    while(BlockCount<ECCTST_FLASH_ECC_MAX_BLOCK_NUM)
    {
        FlsEcc_Result.TwoBitTestResult[BlockCount] = FLSECC_NOT_TESTED;
        ++BlockCount;
    }
    FlsEcc_Status.TestStatus = FLSECC_UNINIT;
    FlsEcc_Status.RunningBlockIndex = 0;
    FlsEcc_SumResult = FLSECC_NOT_TESTED;
}
/**
 * @brief  Check the result of the ecc test
 *
 * @param[in] CheckAddr  the address of the ecc error
 * @return FlsEcc_ResultStatusType
 */
static FlsEcc_ResultStatusType EccTst_Lld_Fls_ResultCheck(FlsEcc_AddressType CheckAddr)
{
    FlsEcc_ResultStatusType ret = FLSECC_NOT_TESTED;
    /* MR12 RULE 13.5 VIOLATION: The order in which the functions are executed follows operator rules,
     * thus, couldn't adhere to M3CM Rule-13.5
     */
    if((true == FlsEcc_GetTwoBitEccErrFlag())&&(FlsEcc_GetEccErrAddr()==CheckAddr))/*PRQA S 3415*/
    {
        ret = FLSECC_OK;
    }
    else
    {
        ret = FLSECC_NOT_OK;
    }

    return ret;
}
/**
 * @brief Test the one block of the flash
 *
 * @param BlockIndex block index
 * @return void
 */
static void EccTst_Lld_Fls_TestBlock(uint8_t BlockIndex)
{
    /*step2: test two bit ecc error*/
    EccTst_Lld_Fls_TestInject(FlsEcc_ConfigPtr->TestBlockPtr[BlockIndex].TwoBitTestAddr);

    if(false == FlsEcc_ConfigPtr->ErrIntcEnable)
    {
        // FlsEcc_Result.TwoBitTestResult[FlsEcc_Status.RunningBlockIndex] = \
        //         EccTst_Lld_Fls_ResultCheck(FlsEcc_ConfigPtr->TestBlockPtr[BlockIndex].TwoBitTestAddr);
        // FlsEcc_ClearTwoBitEccErrFlag();
    }
    else
    {
        /*Nothing to do,the result */
    }
}

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_EccErrIrqProcess
 * Description   : This function is used to process the ecc error interrupt.
 *
 *END**************************************************************************/
void EccTst_Lld_Fls_EccErrIrqProcess(void)
{
    if(true == FlsEcc_GetTwoBitEccErrFlag())
    {
        /*Check the block ecc test reult, and call the notification*/

        FlsEcc_Result.TwoBitTestResult[FlsEcc_Status.RunningBlockIndex] = \
                EccTst_Lld_Fls_ResultCheck(FlsEcc_ConfigPtr->TestBlockPtr[FlsEcc_Status.RunningBlockIndex].TwoBitTestAddr);
        if(FlsEcc_ConfigPtr->ErrIntcNotification != NULL)
        {
            FlsEcc_ConfigPtr->ErrIntcNotification();
        }
        else
        {
            /*do nothing*/
        }
        FlsEcc_ClearTwoBitEccErrFlag();
    }
    else
    {
        /*do nothing*/
    }
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_Init
 * Description   : Service for init the ecc test
 *
 *END**************************************************************************/
bool EccTst_Lld_Fls_Init(FlsEcc_ConfigType const * FlsEccTstConfigPtr)
{

    DEV_ASSERT(FlsEccTstConfigPtr != NULL);
    
    bool ret = true;

    if(FlsEcc_Status.TestStatus!=FLSECC_UNINIT)
    {
        ret = false;
    }
    else
    {
        EccTst_Lld_Fls_DataInit();
        /*Enable the flash ecc error interrupt*/

        if(FlsEccTstConfigPtr->ErrIntcEnable==true)
        {
            INT_SYS_InstallHandler(EFM_IRQn, EFM_Ecc_IRQHandler, NULL);
            INT_SYS_EnableIRQ(EFM_IRQn);
            EccTst_Lld_EccErrIntcInit(FlsEccTstConfigPtr->ErrIntcEnable);
        }
        else {
            EccTst_Lld_EccErrIntcInit(false);
        }   

        

        FlsEcc_ConfigPtr = FlsEccTstConfigPtr;
        FlsEcc_Status.TestStatus = FLSECC_INIT;
        ret = true;
    }
    
    return ret;
}

void FLASH_ECC_Fault_Handler(void)
{
    EFM->ERR_INJECT_CTRL = 0x00000000U;
    if(true == FlsEcc_GetTwoBitEccErrFlag())
    {
        SCB->CCR = SCB_CCR_STKALIGN_Msk | SCB_CCR_UNALIGN_TRP_Msk;
        EccTst_Lld_Fls_EccErrIrqProcess();
    }
    else
    {
        /* If other fault callback is not installed, software reset for default. */
        SystemSoftwareReset();
    }
    
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_MainFunction
 * Description   : Service for main function of the ecc test
 *
 *END**************************************************************************/
bool EccTst_Lld_Fls_MainFunction(void)
{
    bool ret = true;
    if(FlsEcc_Status.TestStatus==FLSECC_UNINIT)
    {
        ret = false;
    }
    else
    {
        if(FlsEcc_Status.TestStatus==FLSECC_RUNNING)
        {
            /*do nothing*/
        }
        else
        {
            uint8_t BlockCount = 0;
            /*clear the error flag before test*/

#if 0
            Fls_Lld_ClearOneBitEccErrFlag();
#endif
            FlsEcc_ClearTwoBitEccErrFlag();
            /* Use FLASH_ECC_Fault_Handler to instead of HardFault_Handler */
            INT_SYS_InstallHandler(HardFault_IRQn, FLASH_ECC_Fault_Handler, NULL);
            FlsEcc_Status.TestStatus = FLSECC_RUNNING;
            /*running the test in order of block index*/
            for(BlockCount = 0; BlockCount<FlsEcc_ConfigPtr->TestBlockNum; ++BlockCount)
            {
                FlsEcc_Status.RunningBlockIndex = BlockCount;
                EccTst_Lld_Fls_TestBlock(FlsEcc_Status.RunningBlockIndex);
            }

            /*Aggregate test results*/
            for(BlockCount = 0; ((BlockCount<FlsEcc_ConfigPtr->TestBlockNum)&&(BlockCount<ECCTST_FLASH_ECC_MAX_BLOCK_NUM)); ++BlockCount)
            {
                if((FLSECC_NOT_OK==FlsEcc_Result.TwoBitTestResult[BlockCount])||(FLSECC_NOT_TESTED==FlsEcc_Result.TwoBitTestResult[BlockCount]))
                { /*This branch is executed only when the Fls Ecc test failed, it is not executed in integration test*/
                    FlsEcc_SumResult = FlsEcc_Result.TwoBitTestResult[BlockCount];
                    break;
                }
                else
                {
                    FlsEcc_SumResult = FLSECC_OK;
                }
            }
            /*changed the test status*/
            FlsEcc_Status.TestStatus = FLSECC_COMPLETED;
        }
    }

    return ret;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_GetTestResult
 * Description   : Service for get the test result
 *
 *END**************************************************************************/
FlsEcc_ResultStatusType EccTst_Lld_Fls_GetTestResult(void)
{
    return FlsEcc_SumResult;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_GetErrorDetail
 * Description   : Service for get the error detail
 *
 *END**************************************************************************/
void EccTst_Lld_Fls_GetErrorDetail(FlsEcc_ResultType * ErrorDetailsPtr)
{
    DEV_ASSERT(ErrorDetailsPtr != NULL);

    *ErrorDetailsPtr = FlsEcc_Result;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Fls_DeInit
 * Description   : Service for deinit the flash ecc test
 *
 *END**************************************************************************/
void EccTst_Lld_Fls_DeInit(void)
{

    EccTst_Lld_EccErrIntcInit(FlsEcc_ConfigPtr->ErrIntcEnable);

    FlsEcc_ConfigPtr = NULL;
    FlsEcc_Status.TestStatus = FLSECC_UNINIT;
    EccTst_Lld_Fls_DataInit();
    if(FlsEcc_ConfigPtr->ErrIntcEnable==true)
    {
        INT_SYS_DisableIRQ(EFM_IRQn);
        EccTst_Lld_EccErrIntcInit(false);
    }
    else {
        /*do nothing*/
    }
}


/**
 * @brief EFM ECC error interrupt handler
 * 
 */
/* MR12 RULE 8.4 VIOLATION: The EFM_Ecc_IRQHandler is a interrupt service function, it's not necessary
 * to be declareation.
 */
void EFM_Ecc_IRQHandler(void) /*PRQA S 3408*/
{
     FlsEcc_ClearFDBERR();
     EccTst_Lld_Fls_EccErrIrqProcess();
}


#ifdef __cplusplus
}
#endif

/** @} */
