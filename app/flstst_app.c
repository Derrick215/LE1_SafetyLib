/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file flstst_app.c
 * @brief Flash Safety Test application module implementation
 */

#include "flstst_app.h"

/*==================================================================================================
 *                                       LOCAL MACROS
==================================================================================================*/
#define FLSTST_SIGNATURE_ADDR       0x10000000U
#define FLSTST_TEST_START_ADDR      0x00001000U
#define FLSTST_BGND_BLOCK_NUM       2U
#define FLSTST_FGND_BLOCK_NUM       1U
#define FLSTST_TEST_BLOCK_LENGTH    512U

/*==================================================================================================
 *                                      GLOBAL VARIABLES
==================================================================================================*/
uint32_t FlsTst_FgndErrCnt = 0;
uint32_t FlsTst_BgndErrCnt = 0;
uint32_t FlsTst_InjectErrCnt = 0;
uint32_t FlsTst_BgndCount = 0;
bool FlsTst_BgndTaskFlag = false;
uint32_t FlsTst_TimerCnt = 0;

bool FlsTst_DemoAbortEn = false;
bool FlsTst_DemoSuspendEn = false;
bool FlsTst_DemoResumeEn = false;
uint32_t FlsTst_InjectSignature = 0;
FlsTst_ErrorDetailsType FlsTst_DemoErrorDetails;

uint32_t FlsTst_DemoBlockCrc32 = 0;
uint32_t FlsTst_DemoBlockCrc16 = 0;
uint32_t FlsTst_DemoInjectCrc32 = 0;
bool FlsTst_WriteSignatureMenu = false;

/*==================================================================================================
 *                                       LOCAL FUNCTIONS
==================================================================================================*/

#if (FLSTST_BGND_TEST_ENABLE == true)
void FlsTst_BgndCallback(void)
{
    FlsTst_TestResultBgndType TempResultBgnd;
    FlsTst_TestSignatureBgndType TempSignatureBgnd;

    FlsTst_BgndCount++;
    TempResultBgnd = FlsTst_GetTestResultBgnd();
    TempSignatureBgnd = FlsTst_GetTestSignatureBgnd();
    if ((TempResultBgnd.BgndTestResult == FLSTST_RESULT_NOT_OK) || \
            (TempResultBgnd.BgndTestIntervalId != TempSignatureBgnd.BgndTestIntervalId))
    {
        FlsTst_BgndErrCnt++;
        FlsTst_DemoErrorDetails = FlsTst_GetErrorDetails();
    }
}
#endif

#if (FLSTST_FGND_TEST_ENABLE == true)
static void FlsTst_FgndTest(FlsTst_BlockIdFgndType FgndTestBlockId)
{
    FlsTst_TestResultFgndType TempResultFgnd = FLSTST_NOT_TESTED;
    FlsTst_TestSignatureFgndType TempSignatureFgnd;

    FlsTst_StartFgnd(FgndTestBlockId);
    TempResultFgnd = FlsTst_GetTestResultFgnd();
    TempSignatureFgnd = FlsTst_GetTestSignatureFgnd();
    if ((TempSignatureFgnd.FgndTestBlockId != FgndTestBlockId) || \
            (TempResultFgnd != FLSTST_OK))
    {
        ++FlsTst_FgndErrCnt;
        FlsTst_DemoErrorDetails = FlsTst_GetErrorDetails();
    }
    ++FlsTst_TimerCnt;
}
#endif

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/

void FlsTst_TimerIsr(void)
{
    static uint8_t TestFgndTestBlockId = 0;

    /* FlsTst foreground test */
#if (FLSTST_FGND_TEST_ENABLE == true)
    FlsTst_FgndTest(TestFgndTestBlockId);
#endif
    ++TestFgndTestBlockId;
    if (TestFgndTestBlockId >= FLSTST_FGND_BLOCK_NUM)
    {
        TestFgndTestBlockId = 0;
    }
    FlsTst_BgndTaskFlag = true;
}

void FlsTst_RunInjectTest(void)
{
#if (FLSTST_INJECT_TEST_API == true)
    FlsTst_TestResultType TempResult = FLSTST_RESULT_NOT_TESTED;

    FlsTst_StartInject();
    TempResult = FlsTst_GetTestResultInject();
    if (TempResult != FLSTST_RESULT_OK)
    {
        ++FlsTst_InjectErrCnt;
        FlsTst_InjectSignature = FlsTst_GetTestSignatureInject();
    }
#endif
}

void FlsTst_ProcessBgnd(void)
{
    if (FlsTst_BgndTaskFlag == true)
    {
#if (FLSTST_BGND_TEST_ENABLE == true)
        FlsTst_MainFunction();
#endif
        FlsTst_BgndTaskFlag = false;
    }

    if (FlsTst_DemoAbortEn == true)
    {
        FlsTst_Abort();
        FlsTst_DemoAbortEn = false;
    }

    if (FlsTst_DemoSuspendEn == true)
    {
        FlsTst_Suspend();
        FlsTst_DemoSuspendEn = false;
    }

    if (FlsTst_DemoResumeEn == true)
    {
        FlsTst_Resume();
        FlsTst_DemoResumeEn = false;
    }
}

void FlsTst_WriteSignature(void)
{
    if (FlsTst_WriteSignatureMenu == true)
    {
        /* Calculate the CRC32 result */
        CRC_DRV_Configure(0, &crc32_config);
        CRC_DRV_WriteData32(0, (const uint32_t *)FLSTST_TEST_START_ADDR, FLSTST_TEST_BLOCK_LENGTH / 4);
        FlsTst_DemoBlockCrc32 = CRC_DRV_GetCrcResult(0);
#if (FLSTST_INJECT_TEST_API == true)
        FlsTst_DemoInjectCrc32 = CRC_DRV_GetCrc32(0, FlsTst_Config.InjectBlkConfig->InjectValue, true, FlsTst_DemoBlockCrc32);
#endif

        /* Calculate the CRC16 result */
        CRC_DRV_Configure(0, &crc16_config);
        CRC_DRV_WriteData16(0, (const uint16_t *)FLSTST_TEST_START_ADDR, FLSTST_TEST_BLOCK_LENGTH / 2);
        FlsTst_DemoBlockCrc16 = CRC_DRV_GetCrcResult(0);

        /* Write the signature to flash */
        FLASH_DRV_Init(0, &flash_config0, &flash_config0_State);
        FLASH_DRV_EraseSector(0, FLSTST_SIGNATURE_ADDR, 0x200);
        FLASH_DRV_Program(0, FLSTST_SIGNATURE_ADDR, 4, (uint8_t *)&FlsTst_DemoBlockCrc32);
        FLASH_DRV_Program(0, FLSTST_SIGNATURE_ADDR + 4, 4, (uint8_t *)&FlsTst_DemoBlockCrc16);
        FLASH_DRV_Program(0, FLSTST_SIGNATURE_ADDR + 8, 4, (uint8_t *)&FlsTst_DemoBlockCrc32);
        FLASH_DRV_Program(0, FLSTST_SIGNATURE_ADDR + 12, 4, (uint8_t *)&FlsTst_DemoInjectCrc32);
        FlsTst_WriteSignatureMenu = false;
    }
}

void FlsTst_InitTimer(void)
{
    pTMR_DRV_InitChannel(pTMR0_INST, pTMR0_CH0, &ptmr_channel_0);
    INT_SYS_InstallHandler(pTMR0_IRQn, ptmr0_interrupt_isr, NULL);
    pTMR_DRV_StartTimerChannels(pTMR0_INST, pTMR0_CH0);
}
