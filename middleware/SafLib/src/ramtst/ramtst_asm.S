
/*
 *  Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 *  All rights reserved.
 * 
 *  YUNTU Confidential. This software is owned or controlled by YUNTU and may only be
 *  used strictly in accordance with the applicable license terms. By expressly
 *  accepting such terms or by downloading, installing, activating and/or otherwise
 *  using the software, you are agreeing that you have read, and that you agree to
 *  comply with and are bound by, such license terms. If you do not agree to be
 *  bound by the applicable license terms, then you may not retain, install,
 *  activate or otherwise use the software. The production use license in
 *  Section 2.3 is expressly granted for this software.
 * 
 * @file ramtst.S
 * @brief 
 * 
 */
#include "ramtst_config_defines.h"

   RAMTST_EXTERN RAMTST_LIB_ADDR
   RAMTST_SECTION_EXEC(text)
   RAMTST_EXPORT RamTst_Main
   RAMTST_TYPE(RamTst_Main, function)
RamTst_Main:
#define PATTERN_1 0x55AA55AA
#define PATTERN_2 0xAA55AA55

	ldr r3,=RAMTST_START_ADDRESS
	ldr r2,=RAM_END_ADDRESS
	ldr r4,=PATTERN_1
	ldr r5,=PATTERN_2
	ldr r7,=0	/* error counter */

LOOP:
	str r4,[r3]	/* write PATTERN_1 to RAM */
	ldr r6,[r3]	/* read the data back */
	cmp r4,r6	/* compare data */
	beq DATA_OK_1

	beq ERROR

DATA_OK_1:
	str r5,[r3]	/* write PATTERN_2 to RAM */
#if (INJECTION_ERROR_ENABLE == 1U)
   ldr r6,=INJECTION_ERROR_ADDRESS
   cmp r3,r6
   beq CLR_ADDRESS
CLR_ADDRESS_DONE:
#endif
	ldr r6,[r3]	/* read the data back */
	cmp r5,r6	/* compare data */
	beq DATA_OK_2

	b ERROR

DATA_OK_2:
   RAMTST_ADDS r7,#1	/* Count N bytes */
	ldr r6,=0	/* clear RAM after test to '0' */
	str r6,[r3]
	RAMTST_ADDS r3,#0x4	/* increment address */
	cmp r3,r2
	bls LOOP	/* repeat for whole RAM */

   b NO_ERROR
#if (INJECTION_ERROR_ENABLE == 1U)
CLR_ADDRESS:
   ldr r6,=0
   str r6,[r3]  /* write 0 to RAM */
   b CLR_ADDRESS_DONE
#endif
ERROR:
	/* test did not pass, do something here */
	/* ERROR address in bss.ramtst_region_start
       ERROR flag
    */
   ldr r6,=RAMTST_NOT_OK 
   ldr r3,=RAMTST_LIB_ADDR
   RAMTST_ADDS r3,#0x4
   str r6,[r3]	/* write 2(NotOK_flag) to RAM */  
   ldr r3,=RAMTST_LIB_ADDR   
   RAMTST_LSLS r6,r7,#2
   ldr r4,=RAMTST_START_ADDRESS
   RAMTST_ADDS r6,r6,r4
   str r6,[r3]	/* write ERROR address to RAM */
   b TEST_END

NO_ERROR:
   ldr r6,=RAMTST_OK
   ldr r3,=RAMTST_LIB_ADDR  
   RAMTST_ADDS r3,#0x4
   str r6,[r3]	/* write 1(test_ok) to RAM */
TEST_END:
   BX LR
	/* RAM self-test end */
   RAMTST_FILE_END
