/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file ramtst_app.c
 * @brief RAM Test application module implementation
 */

#include "ramtst_app.h"
#include "device_registers.h"

/*==================================================================================================
 *                                       GLOBAL FUNCTIONS
==================================================================================================*/

void RamTst_RunStartupTest(void)
{
    /* Only run RAM test on power-on reset (POR).
     * The RAM test destroys all RAM content, so it must be performed before
     * any C runtime initialization that relies on RAM (data/bss/stack).
     * After the test completes, RAM must be fully re-initialized. */
    if (RCU->RSSR & RCU_RSSR_POR_BOR_MASK)
    {
        /* Clear the POR flag */
        RCU->RSSR = RCU_RSSR_POR_BOR_MASK;

        /* Execute the RAM March test (written in assembly, runs from ROM).
         * This writes test patterns across the entire SRAM range and
         * verifies read-back correctness. */
        RamTst_Main();

        /* RAM test has destroyed all RAM content. Restore:
         * - Initialized data sections (.data, .code_ram) from ROM
         * - Clear BSS sections to zero
         * - Copy interrupt vector table from ROM to RAM
         * - Re-initialize POR-only RAM regions */
        RamInit1();
        VectorTableCopy();
        RamInit2();
    }

    /* Retrieve and verify the RAM test result.
     * Result is stored in a dedicated .bss.ramtst section that survives
     * the RamInit1/RamInit2 re-initialization cycle. */
    volatile RamTst_ResultType RamTstResult;
    RamTstResult = RamTst_GetResult();

    if (RamTstResult.TestStatus == RAMTST_NOT_OK)
    {
        /* RAM test detected a fault - halt for safety.
         * RamTstResult.ErrorAddress contains the first failing address. */
        while (1)
        {}
    }

    /* Suppress unused variable warning when optimized */
    (void)RamTstResult;
}
