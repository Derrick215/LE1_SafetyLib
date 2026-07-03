/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file wdgtst_app.c
 * @brief Watchdog Test application module implementation
 */

#include "wdgtst_app.h"
#include "device_registers.h"
#include "devassert.h"
#include "interrupt_manager.h"

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/

void WdgTst_RunTest(void)
{
    /* Check if the WDG test has already been executed.
     * After POR, the result is WDGTST_RESULT_NOT_TESTED.
     * After a WDG reset caused by the test, the result persists and is WDGTST_RESULT_OK. */
    if (WDGTST_RESULT_NOT_TESTED == WdgTst_GetResult())
    {
        /* First boot after POR: clear the POR reset flag so subsequent
         * resets are correctly identified as WDG resets. */
        RCU->RSSR = RCU_RSSR_POR_BOR_MASK;

        /* Initialize the WDG test module */
        WdgTst_Init(NULL);

        /* Install the WDG test ISR handler on the WDG interrupt line */
        INT_SYS_InstallHandler(WDG0_IRQn, WdgTst_Isr, NULL);

        /* Start the WDG test. This will trigger a watchdog reset.
         * Execution does not proceed past this point on the first boot. */
        DEV_ASSERT(true == WdgTst_Start());

        /* After WDG reset, verify the test result */
        DEV_ASSERT(WDGTST_RESULT_OK == WdgTst_GetResult());
    }
    else
    {
        /* Subsequent boot (after WDG reset or other non-POR reset):
         * the test was already executed, just verify it passed. */
        DEV_ASSERT(WDGTST_RESULT_OK == WdgTst_GetResult());
    }
}
