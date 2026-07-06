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
#include "ecctst_ram.h"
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
static RamEcc_ConfigType const *RamEcc_ConfigPtr = NULL;
static RamEcc_RunningStatusType RamEcc_Status;
static RamEcc_ResultDetailType RamEcc_Detail;
/*==================================================================================================
 *                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/
static inline void ReadRamAddr(void)
{
    volatile uint32_t RamInjectRead = 0U;
    RamInjectRead = *(uint32_t *)RamEcc_ConfigPtr->InjectAddress;
    (void)RamInjectRead;
}
/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/
void EMU_Ecc_IRQHandler(void);
static void RamEccInjectionIsr(void);

void RamEccInjectionIsr(void)
{
  /* Disable channel error injection */
  EMU0->EICHCR = 0x00000000U;
  /*Clear the BusFault exception flag*/
  SCB->CCR = SCB_CCR_STKALIGN_Msk | SCB_CCR_UNALIGN_TRP_Msk;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_EccErrIrqProcess
 * Description   : This function is used to process the ecc error interrupt.
 *
 *END**************************************************************************/
void EccTst_Lld_Ram_EccErrIrqProcess(void)
{
  if (EMU_ERIF_NCIF_MASK == (EMU0->ERIF & EMU_ERIF_NCIF_MASK))
  {
    RamEcc_Detail.RamEccErrorMode = ECCTST_RAM_NON_CORRECTABLE_ERROR;
    RamEcc_Status.TestStatus = RAMECC_COMPLETED;
    RamEcc_Detail.RamEccErrorAddress = EMU0->ERINFO->ADDR;
  }
  else if (EMU_ERIF_SCIF_MASK ==(EMU0->ERIF & EMU_ERIF_SCIF_MASK))
  {
    RamEcc_Detail.RamEccErrorMode = ECCTST_RAM_SINGLE_CORRECTABLE_ERROR;
    RamEcc_Status.TestStatus = RAMECC_COMPLETED;
    RamEcc_Detail.RamEccErrorAddress = EMU0->ERINFO->ADDR;
  }
  else
  {
    /*do nothing*/
  }
  EMU0->ERIF = 0x00010001U; /*< clear the EMU flag*/
}

/*!
 * @brief Initialize the EMU peripheral registers to their reset values.
 */
void EMU_Init(EMU_Type *const base)
{
    uint8_t idx = 0U;
    base->EIGCR = 0x00000000U;
    base->EICHCR = 0x00000000U;
#if (EMU_EICHD_COUNT > 1U)
    for (idx = 0; idx < EMU_EICHD_COUNT; idx++)
#endif
    {
        base->EICHD[idx].CHKBIT = 0x00000000U;
#if defined(FEATURE_EMU_SUPPORT_64BIT_INJECTION) && (FEATURE_EMU_SUPPORT_64BIT_INJECTION == 1U)
        base->EICHD[idx].DATAL = 0x00000000U;
        base->EICHD[idx].DATAH = 0x00000000U;
#else
        base->EICHD[idx].DATA = 0x00000000U;
#endif /* FEATURE_EMU_SUPPORT_64BIT_INJECTION */
        base->EICHD[idx].ADDR = 0x00000000U;

        base->ERINFO[idx].CNT = 0x00000000U;
    }

    base->ERIE = 0x00000000U;
    base->ERIF = 0xFFFFFFFFU;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_Init
 * Description   : Service for init the ecc test
 *
 *END**************************************************************************/
bool EccTst_Lld_Ram_Init(RamEcc_ConfigType const *RamEccTstConfigPtr)
{

  DEV_ASSERT(RamEccTstConfigPtr != NULL);

  EMU_Init(EMU0);

  bool ret = true;

  if (RamEcc_Status.TestStatus != RAMECC_UNINIT)
  {
    ret = false;
  }
  else
  {
    EMU0->EICHD[0].ADDR = RamEccTstConfigPtr->InjectAddress;
    // EMU0->ERIF = 0x00010001U; /*< clear the EMU flag*/

    if (RamEccTstConfigPtr->InjectDataEnable == true)
    {
      EMU0->EICHD[0].DATA = (uint32_t)0x1U << RamEccTstConfigPtr->InjectDataBit;
    }

    if (RamEccTstConfigPtr->InjectCheckBitEnable == true)
    {
      EMU0->EICHD[0].CHKBIT = (uint32_t)0x1U << RamEccTstConfigPtr->InjectCheckBit;
    }
    if (RamEccTstConfigPtr->ErrIntcEnable == true)
    {
      INT_SYS_InstallHandler(EMU0_IRQn, EMU_Ecc_IRQHandler, NULL);
      INT_SYS_EnableIRQ(EMU0_IRQn);
      EMU0->ERIE = 0x00010001U; /*< enable the EMU Single correctable and Non-Correctable Error interrupt*/
    }
    else
    {
      EMU0->ERIE =  0x00000000U; /*< disable the EMU interrupt*/
      INT_SYS_DisableIRQ(EMU0_IRQn);
    }
    EMU0->EICHCR = 0x00000001U; /*< enable the EMU inject*/
    EMU0->EIGCR = 0x89ABCDEFU; /*< enable the EMU global control*/
    RamEcc_ConfigPtr = RamEccTstConfigPtr;
    RamEcc_Status.TestStatus = RAMECC_INIT;
  }

  return ret;
}


/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_MainFunction
 * Description   : Service for main function of the ecc test
 *
 *END**************************************************************************/
bool EccTst_Lld_Ram_MainFunction(void)
{
  bool ret = true;
  
  if (RamEcc_Status.TestStatus != RAMECC_INIT)
  {
    ret = false;
  }
  else
  {
    RamEcc_Status.TestStatus = RAMECC_RUNNING;

    INT_SYS_InstallHandler(HardFault_IRQn, RamEccInjectionIsr, NULL);

    ReadRamAddr();
    __NOP();
    __NOP();
    if (RamEcc_ConfigPtr->ErrIntcEnable == false)
    {
      if (EMU_ERIF_NCIF_MASK ==  (EMU0->ERIF & EMU_ERIF_NCIF_MASK))
      {
        RamEcc_Detail.RamEccErrorMode = ECCTST_RAM_SINGLE_CORRECTABLE_ERROR;
        RamEcc_Status.TestStatus = RAMECC_COMPLETED;
        RamEcc_Detail.RamEccErrorAddress = EMU0->ERINFO->ADDR;
      }
      else if (EMU_ERIF_SCIF_MASK == (EMU0->ERIF & EMU_ERIF_SCIF_MASK))
      {
        RamEcc_Detail.RamEccErrorMode = ECCTST_RAM_NON_CORRECTABLE_ERROR;
        RamEcc_Status.TestStatus = RAMECC_COMPLETED;
        RamEcc_Detail.RamEccErrorAddress = EMU0->ERINFO->ADDR;
      }
      else
      {
        /*do nothing*/
      }
      EMU0->ERIF = 0x00010001U; /*< clear the EMU flag*/
    }
  }
  if(0x00000000U == EMU0->EICHCR)
  {
    EMU0->EICHCR = 0x00000001U;
  }
  return ret;
}
/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_GetTestResult
 * Description   : Service for get the test result
 *
 *END**************************************************************************/
RamEcc_ResultStatusType EccTst_Lld_Ram_GetTestResult(void)
{
  RamEcc_ResultStatusType RamEcc_ResultStatus = RAMECC_NOT_TESTED;
  if (RamEcc_Status.TestStatus == RAMECC_COMPLETED)
  {
    if (EMU0->ERINFO->ADDR == RamEcc_ConfigPtr->InjectAddress)
    {
      RamEcc_ResultStatus = RAMECC_OK;
    }
    else if (0x00000000u == EMU0->ERINFO->ADDR)
    {
      RamEcc_ResultStatus = RAMECC_NOT_TESTED;
    }
    else
    {
      RamEcc_ResultStatus = RAMECC_NOT_OK;
    }
  }
  return RamEcc_ResultStatus;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_GetErrorDetail
 * Description   : Service for get the error detail
 *
 *END**************************************************************************/
void EccTst_Lld_Ram_GetErrorDetail(RamEcc_ResultDetailType *ErrorDetailsPtr)
{
  DEV_ASSERT(ErrorDetailsPtr != NULL);

  *ErrorDetailsPtr = RamEcc_Detail;
}

/*FUNCTION**********************************************************************
 *
 * Function Name : EccTst_Lld_Ram_DeInit
 * Description   : Service for deinit the flash ecc test
 *
 *END**************************************************************************/
bool EccTst_Lld_Ram_DeInit(void)
{
  RamEcc_Status.TestStatus = RAMECC_UNINIT;
  bool ret = true;
  RamEcc_Detail.RamEccErrorMode = ECCTST_RAM_NO_ERROR;
  RamEcc_Detail.RamEccErrorAddress = 0x00000000u;
  EMU0->EIGCR = 0x00000000U; /*< disable the EMU global control*/
  if (RamEcc_ConfigPtr->ErrIntcEnable == true)
  {
    INT_SYS_DisableIRQ(EMU0_IRQn);
  }
  else
  {
    /*do nothing*/
  }
  RamEcc_ConfigPtr = NULL;
  return ret;
}

/**
 * @brief EFM ECC error interrupt handler
 *
 */
/* MR12 RULE 8.4 VIOLATION: The EFM_Ecc_IRQHandler is a interrupt service function, it's not necessary
 * to be declareation.
 */
void EMU_Ecc_IRQHandler(void) /*PRQA S 3408*/
{
  /*< clear the EMU flag*/
  EccTst_Lld_Ram_EccErrIrqProcess();
}


#ifdef __cplusplus
}
#endif

/** @} */
