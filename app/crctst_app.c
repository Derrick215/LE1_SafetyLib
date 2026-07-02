/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file crctst_app.c
 * @brief CRC Test application module implementation
 */

#include "crctst_app.h"
#include "interrupt_manager.h"

uint8_t CrcTst_BgndComplete = 0;
uint8_t CrcTst_BgndTimeOut = 0;

void TestCRC_Complete(void)
{
    CrcTst_BgndComplete = 1;
}

void Mcal_TestCrc(void)
{
    CrcTst_ResultType CrcTstCase_Result;

    /* Disable pTMR0 interrupt to prevent FLS test from corrupting CRC hardware
     * during CRC calculations. Both CrcTst and FlsTst share the same CRC
     * peripheral, and FlsTst's timer ISR uses CRC_DRV APIs which bypass
     * CrcTst's internal CrcTst_CrcHardIsBusy mutex flag. */
    INT_SYS_DisableIRQ(pTMR0_IRQn);

    /* Get CRC Signature */
    (void) CrcTst_GetRegisterSigture();
    /* Run atomic test case under foreground mode */
    CrcTst_FgndMain();
    CrcTstCase_Result = CrcTst_GetFgndResult();
    if (CrcTstCase_Result != CRCTST_E_OKAY)
    {
        while(1);
    }
    /* Run atomic test case under error injection mode */
    CrcTst_InjectionMain();
    CrcTstCase_Result = CrcTst_GetFgndResult();
    if (CrcTstCase_Result == CRCTST_E_OKAY)
    {
        while(1);
    }
    /* Run atomic test case under background mode */
    CrcTst_BgndComplete = 0;
    CrcTst_BgndTimeOut = 0;
    while(1)
    {
        CrcTst_MainFunction();
        CrcTst_BgndTimeOut++;
        if ((CrcTst_BgndComplete == 1)||(CrcTst_BgndTimeOut > 251))
        {
            break;
        }
    }
    CrcTstCase_Result = CrcTst_GetBgndResult();
    if (CrcTstCase_Result == CRCTST_E_NOT_OK)
    {
        while(1);
    }

    /* Re-enable pTMR0 interrupt after CRC operations complete. */
    INT_SYS_EnableIRQ(pTMR0_IRQn);
}
