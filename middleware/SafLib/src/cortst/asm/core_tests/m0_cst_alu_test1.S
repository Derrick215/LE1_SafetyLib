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
* - Test ALU adder internal logic
* - Test ALU adder N,Z,C,V flags handling
* - Test ADD, ADC, SUB, SBC instructions decoding
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_alu_test1

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_EXTERN VAL1

    CST_SET(PRESIGNATURE, 0x2D3CD5CA)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_alu_test1" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_alu_test1, function)
m0_cst_alu_test1:

    MOV     R0,R8
    MOV     R1,R9
    MOV     R2,R10
    PUSH    {R0-R2,R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R5,=PRESIGNATURE
    MOV     R10,R5
    MVN_S   R5,R5
    MOV     R9,R5
    
    /*------------------------------------------------------------------------*/
    /*  Check internal adder logic & input/output ports                       */
    /*------------------------------------------------------------------------*/
    /* Test Procedure:
       - Internal adder logic is tested by using the ADC, SBC instructions 
         which take all three input operands. 
       - Force to '0' and '1' all bits in input operands 
       - Force to '0' and '1' all bits in a result */
    /*------------------------------------------------------------------------*/
    /* Prepare R8 for C flag in the APSR register */
    MOV_S   R0,#1           
    LSL_S   R0,R0,#29   
    MOV     R8,R0
    /* Prepare initial input data for ALU adder testing  */
    MOV_S   R0,#0           /* 0 */
    MOV_S   R6,R0           /* 0 */
    MVN_S   R7,R0           /* 0xFFFFFFFF */
    LDR     R1,=VAL1        /* 0x55555555 */
    MOV_S   R2,R1           /* 0x55555555 */
    MVN_S   R3,R1           /* 0xAAAAAAAA */     
    MOV_S   R4,R3           /* 0xAAAAAAAA */
    
    MSR     APSR_nzcvq,R0   /* Clear flags */
    SBC_S   R6,R0   /* 0x00000000 - 0x00000000 - ~C(0) */
    CMP     R6,R7   
    BNE     m0_cst_alu_test1_adder_err1
        
    MSR     APSR_nzcvq,R8   /* Set C flag */
    ADC_S   R7,R0   /* 0xFFFFFFFF + 0x00000000 + C(1) */
    CMP     R7,R0   
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R0   /* Clear flags */
    ADC_S   R0,R6   /* 0x00000000 + 0xFFFFFFFF + C(0) */
    CMP     R0,R6     
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R8    /* Set C flag */
    SBC_S   R7,R6   /* 0x00000000 - 0xFFFFFFFF -~C(1) */
    CMN     R7,R6   
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R8    /* Set C flag */
    ADC_S   R0,R7   /* 0xFFFFFFFF + 0x00000001 + C(1) */
    CMP     R0,R7
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R8    /* Set C flag */
    SBC_S   R0,R7   /* 0x00000001 - 0x00000001 - ~C(1) */
    CMP     R0,#0
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R0   /* Clear flags */
    ADC_S   R2,R1   /* 0x55555555 + 0x55555555 + C(0) */
    CMP     R2,R3   
    BNE     m0_cst_alu_test1_adder_err1
    
    MSR     APSR_nzcvq,R8    /* Set C flag */
    ADC_S   R4,R3   /* 0xAAAAAAAA + 0xAAAAAAAA + C(1) */
    CMP     R4,R1   
    BNE     m0_cst_alu_test1_adder_err1

    MSR     APSR_nzcvq,R8    /* Set C flag */
    ADC_S   R6,R0   /* 0xFFFFFFFF + 0x00000000 + C(1) */
    CMP     R6,#0   
    BNE     m0_cst_alu_test1_adder_err1
   
    MSR     APSR_nzcvq,R0   /* Clear flags */
    ADC_S   R6,R7   /* 0x00000000 + 0x00000001 + C(0) */
    CMP     R6,R7   
    BNE     m0_cst_alu_test1_adder_err1
    
    /* Update signature ! */
    MSR     APSR_nzcvq,R8    /* Set C flag */
    ADC_S   R5,R6            /* Update Signature */
    MSR     APSR_nzcvq,R0    /* Clear flags */
    SBC_S   R5,R0
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test1_cont1 
m0_cst_alu_test1_adder_err1: 
    B       m0_cst_alu_test1_end 
 
 
m0_cst_alu_test1_cont1:  
    /*------------------------------------------------------------------------*/
    /* Check addition subtraction without carry                               */
    /* - Set C flag                                                           */ 
    /* - Check that ALU adder logic ignores the operC                         */
    /*------------------------------------------------------------------------*/
    /* 16-bit data-processing format 2 decoder - ADD(imm3), SUB(imm3) */
    MSR     APSR_nzcvq,R8   /* Set C flag */   
    SUB_S   R1,R4,#2  
    ADD_S   R4,R1,#1
    CMP     R1,R4
    BEQ     m0_cst_alu_test1_adder_err2 /* Verify R1, R4 are different !! */
    SUB_S   R4,R1,#5
    ADD_S   R1,R4,#7
    ADD_S   R4,R1,#0
    SUB_S   R1,R4,#0
    CMP     R1,R4
    BNE     m0_cst_alu_test1_adder_err2
    
    /* Update Signature ! */
    ADD_S   R5,#6
    SUB_S   R5,#4
    
    /* 16-bit data-processing format 3 decoder - ADD(imm8), SUB(imm8) */
    MSR     APSR_nzcvq,R8   /* Set C flag */
    ADD_S   R2,#0x66
    SUB_S   R3,#0x22
    SUB_S   R2,#0x33
    ADD_S   R3,#0xDD
    CMP     R2,R3
    BEQ     m0_cst_alu_test1_adder_err2 /* Verify R2,R3 are different !! */
    SUB_S   R3,#0x11
    ADD_S   R2,#0x77
    CMP     R2,R3
    BNE     m0_cst_alu_test1_adder_err2
    ADD_S   R3,#0x55
    SUB_S   R2,#0xAA
    SUB_S   R3,#0xFF
    CMP     R2,R3
    BNE     m0_cst_alu_test1_adder_err2
    
    /* Update Signature ! */
    ADD_S   R5,#0xCC 
    SUB_S   R5,#0x44
    
    /* 16-bit data-processing format 1 decoder - ADD(register), SUB(register) */
    MSR     APSR_nzcvq,R8   /* Set C flag */ 
    ADD_S   R3,R1,R2        /* 0x55555555 + 0xAAAAAAAA */
    CMN     R3,R7
    BNE     m0_cst_alu_test1_adder_err2
    
    MSR     APSR_nzcvq,R0   /* Clear C flag */ 
    SUB_S   R1,R4,R2        /* 0x55555555 - 0xAAAAAAAA */
    CMN     R1,R4
    BNE     m0_cst_alu_test1_adder_err2
    
    /* Update Signature ! */
    MSR     APSR_nzcvq,R8   /* Set C flag */ 
    ADD_S   R5,R3,R5        
    MSR     APSR_nzcvq,R8   /* Clear C flag */ 
    SUB_S   R5,R1,R5        
    
    /* 16-bit data-processing format 1 decoder - ADD(register)- Encoding T2 */
    MOV     R9,R5
    MOV     R10,R5 
    MSR     APSR_nzcvq,R8   /* Set C flag */ 
    ADD     R10,R9          /* Encoding T2 */
    
    /* Update Signature ! */
    MSR     APSR_nzcvq,R8   /* Set C flag */ 
    ADD_S   R5,R3,R5        
    ADD     R5,R10          
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test1_cont2 
m0_cst_alu_test1_adder_err2: 
    B       m0_cst_alu_test1_end  
    
    
m0_cst_alu_test1_cont2:
    /*------------------------------------------------------------------------*/
    /*  Check ALU adder C flag generation                                     */
    /*------------------------------------------------------------------------*/
    /* Note: Result from the full ALU adder sumAB[32:0] is 33bit long         */
    /*                                                                        */  
    /* sumAB[32] = operA[31:0] + operB[31:0]                                  */
    /*--------------------------------------                                  */
    /*    0              Case 1                                               */
    /*    1 -> Carry     Case 2                                               */  
    /*------------------------------------------------------------------------*/
    MSR     APSR_nzcvq,R8   /* Set C flag */ 
    ADC_S   R0,R0           /* Case 1 */
    BCS     m0_cst_alu_test1_adder_err3     
    ADD_S   R4,R3,R6        /* Case 2 */        
    BCC     m0_cst_alu_test1_adder_err3
    ADD_S   R0,R3,#1        /* Case 2 */
    BCC     m0_cst_alu_test1_adder_err3     
    
    MSR     APSR_nzcvq,R0   /* Clear flags */ 
    SBC_S   R4,R0           /* Case 1 */
    BCS     m0_cst_alu_test1_adder_err3
    SUB_S   R3,R7,#0        /* Case 2 */    
    BCC     m0_cst_alu_test1_adder_err3
    SUB_S   R6,R0,R7        /* Case 1 */   
    BCS     m0_cst_alu_test1_adder_err3
    
    /* Update Signature */
    ADD     R5,R8
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test1_cont3 
m0_cst_alu_test1_adder_err3: 
    B       m0_cst_alu_test1_end 
   
   
m0_cst_alu_test1_cont3:  
    /*------------------------------------------------------------------------*/
    /*  Check V flag                                                          */
    /*------------------------------------------------------------------------*/
    /* signA singB  sumAB                                                     */
    /*   +  |  +  |  +              Case 1                                    */
    /*   -  |  +  |  +              Case 2                                    */
    /*   +  |  -  |  +              Case 3                                    */
    /*   -  |  -  |  + -> Overflow  Case 4                                    */
    /*   +  |  +  |  - -> Overflow  Case 5                                    */ 
    /*   -  |  +  |  -              Case 6                                    */
    /*   +  |  -  |  -              Case 7                                    */
    /*   -  |  -  |  -              Case 8                                    */
    /*------------------------------------------------------------------------*/
    MSR     APSR_nzcvq,R0   /* Clear flags */ 
    ADD_S   R1,R2,R1    /* Case 4 */     
    BVC     m0_cst_alu_test1_end
    ADD_S   R3,R1,R2    /* Case 7 */
    BVS     m0_cst_alu_test1_end
    ADD_S   R6,R1,R3    /* Case 3 */
    BVS     m0_cst_alu_test1_end
    ADD_S   R6,R7,R6    /* Case 1 */
    BVS     m0_cst_alu_test1_end
    ADD_S   R4,R6,R1    /* Case 5 */     
    BVC     m0_cst_alu_test1_end
    ADD_S   R1,R4,R3    /* Case 8 */
    BVS     m0_cst_alu_test1_end
    ADD_S   R2,R3,R6    /* Case 2 */
    BVS     m0_cst_alu_test1_end
    
    /* Update Signature */
    ADD     R5,R8
    
    /* We will test overflow as result sumABC */
    MSR     APSR_nzcvq,R8   /* Set C flag */
    LSR_S   R3,R3,#1
    ADC_S   R3,R0
    BVC     m0_cst_alu_test1_end
    MSR     APSR_nzcvq,R0   /* Clear flags */ 
    SBC_S   R3,R0
    BVC     m0_cst_alu_test1_end
    
    /* Update Signature ! */
    ADD     R5,R8
    
    /*------------------------------------------------------------------------*/
    /*  Check N flag                                                          */
    /*------------------------------------------------------------------------*/
    /* Note: Result is negative if sumABC[31] = 1                             */
    /*                                                                        */
    /* sumABC[31]                                                             */
    /*--------------------------------------                                  */
    /*    0                Case 1                                             */
    /*    1 -> Negative    Case 2                                             */  
    /*------------------------------------------------------------------------*/
    ADD_S   R3,R7,R3    /* Case 2 */
    BPL     m0_cst_alu_test1_end
    ADD_S   R6,R2,#2    /* Case 1 */
    BMI     m0_cst_alu_test1_end
    ADD_S   R1,#1       /* Case 2 */
    BPL     m0_cst_alu_test1_end
    SUB_S   R2,R6,#1    /* Case 1 */
    BMI     m0_cst_alu_test1_end
    
    /* Update Signature ! */
    ADD     R5,R8
    
    /*------------------------------------------------------------------------*/
    /*  Check Z flag                                                          */
    /*------------------------------------------------------------------------*/
    /* Note: Result sumABC=0                                                  */
    /*                                                                        */
    /* sumABC[31]                                                             */
    /*--------------------------------------                                  */
    /*    0 -> Zero     Case 1                                                */
    /*    1             Case 2                                                */  
    /*------------------------------------------------------------------------*/
    ADD_S   R3,R1,R6    /* Case 1 */
    BNE     m0_cst_alu_test1_end
    ADD_S   R3,R1,R2    /* Case 2 */
    BEQ     m0_cst_alu_test1_end
    MSR     APSR_nzcvq,R8   /* Set C flag */
    ADC_S   R0,R3       /* Case 1 */ 
    BNE     m0_cst_alu_test1_end
    SUB_S   R0,R3,#0    /* Case 2 */  
    BEQ     m0_cst_alu_test1_end
    
    
    /*------------------------------------------------------------------------*/
    /*  We will change stack -> Save stack & Disable all interrupts !!        */
    /*------------------------------------------------------------------------*/
    MRS     R10,PRIMASK     /* Store PRIMASK */
    MOV     R9,SP           /* Store stack */
    CST_OPCODE_START
    CST_OPCODE16(0xB672)   /* CPSID i  - Disable all interrupts !! */
    CST_OPCODE_END

    /* 16-bit data-processing format 6 and 7 decoder 
       - SUB (SP imm7)
       - ADD (SP imm7) Encoding T2 */
    /* 16-bit data-processing format 8 decoder 
       - ADD (SP plus register) Encoding T1, T2 */
    MOV     SP,R3       /* Initialize stack */
    SUB     SP,#0x154       /* Note imm7=0x55 */
    ADD     SP,#0xA8        /* Note imm7=0x2A */
    ADD     R8,SP           /* Encoding T1 */
    ADD     SP,R8           /* Encoding T2 */
    /* Update signature !! */
    ADD     R5,SP           /* Encoding T1 */
    
    /* 16-bit data-processing format 6 and 7 decoder
       - ADD (SP imm8) Encoding T1 */
    /* 16-bit data-processing format 8 decoder
       - ADD (SP plus register) Encoding T2 */
    ADD     SP,R5           
    ADD     R2,SP,#0x2A8    /* Note: imm8=0xAA */    
    ADD     SP,R2           
    /* Update signature !! */
    ADD     R5,SP,#0x154    /* Note: imm8=0x55 */
    
    /*------------------------------------------------------------------------*/
    /*  Restore stack & Enable all interrupts !!                              */
    /*------------------------------------------------------------------------*/
    MOV     SP,R9           /* Restore stack !! */
    MSR     PRIMASK,R10     /* Restore PRIMASK !! */
    
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
 m0_cst_alu_test1_end:
    POP     {R0-R2}
    MOV     R8,R0
    MOV     R9,R1
    MOV     R10,R2
    
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
