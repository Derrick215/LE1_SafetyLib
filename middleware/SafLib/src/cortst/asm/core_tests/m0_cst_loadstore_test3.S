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
*
* 1) Tests Load Store Unit
* 2) Tests the following decoder
*   - 16-bit load-store-multiple format 1
*   - 16-bit load-store-multiple format 2
*
* Test details:
* -------------
* Tests the Load Store Unit by loading and storing 8 different data patterns 
* to 2 different memory locations. 
* 
* Covers STM LDM instructions decoding as well as logic processing its '<Rn>' 
* and '<register_list>' fields, as well as write-back Rn.
*
* Covers PUSH, POP instructions as well as logic processing its 
* '<register_list>' fields.
*
* Note: Pushing LR to stack and popping PC from stack is tested indirectly at 
*       the beginning/end of each atomic test.
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_loadstore_test3

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_EXTERN CST_RAM_TARGET0
    CST_EXTERN CST_RAM_TARGET1

    CST_EXTERN VAL6
    CST_EXTERN VAL7
    CST_EXTERN VAL8
    CST_EXTERN VAL9

    CST_SET(PRESIGNATURE, 0xD56B91A4)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_loadstore_test3" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_loadstore_test3, function)
m0_cst_loadstore_test3:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    /* Store R8,R9,R10 to stack */
    MOV     R0,R8
    MOV     R1,R9
    MOV     R2,R10
    PUSH    {R0,R1,R2}
    
    LDR     R5,=PRESIGNATURE
    
    /* Store R5 to stack - R5 will be used for testing purposes */
    PUSH    {R5}
    
    /* Store CST_RAM_TARGET0 address to R8 and clear this memory area */
    LDR     R7,=CST_RAM_TARGET0
    MOV     R8,R7   
    BL      m0_cst_loadstore_test3_clear_target_memory
    /* Store CST_RAM_TARGET0 address to R9 and clear this memory area */
    LDR     R7,=CST_RAM_TARGET1
    MOV     R9,R7
    BL      m0_cst_loadstore_test3_clear_target_memory
    /* Store current SP */
    MOV     R10,SP
    
    /*------------------------------------------------------------------------*/
    /* Test - start                                                           */
    /*------------------------------------------------------------------------*/
    /* Prepare data to be Stored or Loaded */
    LDR     R0,=VAL6
    MVN_S   R2,R0
    LDR     R4,=VAL7
    MVN_S   R6,R4
    
    /*------------------------------------------------------------------------*/
    /*   Test STM/LDM  - CST_RAM_TARGET0                                     */
    /*------------------------------------------------------------------------*/
    MOV     R5,R8
    
    /* Store data - R5 not listed in registers */   
    STMIA   R5!,{R0,R2,R4,R6}   /* Decoder: Rn=0b101 reg_list=0b01010101 */
    DSB     /* !! Ensure data is stored in memory !! */
    
    /* We need to check the address in R5 was incremented */
    SUB_S   R5,#16
    CMP     R5,R8
    BNE     m0_cst_loadstore_test3_err1
    /* We need to check that only 4 registers were stored */
    LDR     R1,[R5,#16]
    CMP     R1,#0
    BNE     m0_cst_loadstore_test3_err1
    
    /* Load data - R5 listed in registers */ 
    LDMIA   R5,{R1,R3,R5,R7}    /* Decoder: Rn=0b101 reg_list=0b10101010 */
    
    /* We need to check data */
    EOR_S   R0,R1
    BNE     m0_cst_loadstore_test3_err1
    EOR_S   R2,R3
    BNE     m0_cst_loadstore_test3_err1
    EOR_S   R4,R5
    BNE     m0_cst_loadstore_test3_err1
    EOR_S   R6,R7
    BNE     m0_cst_loadstore_test3_err1
    
    
    /*------------------------------------------------------------------------*/
    /*   Test STM/LDM  - CST_RAM_TARGET1                                     */
    /*------------------------------------------------------------------------*/
    MOV     R4,R9
    
    /* Store data - R4 not listed in registers */
    STMIA   R4!,{R1,R3,R7}   /* Decoder: Rn=0b100 reg_list=0b10001010 */
    DSB     /* !! Ensure data is stored in memory !! */
    
    /* We need to check the address in R4 was incremented */
    SUB_S   R4,#12
    CMP     R4,R9
    BNE     m0_cst_loadstore_test3_err1
    
    /* Load data - R4 not listed in registers */
    LDMIA   R4!,{R0,R2,R6}   /* Decoder: Rn=0b100 reg_list=0b01000101 */
    
    /* We need to check the address in R4 was incremented */
    SUB_S   R4,#12
    CMP     R4,R9
    BNE     m0_cst_loadstore_test3_err1
    
    /* We need to check data */
    CMP     R1,R0
    BNE     m0_cst_loadstore_test3_err1
    CMP     R3,R2
    BNE     m0_cst_loadstore_test3_err1
    CMP     R7,R6
    BNE     m0_cst_loadstore_test3_err1
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_loadstore_test3_cont1
m0_cst_loadstore_test3_err1:    
    B       m0_cst_loadstore_test3_failed
    
m0_cst_loadstore_test3_cont1:  
    /*------------------------------------------------------------------------*/
    /* Test - continue with new data                                          */
    /*------------------------------------------------------------------------*/
    /* Prepare data to be Stored or Loaded */
    LDR     R0,=VAL8
    MVN_S   R1,R0
    LDR     R4,=VAL9
    MVN_S   R5,R4
    
    /*------------------------------------------------------------------------*/
    /*   Test STM/LDM  - CST_RAM_TARGET0                                     */
    /*------------------------------------------------------------------------*/
    MOV     R2,R8
    
    /* Store data - R2 not listed in registers */ 
    STMIA   R2!,{R0,R1,R4,R5}   /* Decoder: Rn=0b010 reg_list=0b00110011 */
    DSB     /* !! Ensure data is stored in memory !! */
    
    /* We need to check the address in R2 was incremented */
    SUB_S   R2,#16
    CMP     R2,R8
    BNE     m0_cst_loadstore_test3_failed
    /* We need to check that only 4 registers were stored */
    LDR     R3,[R2,#16]
    CMP     R3,#0
    BNE     m0_cst_loadstore_test3_failed
    
    /* Load data - R2 listed in registers */
    LDMIA   R2,{R2,R3,R6,R7}    /* Decoder: Rn=0b010 reg_list=0b11001100 */
    
    /* We need to check data */
    EOR_S   R0,R2
    BNE     m0_cst_loadstore_test3_failed
    EOR_S   R1,R3
    BNE     m0_cst_loadstore_test3_failed
    EOR_S   R4,R6
    BNE     m0_cst_loadstore_test3_failed
    EOR_S   R5,R7
    BNE     m0_cst_loadstore_test3_failed
    
    /*------------------------------------------------------------------------*/
    /*   Test STM/LDM  - CST_RAM_TARGET1                                     */
    /*------------------------------------------------------------------------*/
    MOV     R3,R9
    
    /* Store data - R3 not listed in registers */
    STMIA   R3!,{R2,R6,R7}   /* Decoder: Rn=0b011 reg_list=0b11000100 */
    DSB     /* !! Ensure data is stored in memory !! */
    
    /* We need to check the address in R3 was incremented */
    SUB_S   R3,#12
    CMP     R3,R9
    BNE     m0_cst_loadstore_test3_failed
    
    /* Load data - R3 not listed in registers */
    LDMIA   R3!,{R0,R4,R5}   /* Decoder: Rn=0b011 reg_list=0b00110001 */
    
    /* We need to check the address in R3 was incremented */
    SUB_S   R3,#12
    CMP     R3,R9
    BNE     m0_cst_loadstore_test3_failed
    
    /* We need to check data */
    CMP     R0,R2
    BNE     m0_cst_loadstore_test3_failed
    CMP     R4,R6
    BNE     m0_cst_loadstore_test3_failed
    CMP     R5,R7
    BNE     m0_cst_loadstore_test3_failed
    
    /*------------------------------------------------------------------------*/
    /*   Test PUSH/POP                                                        */
    /*------------------------------------------------------------------------*/
    PUSH    {R2,R4,R5}      /* Decoder: reg_list=0b00110100 */
    PUSH    {R1}            /* Decoder: reg_list=0b00000010 */
    POP     {R0,R3,R5,R6}   /* Decoder: reg_list=0b01101001 */
    PUSH    {R0-R7}         /* Decoder: reg_list=0b11111111 */
    
    /* We need to check SP */
    MOV     R0,R10
    SUB_S   R0,#32
    CMP     SP,R0
    BNE     m0_cst_loadstore_test3_failed
    
    POP     {R0}            /* Decoder: reg_list=0b00000001 */
    EOR_S   R1,R0
    BNE     m0_cst_loadstore_test3_failed
    POP     {R0-R3}         /* Decoder: reg_list=0b00001111 */
    POP     {R4-R7}         /* Decoder: reg_list=0b11110000 */     
    
    /* R7 shall contain PRESIGNATURE otherwise something is wrong !! */
    PUSH    {R7}    /* Store PRESIGNATURE back to the stack !! */
    
    /* We need to check SP is correct */
    CMP     SP,R10
    BNE     m0_cst_loadstore_test3_failed
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
    /* We need to restore R5 which contains PRESIGNATURE. */
    POP     {R5} 
 m0_cst_loadstore_test3_end:
    /* We need to restore R8, R9 registers */
    POP     {R0,R1,R2}
    MOV     R8,R0
    MOV     R9,R1
    MOV     R10,R2
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5

    /*------------------------------------------------------------------------*/
    /* Test - error                                                           */
    /*------------------------------------------------------------------------*/
m0_cst_loadstore_test3_failed:
    MOV     SP,R10
    /* Test failed - we need to destroy PRESIGNATURE in R5 */
    POP     {R5}
    MVN_S   R5,R5
    B       m0_cst_loadstore_test3_end

        
m0_cst_loadstore_test3_clear_target_memory:    
    MOV_S   R1,#0
    STR     R1,[R7,#0]
    STR     R1,[R7,#4]
    STR     R1,[R7,#8]
    STR     R1,[R7,#12]
    STR     R1,[R7,#16]
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
