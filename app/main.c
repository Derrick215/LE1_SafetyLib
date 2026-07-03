/* USER CODE BEGIN Header */
/* you can remove the copyright */
/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file main.c
 * @brief 
 * 
 */

/* USER CODE END Header */
#include "sdk_project_config.h"
/* Includes ------------------------------------------------------------------*/
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
uint32_t TickCnt = 0U;
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
status_t status = STATUS_SUCCESS;
/* USER CODE END PV */

/* Private function declare --------------------------------------------------*/
/* USER CODE BEGIN PFDC */
/* USER CODE END PFDC */
static void Board_Init(void);

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void ptmr0_interrupt_isr(void)
{
    FlsTst_TimerIsr();
    pTMR0->CH[0].TFR = pTMR_CH_TFR_TIF_MASK;
}

void Safety_Init(void)
{
    /* Initialize stack overflow detection. */
    StkTst_Init(NULL);
    /* Initialize clock test. */
    ClkTst_Init(NULL);
    /* Initialize CRC test. */
    CrcTst_Init(NULL);
    /* Initialize ECC test. */
    // EccTst_Init(NULL);
    /* Initialize Flash test. */
    FlsTst_Init(NULL);
}
/* USER CODE END 0 */


/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{
    /* USER CODE BEGIN 1 */
    /* Run RAM test on power-on reset (destroys and restores all RAM). */
    RamTst_RunStartupTest();

    Safety_Init();
    /* Run clock test. */
    ClkTst_RunTest();
    /* USER CODE END 1 */ 
    Board_Init();
    /* USER CODE BEGIN 2 */
    
    
    /* Run ECC test. */
    // EccTst_RunTest();

    /* Inject stack fault and verify detection. */
    DEV_ASSERT(StkTst_InjectFault() == true);
    StkTst_MainFunction();
    DEV_ASSERT(StkTst_GetResult() == STKTST_RESULT_OK);

    /* Run FLS inject test. */
    FlsTst_WriteSignature();
    FlsTst_RunInjectTest();

    /* Init timer for FLS foreground test. */
    FlsTst_InitTimer();

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */
        /* USER CODE BEGIN 3 */
        TickCnt++;
        /* Periodically run stack overflow monitoring. */
        if (0U == (TickCnt % 100U))
        {
            StkTst_MainFunction();
            DEV_ASSERT(StkTst_GetResult() == STKTST_RESULT_OK);
            GPIOD -> PTOR = 1 << 0;
        }
        /* Run CRC background test. */
        Mcal_TestCrc();

        /* FLS background test processing. */
        FlsTst_ProcessBgnd();

    }
    /* USER CODE END 3 */
}

static void Board_Init(void)
{
    CLOCK_SYS_Init(g_clockManConfigsArr,CLOCK_MANAGER_CONFIG_CNT,g_clockManCallbacksArr,CLOCK_MANAGER_CALLBACK_CNT);
    CLOCK_SYS_UpdateConfiguration(CLOCK_MANAGER_ACTIVE_INDEX,CLOCK_MANAGER_POLICY_AGREEMENT);
    CRC_DRV_Init(0,&crc_config0);
    pTMR_DRV_Init(0,&PTMR_Config);
    PINS_DRV_Init(NUM_OF_CONFIGURED_PINS0,g_pin_mux_InitConfigArr0);
    INT_SYS_ConfigInit();
}

/* USER CODE BEGIN 4 */
/* USER CODE END 4 */
