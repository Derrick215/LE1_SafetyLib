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
* Tests Arithmetic Logic Unit (ALU)
*
* Test details:
* -------------
* - Test ALU shifter internal logic
* - Test ALU shift operations NZC flags handling
* - Test ASR, LSL, LSR, ROR instructions decoding
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_alu_test3

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN VAL1
    CST_EXTERN VAL6
    CST_EXTERN VAL7
    CST_EXTERN VAL8
    CST_EXTERN VAL9
    
    CST_SET(PRESIGNATURE, 0x8DFCD9DC)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_alu_test3" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_alu_test3, function)
m0_cst_alu_test3:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R0,=PRESIGNATURE
    
    
    /*------------------------------------------------------------------------*/
    /* Test - LSL, ASL, ASR, ROR (register)                                   */
    /*------------------------------------------------------------------------*/ 
    /* Note:
       - Checks all shift amounts {0-31}
       - Both 0,1 are shifted/rotated from every bit position 
     */
    LDR     R1,=VAL1    /* 0x55555555 */
    MVN_S   R2,R1       /* 0xAAAAAAAA */
    MOV_S   R6,R1
    MOV_S   R7,R2
    
    
    /*------------------------------------------------------------------------*/
    /* Test - LSL (register)                                                  */
    /*------------------------------------------------------------------------*/
    MOV_S   R3,#0
    LDR     R4,=VAL6
    
m0_cst_alu_test3_loop1:    /* Check <0,31> shift amounts */    
    
    MOV_S   R5,R6   /* 0x55555555 */
    MOV_S   R2,R7   /* 0xAAAAAAAA */
    
    LSL_S   R5,R3   /* Shift 0x55555555 */
    EOR_S   R0,R5   /* Update signature */
    LSL_S   R2,R3   /* Shift 0xAAAAAAAA */
    EOR_S   R0,R2   /* Update signature */
    LSL_S   R4,R3   /* Shift pseudo random value */
    EOR_S   R0,R4   /* Update signature !! */
    
    MOV_S   R4,R0   /* Prepare new pseudo random value */
    ADD_S   R3,#1
    CMP     R3,#32
    BNE     m0_cst_alu_test3_loop1
    

    /*------------------------------------------------------------------------*/
    /* Test - LSR (register)                                                  */
    /*------------------------------------------------------------------------*/ 
    MOV_S   R5,#0
    LDR     R2,=VAL7
    
m0_cst_alu_test3_loop2:    /* Check <0,31> shift amounts */ 
    
    MOV_S   R3,R6   /* 0x55555555 */
    MOV_S   R4,R7   /* 0xAAAAAAAA */
    
    LSR_S   R3,R5   /* Shift 0x55555555 */
    EOR_S   R0,R3   /* Update signature */
    LSR_S   R4,R5   /* Shift 0xAAAAAAAA */
    EOR_S   R0,R4   /* Update signature */
    LSR_S   R2,R5   /* Shift random value */
    EOR_S   R0,R2   /* Update signature !! */
    
    MOV_S   R2,R0   /* Prepare new random value */
    ADD_S   R5,#1
    CMP     R5,#32
    BNE     m0_cst_alu_test3_loop2
    
    MOV_S   R5,R0   /* Add signature to R5 */
    
    
    /*------------------------------------------------------------------------*/
    /* Test - ASR (register)                                                  */
    /*------------------------------------------------------------------------*/ 
    MOV_S   R4,#0
    LDR     R3,=VAL8
    MOV_S   R1,R6
    MOV_S   R2,R7

m0_cst_alu_test3_loop3:    /* Check <0,31> shift amounts */ 
    
    MOV_S   R6,R1
    MOV_S   R7,R2
    
    ASR_S   R6,R4   /* Shift 0x55555555 */
    EOR_S   R5,R6   /* Update signature */
    ASR_S   R7,R4   /* Shift 0xAAAAAAAA */
    EOR_S   R5,R7   /* Update signature */
    ASR_S   R3,R4   /* Shift random value */
    EOR_S   R5,R3   /* Update signature !! */
    
    MOV_S   R3,R5   /* Prepare new random value */
    ADD_S   R4,#1
    CMP     R4,#32
    BNE     m0_cst_alu_test3_loop3    
    

    /*------------------------------------------------------------------------*/
    /* Test - ROR (register)                                                  */
    /*------------------------------------------------------------------------*/    
    LDR     R4,=VAL9
    MOV_S   R6,#0
    SUB_S   R3,R6,#1    /* R3=0xFFFFFFFF */
   
m0_cst_alu_test3_loop4:    /* Check <0,31> rotate amounts */ 
    
    MOV_S   R0,R1   /* 0x55555555 */
    MOV_S   R7,R2   /* 0xAAAAAAAA */
    
    ROR_S   R0,R6   /* Shift 0x55555555 */
    ROR_S   R7,R6   /* Shift 0xAAAAAAAA */
    EOR_S   R0,R7   /* Result must be always 0xFFFFFFFF */
    CMP     R0,R3
    BNE     m0_cst_alu_test3_err1   
    
    ROR_S   R4,R6   /* Shift random value */
    EOR_S   R4,R6
    EOR_S   R5,R4   /* Update Signature !! */
    
    ADD_S   R6,#1
    CMP     R6,#32
    BNE     m0_cst_alu_test3_loop4
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test3_cont1
m0_cst_alu_test3_err1:
    B       m0_cst_alu_test3_end 
  
  
m0_cst_alu_test3_cont1:
    /*------------------------------------------------------------------------*/
    /* Test - LSL, LSR, ASR (immediate) - Decoder                             */
    /*------------------------------------------------------------------------*/
    LSL_S   R3,R4,#10   /* Note imm5=0b01010 */
    EOR_S   R5,R3   /* Update Signature !! */
    LSR_S   R3,R4,#21   /* Note imm5=0b10101 */
    EOR_S   R5,R3   /* Update Signature !! */
    ASR_S   R0,R7,#24   /* Note imm5=0b11000 */
    EOR_S   R5,R0   /* Update Signature !! */
    ASR_S   R1,R2,#7    /* Note imm5=0b00111 */
    EOR_S   R5,R1   /* Update Signature !! */
    
    
    /*------------------------------------------------------------------------*/
    /* Test - Shifter N,Z,C detection                                         */
    /*------------------------------------------------------------------------*/ 
    /* N-flag value is computed earlier based upon which bit will end
       up in position 31, or the sign-bit if sign extension is performed.
       
       Z-flag value is set if all of the individual used bytes
       are zero and no sign bits are going to be injected. 
       
       C-flag is the bit either in position -1 (right shift) or position 
       32 (left shift).
       
     Note:  To can test N-flag detection we will shift two inverted values
            to ensure that both 0 and 1 is shifted from every position
            into the sign-bit position */   
            
    MOV_S   R7,#1   /* Initialize counter */
m0_cst_alu_test3_loop5:    

    MOV_S   R1,#0       /* 0x00000000 */
    SUB_S   R2,R1,#1    /* 0xFFFFFFFF */
    MOV_S   R3,R1       /* 0x00000000 */
    MOV_S   R4,R2       /* 0xFFFFFFFF */
    
    LSL_S   R1,R7
    /* Check N==0, Z==1, C==0 */
    BMI     m0_cst_alu_test3_err2
    BNE     m0_cst_alu_test3_err2
    BCS     m0_cst_alu_test3_err2
    LSL_S   R2,R7
    /* Check N==1, Z==0, C==1 */
    BPL     m0_cst_alu_test3_err2
    BEQ     m0_cst_alu_test3_err2
    BCC     m0_cst_alu_test3_err2
    
    LSR_S   R3,R7
    /* Check N==0, Z==1, C==0 */
    BMI     m0_cst_alu_test3_err2
    BNE     m0_cst_alu_test3_err2
    BCS     m0_cst_alu_test3_err2 
    LSR_S   R4,R7
    /* Check N==0, Z==0, C==1 */
    BMI     m0_cst_alu_test3_err2
    BEQ     m0_cst_alu_test3_err2
    BCC     m0_cst_alu_test3_err2
    
    /* Test sign bit extension N-flag handling */
    MOV_S   R1,#0       /* 0x00000000 */
    SUB_S   R2,R1,#1    /* 0xFFFFFFFF */
    MOV_S   R3,R1       /* 0x00000000 */
    MOV_S   R4,R2       /* 0xFFFFFFFF */
    
    ASR_S   R1,R7   /* No Sign bit extension */
    /* Check N==0, Z==1, C==0 */
    BMI     m0_cst_alu_test3_err2
    BNE     m0_cst_alu_test3_err2
    BCS     m0_cst_alu_test3_err2
    ASR_S   R2,R7   /* Sign bit extension is performed */
    /* Check N==1, Z==0, C==1 */
    BPL     m0_cst_alu_test3_err2
    BEQ     m0_cst_alu_test3_err2
    BCC     m0_cst_alu_test3_err2
    
    ROR_S   R3,R7
    /* Check N==0, Z==1, C==0 */
    BMI     m0_cst_alu_test3_err2
    BNE     m0_cst_alu_test3_err2
    BCS     m0_cst_alu_test3_err2
    ROR_S   R4,R7
    /* Check N==1, Z==0, C==1 */
    BPL     m0_cst_alu_test3_err2
    BEQ     m0_cst_alu_test3_err2
    BCC     m0_cst_alu_test3_err2 
    
    ADD_S   R7,#1
    CMP     R7,#32
    BNE     m0_cst_alu_test3_loop5 /* !! end of loop !! */
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test3_cont2
m0_cst_alu_test3_err2:
    B       m0_cst_alu_test3_end 
    
m0_cst_alu_test3_cont2:   
    /* Continue with testing for shift amount 32 */
    MOV_S   R1,#0       /* 0x00000000 */
    SUB_S   R2,R1,#1    /* 0xFFFFFFFF */
    MOV_S   R3,R2
    MOV_S   R4,R2
    MOV_S   R6,R2
    
    LSL_S   R2,R7   
    /* Check N==0, Z==1, C==1 */
    BMI     m0_cst_alu_test3_end
    BNE     m0_cst_alu_test3_end
    BCC     m0_cst_alu_test3_end
    
    LSR_S   R3,R7   
    /* Check N==0, Z==1, C==1 */
    BMI     m0_cst_alu_test3_end
    BNE     m0_cst_alu_test3_end
    BCC     m0_cst_alu_test3_end
    
    ASR_S   R4,R7   
    /* Check N==1, Z==0, C==1 */
    BPL     m0_cst_alu_test3_end   /* Check N=1 */
    BEQ     m0_cst_alu_test3_end   /* Check Z=0 */
    BCC     m0_cst_alu_test3_end   /* Check C=1 */
    
    
    /* Continue with testing for shift amount 33 */
    ADD_S   R7,#1
    
    LSL_S   R6,R7   /* shift amount 33 bits */
    BMI     m0_cst_alu_test3_end   /* Check N=0 */
    BNE     m0_cst_alu_test3_end   /* Check Z=1 */
    BCS     m0_cst_alu_test3_end   /* Check C=0 */
    
    
    /* Update Signature !! */
    MOV_S   R2,R5
    LSL_S   R5,R5,#16
    LSR_S   R2,R2,#16
    EOR_S   R5,R2
    
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
 m0_cst_alu_test3_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
