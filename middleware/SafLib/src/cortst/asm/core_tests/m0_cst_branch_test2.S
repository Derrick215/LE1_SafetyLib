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

/******************************************************************************
* Test summary:
* -------------
* This test covers BL, BX, BLX branches as well as their decoding. Additionaly 
* it tests instruction fetching.
*
* Test details:
* ------------- 
* Short forward/backward branches inside the "text" section
* Long branches forward/backward branches between "text" and
* "cortst_ram_test_code" sections.
*
* Covers decoding of BL (32bit) instruction.
* Covers decoding of BX, BLX instructions.
* Covers decoding of ISB instruction.
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_branch_test2
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_EXTERN CST_RAM_TEST_CODE
    
    /* Local defines */
    CST_SET(PRESIGNATURE, 0xC707F925) 
    
    CST_SET(OPCODE0,   0x6022BF00)
    CST_SET(OPCODE1,   0x46AF41C8)   
    CST_SET(OPCODE2,   0x47C04738)
    CST_SET(OPCODE3,   0xDEFFE7FE)
    CST_SET(OPCODE4,   0x4730BF00)
    CST_SET(OPCODE_ISB,0x8F6FF3BF)
    CST_SET(OPCODE_UDF,0xDEFFDEFF)

    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    CST_THUMB   
    
    /*------------------------------------------------------------------------*/
    /* This is TEST LABEL to test forward branches                            */
    /*------------------------------------------------------------------------*/
    CST_TYPE(m0_cst_branch_test2_testlabel2_link, label)
    CST_TYPE(m0_cst_branch_test2_testlabel2, label)
m0_cst_branch_test2_testlabel2_link:
    ADD_S   R0,#0x80    /* Update signature !! */
    BX      LR
m0_cst_branch_test2_testlabel2:
    SUB_S   R0,#0x77    /* Update signature !! */
    MOV     PC,R6


    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_branch_test2" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_TYPE(m0_cst_branch_test2, function)
m0_cst_branch_test2:
    
    MOV     R0,R8
    MOV     R1,R10
    MOV     R2,R11
    MOV     R3,R12
    
    PUSH    {R0-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/      
    LDR     R0,=PRESIGNATURE
    
    /* Store PRIMASK to R11 */
    MRS     R11,PRIMASK
    
    MOV_S   R1,#1   /* Used to hold bit0 value */
    /***************************************************************************
    * Branch instructions: 
    *   - BL Branch with Link (immediate)
    *  
    * Note: 
    * For decoder purposes, encoding of #imm10, #imm11 we will test both 
    * forward/backward branches to have almost inverted addresses.
    ***************************************************************************/
    LDR     R3,=m0_cst_branch_test2_lr_val1
    ORR_S   R3,R1   /* Ensure bit0 is set !! */
    BL      m0_cst_branch_test2_testlabel1_link    /* -> branch link fwd */
    CST_TYPE(m0_cst_branch_test2_lr_val1, label)
m0_cst_branch_test2_lr_val1:
    ADD_S   R0,#0xEE    /* Update signature !! */
    
    LDR     R3,=m0_cst_branch_test2_lr_val2
    ORR_S   R3,R1   /* Ensure bit0 is set !! */
    BL      m0_cst_branch_test2_testlabel2_link    /* -> branch link back */
    CST_TYPE(m0_cst_branch_test2_lr_val2, label)
m0_cst_branch_test2_lr_val2:
    CST_THUMB
    SUB_S   R0,#0x55   /* Update signature !! */

    
    /***************************************************************************
    * Branch instruction: 
    *   - BX, BLX - Interworking branches
    *
    ***************************************************************************/
    /*------------------------------------------------------------------------
      Short branches inside the Program/code flash memory
      
      Branching inside the "text" section.    
      ------------------------------------------------------------------------*/
    LDR     R3,=m0_cst_branch_test2_testlabel1
    ORR_S   R3,R1   /* Ensure bit0 is set !! */
    LDR     R6,=m0_cst_branch_test2_cont1
    MOV     LR,R1
    /*------------------------------------------------------------------------*/
    BX      R3
    /*------------------------------------------------------------------------*/
    /* Check LR register was not updated */
m0_cst_branch_test2_cont1:    
    CMP     LR,R1   /* Verify LR is unchanged*/
    BNE     m0_cst_branch_test2_end
    
    
    LDR     R3,=m0_cst_branch_test2_testlabel1_link
    ORR_S   R3,R1   /* Ensure bit0 is set !! */
    MOV     R12,R3
    LDR     R3,=m0_cst_branch_test2_cont2
    /*------------------------------------------------------------------------*/
    BLX      R12
    /*------------------------------------------------------------------------*/
    /* Check LR register was correctly updated !! */  
m0_cst_branch_test2_cont2:  
    SUB_S   R0,#0x11
    ORR_S   R3,R1
    CMP     LR,R3
    BNE     m0_cst_branch_test2_end
    
    /*------------------------------------------------------------------------
      Long branches from Program/code flash memory to SRAM memory.
    
      The "cortst_ram_test_code" section located in SRAM memory will contain
      code which will be executed in case of branch is taken. 
      ------------------------------------------------------------------------*/
    LDR     R5,=m0_cst_branch_test2_cont3
    LDR     R4,=(CST_RAM_TEST_CODE + 4)
    BIC_S   R4,R1   /* Ensure bit0 is cleared !! */
    /* Prepare code to be executed from the "cortst_ram_test_code" section
        ROR     R0,R1 - updates signature 
        MOV     PC,R5 - returns back to address in R5 
    */   
    LDR     R2,=OPCODE1
    STR     R2,[R4,#0]    
    ORR_S   R4,R1   /* Ensure bit0 is set !! */
    MOV     LR,R1
    /*------------------------------------------------------------------------*/
    BX      R4             /* -> branch to "cortst_ram_test_code" address !! */
    /*------------------------------------------------------------------------*/
    /* Check LR register was not updated */
m0_cst_branch_test2_cont3:    
    CMP     LR,R1   /* Verify LR is unchanged*/
    BNE     m0_cst_branch_test2_end
         
    LDR     R5,=m0_cst_branch_test2_cont4
    MOV     R10,R4
    /*------------------------------------------------------------------------*/
    BLX     R10            /* -> branch to "cortst_ram_test_code" address !! */
    /*------------------------------------------------------------------------*/
    /* Check LR register was correctly updated !! */    
m0_cst_branch_test2_cont4:
    ORR_S   R5,R1   /* LR sets bit0 */
    CMP     LR,R5
    BNE     m0_cst_branch_test2_end
    
    
    /*------------------------------------------------------------------------
      Long branches from SRAM memory back to the Program/code flash memory 
    
      The "cortst_ram_test_code" section located in SRAM memory will be 
      loaded with the code which will contain branch BX, BLX instructions.
      ------------------------------------------------------------------------*/
    LDR     R7,=m0_cst_branch_test2_testlabel2
    ORR_S   R7,R1   /* Ensure bit0 is set !! */
    LDR     R6,=m0_cst_branch_test2_cont5
    /* Prepare code to be executed from the "cortst_ram_test_code" section
        BX      R7
        BLX     R8 
        ROR     R0,R1 - update signature 
        MOV     PC,R5 - return back to address in R5 
    */
    SUB_S   R4,#4
    BIC_S   R4,R1       /* Clear bit0 !! */
    LDR     R3,=OPCODE2
    STR     R3,[R4,#0]
    /*------------------------------------------------------------------------*/
    MOV     PC,R4          /* - Execute BX R7 from "cortst_ram_test_code" !! */
    /*------------------------------------------------------------------------*/
    /* Check LR register was not updated */      
 m0_cst_branch_test2_cont5:
    CMP     LR,R5
    BNE     m0_cst_branch_test2_end
    
    
    LDR     R7,=m0_cst_branch_test2_testlabel2_link
    LDR     R5,=m0_cst_branch_test2_cont6
    ORR_S   R7,R1
    MOV     R8,R7
    ADD_S   R4,#2   /* Add to R4 address of BX  R8 instruction */
    /* Prepare expected LR value */
    ADD_S   R3,R4,#2
    /*------------------------------------------------------------------------*/
    MOV     PC,R4         /* - Execute BLX R8 from "cortst_ram_test_code" !! */
    /*------------------------------------------------------------------------*/
    /* Check LR register was correctly updated !! */
m0_cst_branch_test2_cont6:
    ORR_S   R3,R1
    CMP     LR,R3
    BNE     m0_cst_branch_test2_end
    
    /*------------------------------------------------------------------------*/
    /*  Self-Modifying code to test instructions fetching                     */
    /*                                                                        */
    /*  - 32Bit word fetching (e.g. two 16Bit instructions)                   */
    /*                                                                        */
    /*  INST1| INST1-fetch | INST1-exec |             |            |          */
    /*  INST2| INST2-fetch |            | INST2-exec  |            |          */
    /*  INST3|             |            | INST3-fetch | INST3-exec |          */
    /*  INST4|             |            | INST4-fetch |            |          */
    /*------------------------------------------------------------------------*/
    
    LDR     R5,=m0_cst_branch_test2_cont7
    SUB_S   R3,R4,#2    /* Add to R3 address of CST_RAM_TEST_CODE */
    ADD_S   R4,R4,#6    /* Add to R4 address of modified code ! */
    LDR     R6,=OPCODE0 /* NOP, STR R2,[R4,#0] */
    STR     R6,[R3,#0]
    LDR     R6,=OPCODE_ISB
    STR     R6,[R3,#4]
    LDR     R6,=OPCODE_UDF
    STR     R6,[R3,#8]
    MSR     PRIMASK,R1  /* Disables interrupts */
    /*------------------------------------------------------------------------*/
    MOV     PC,R3       /* - Start Self-modifying code !!                     */
    /*------------------------------------------------------------------------*/
    /* Case1: Test ISB instruction                                            */
    /*                                                                        */
    /*      NOP                                                               */
    /*  |---STR R2,[R4,#0]  R2 contains OPCODE1 !!                            */
    /*  |   ISB                                                               */
    /*  |-> UDF16        -> ROR R0,R1 (Updates signature)                     */
    /*  |-> UDF16        -> MOV PC,R5 (Branch back to the test code)          */
    /*------------------------------------------------------------------------*/
m0_cst_branch_test2_cont7:
    MSR     PRIMASK,R11 /* Restores PRIMASK register */ 
    LDR     R5,=m0_cst_branch_test2_cont8
    SUB_S   R4,R4,#4    /* Add to R4 address of modified code ! */
    STR     R6,[R3,#8]
    LDR     R6,=OPCODE3
    STR     R6,[R3,#4]
    MSR     PRIMASK,R1  /* Disables interrupts */
    /*------------------------------------------------------------------------*/
    MOV     PC,R3       /* - Start Self-modifying code !!                     */
    /*------------------------------------------------------------------------*/
    /* Case2a: Test that core correctly re-fetches modified instructions.     */
    /*                                                                        */
    /*      NOP                                                               */
    /*  |---STR R2,[R4,#0]  R2 contains OPCODE1 !!                            */
    /*  |-> B   .           -> ROR R0,R1 (Updates signature)                  */
    /*  |-> UDF16           -> MOV PC,R5 (Branch back to the test code)       */
    /*------------------------------------------------------------------------*/
m0_cst_branch_test2_cont8:
    MSR     PRIMASK,R11 /* Restores PRIMASK register */      
    LDR     R5,=m0_cst_branch_test2_end   
    LDR     R6,=OPCODE4
    STR     R6,[R3,#4]
    MOV_S   R6,R4       /* Add to R6 address for loop, see below !! */
    ORR_S   R6,R1
    MSR     PRIMASK,R1  /* Disables interrupts */
    /*------------------------------------------------------------------------*/
    MOV     PC,R3       /* - Start Self-modifying code !!                     */
    /*------------------------------------------------------------------------*/
    /* Case2b: Test that core correctly re-fetches modified instructions.     */
    /*                                                                        */
    /*      NOP                                                               */
    /*  |---STR R2,[R4,#0]  R2 contains OPCODE1 !!                            */
    /*  |-> NOP   <-|       -> ROR R0,R1 (Updates signature )                 */
    /*  |-> BX  R6 -        -> MOV PC,R5 (Branch back to the test code)       */
    /*------------------------------------------------------------------------*/
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_branch_test2_end:
    MSR     PRIMASK,R11 /* Restores PRIMASK register */  
    POP     {R1-R4}     /* Restore R8,R10,R11,R12 */
    MOV     R8,R1
    MOV     R10,R2
    MOV     R11,R3
    MOV     R12,R4
    
    /* Test result is returned in R0 */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5

    
    /*------------------------------------------------------------------------*/
    /* This is TEST LABEL to test forward branches                            */
    /*------------------------------------------------------------------------*/
    CST_TYPE(m0_cst_branch_test2_testlabel1_link, label)
    CST_TYPE(m0_cst_branch_test2_testlabel1, label)
m0_cst_branch_test2_testlabel1_link:
    ADD_S   R0,#0xCC    /* Update signature */
    BX      LR
m0_cst_branch_test2_testlabel1:
    SUB_S   R0,#0x33    /* Update signature */
    MOV     PC,R6
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
