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
* - Test ALU multiplier (MUL instruction)
* - Additionally tests NEG (Rd=0-Rm) and CMN instructions
* 
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_alu_test5

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN VAL1
    
    CST_SET(PRESIGNATURE, 0x6BDB27D)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_alu_test5" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_alu_test5, function)
m0_cst_alu_test5:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R0,=PRESIGNATURE 
    
    /*------------------------------------------------------------------------*/
    /* Test Multiplier ALU input/output ports and N,Z flags handling          */    
    /*------------------------------------------------------------------------*/
    LDR     R1,=VAL1    /* 0x55555555 */
    NEG_S   R2,R1       /* Load negative VAL1 */
    MOV_S   R6,#1       
    NEG_S   R7,R6       /* R7=0xFFFFFFFF (-1) */ 
    MOV_S   R4,#0       /* This sets Z flag !! */
    
    MUL_S   R6,R1   /* 1 * 0x55555555 */
    BMI     m0_cst_alu_test5_err1  /* Check N==0 */
    BEQ     m0_cst_alu_test5_err1  /* Check Z==0 */
    
    MUL_S   R6,R7   /* 0x55555555 * (-1) */
    BPL     m0_cst_alu_test5_err1  /* Check N==1 */
    BEQ     m0_cst_alu_test5_err1  /* Check Z==0 */
    
    MRS     R3,APSR /* Load APSR register R3=0x80000000 */
    NEG_S   R3,R3   /* This sets N,V flags !! */
    
    MUL_S   R4,R6   /* 0 * 0xAAAAAAAB */
    BMI     m0_cst_alu_test5_err1  /* Check N==0 */
    BNE     m0_cst_alu_test5_err1  /* Check Z==1 */
    BCS     m0_cst_alu_test5_err1  /* Check C==0, Carry was not changed !! */
     
    MUL_S   R2,R7   /* 0xAAAAAAAB * (-1) */
    BMI     m0_cst_alu_test5_err1  /* Check N==0 */
    BEQ     m0_cst_alu_test5_err1  /* Check Z==0 */
    BCS     m0_cst_alu_test5_err1  /* Check C==0, Carry was not changed !! */
    BVC     m0_cst_alu_test5_err1  /* Check V==1, Overflow was not changed !! */
    CMP     R2,R1
    BNE     m0_cst_alu_test5_err1
    CMN     R6,R1
    BNE     m0_cst_alu_test5_err1
    
    MUL_S   R0,R6   /* Update signature !! */
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test5_cont1
m0_cst_alu_test5_err1:
    B       m0_cst_alu_test5_end
      
m0_cst_alu_test5_cont1:
    MVN_S   R3,R1   /* 0xAAAAAAAA */
    NEG_S   R2,R3   /* Load negative value for 0xAAAAAAAA */
    NEG_S   R5,R7   /* R5=1 */
    NEG_S   R4,R4   /* This sets Z,C flags !! */
      
    MUL_S   R5,R3   /* 1 * 0xAAAAAAAA */
    BPL     m0_cst_alu_test5_end   /* Check N==1 */
    BEQ     m0_cst_alu_test5_end   /* Check Z==0 */
       
    MUL_S   R5,R7   /* 0xAAAAAAAA * (-1) */
    BMI     m0_cst_alu_test5_end   /* Check N==0 */
    BEQ     m0_cst_alu_test5_end   /* Check Z==0 */
 
    MUL_S   R4,R5   /* 0 * 0xAAAAAAAA */
    BMI     m0_cst_alu_test5_end   /* Check N==0 */
    BNE     m0_cst_alu_test5_end   /* Check Z==1 */
    
    MUL_S   R2,R7   /* 0x55555556 * (-1) */
    BPL     m0_cst_alu_test5_end   /* Check N==1 */
    BEQ     m0_cst_alu_test5_end   /* Check Z==0 */
    BCC     m0_cst_alu_test5_end   /* Check C==1, Carry was not changed !! */
    BVS     m0_cst_alu_test5_end   /* Check V==0, Overflow was not changed !! */
    CMP     R2,R3
    BNE     m0_cst_alu_test5_end 
    CMN     R5,R3
    BNE     m0_cst_alu_test5_end 
    
    MUL_S   R0,R5   /* Update signature !! */
    
    MUL_S   R1,R5
    MUL_S   R5,R6
    CMN     R1,R5
    BNE     m0_cst_alu_test5_end 
    
    MUL_S   R0,R1   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* Test Multiplier internal logic                                         */
    /*------------------------------------------------------------------------*/
    MOV_S   R2,#1
m0_cst_alu_test5_loop1:    /* In total 256x pseudo-random multiplication */
    MUL_S   R1,R5
    MUL_S   R5,R1
    MUL_S   R1,R5
    MUL_S   R5,R1
    
    EOR_S   R0,R5    /* Update signature !! */
    
    ROR_S   R1,R2    /* Prepare new operand */
    EOR_S   R1,R0
    ROR_S   R5,R2    /* Prepare new operand */
    EOR_S   R5,R0
    
    ADD_S   R2,#1
    CMP     R2,#0x40
    BLS     m0_cst_alu_test5_loop1
   
    NEG_S   R5,R0
    CMN     R5,R0
    BNE     m0_cst_alu_test5_end
    
    MVN_S   R0,R5   /* Update signature !! */
     
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
 m0_cst_alu_test5_end:
    /* Test result is returned in R0, according to the conventions */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
