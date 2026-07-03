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
* - Test ALU logic internal logic
* - Test ALU logic operations results N,Z flags handling
* - Test AND, EOR, ORR instructions decoding
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_alu_test2

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN VAL1
    
    CST_SET(PRESIGNATURE, 0x327E35D6)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_alu_test2" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_alu_test2, function)
m0_cst_alu_test2:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R5,=PRESIGNATURE
    
    
    /*------------------------------------------------------------------------*/
    /*  Check internal AND,EOR logic                                          */
    /*------------------------------------------------------------------------*/
    /* Note, dedicated operations exist for AND and EOR, however, ORR is 
       implemented using the final result mux. 
     
     operA operB  resEOR  resAND  resORR   resMux 
     ----------------------------------------------------
       0     0  |   0   |   0   |   0   |   --      case1
       1     0  |   1   |   0   |   1   | (resEOR)  case2
       0     1  |   1   |   0   |   1   | (resEOR)  case3
       1     1  |   0   |   1   |   1   | (resAND)  case4
    */
   
    MOV_S   R0,#0
    LDR     R1,=VAL1    /* 0x55555555 */
    MVN_S   R2,R1       /* 0xAAAAAAAA */
    MVN_S   R3,R2       /* 0x55555555 */
    MOV_S   R4,R2       /* 0xAAAAAAAA */
    MVN_S   R6,R0       /* 0xFFFFFFFF */
    MVN_S   R7,R0       /* 0xFFFFFFFF */
    
    
    /*------------------------------------------------------------------------*/
    /*  Test AND operation                                                    */
    /*------------------------------------------------------------------------*/
    AND_S   R2,R1       /* 0xAA&0x55 - case2, case3 */
    AND_S   R3,R4       /* 0x55&0xAA - case2, case3 */
    CMP     R2,#0
    BNE     m0_cst_alu_test2_err1
    CMP     R3,#0
    BNE     m0_cst_alu_test2_err1
    
    AND_S   R6,R1       /* 0xFF&0x55 - case4, case2 */
    AND_S   R7,R4       /* 0xFF&0xAA - case4, case2 */
    CMP     R6,R1
    BNE     m0_cst_alu_test2_err1
    CMP     R7,R4
    BNE     m0_cst_alu_test2_err1
    
    
    AND_S   R6,R2       /* 0x55&0x00 - case1, case2 */
    AND_S   R7,R3       /* 0xAA&0x00 - case1, case2 */
    CMP     R2,#0
    BNE     m0_cst_alu_test2_err1
    CMP     R3,#0
    BNE     m0_cst_alu_test2_err1
    
    /* Update signature !! */
    MOV_S   R6,R5
    AND_S   R6,R1
    EOR_S   R5,R6
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test2_cont1
m0_cst_alu_test2_err1:
    B       m0_cst_alu_test2_end
    
    
m0_cst_alu_test2_cont1: 
    /*------------------------------------------------------------------------*/
    /*  Test EOR operation                                                    */
    /*------------------------------------------------------------------------*/
    EOR_S   R2,R1       /* 0x00&0x55 - case3, case1 */
    EOR_S   R3,R4       /* 0x00&0xAA - case3, case1 */
    CMP     R2,R1
    BNE     m0_cst_alu_test2_err2
    CMP     R3,R4
    BNE     m0_cst_alu_test2_err2
    
    MOV_S   R0,#1
    EOR_S   R3,R2       /* 0xAA&0x55 - case2, case3 */
    EOR_S   R1,R4       /* 0x55&0xAA - case2, case3 */
    CMN     R3,R0
    BNE     m0_cst_alu_test2_err2
    CMN     R1,R0
    BNE     m0_cst_alu_test2_err2
    
    EOR_S   R1,R2       /* 0xFF&0x55 - case4, case2 */
    EOR_S   R3,R4       /* 0xFF&0xAA - case4, case2 */    
    CMP     R1,R4       
    BNE     m0_cst_alu_test2_err2
    CMP     R3,R2
    BNE     m0_cst_alu_test2_err2
    
    /* Update Signature !! */
    EOR_S   R5,R6
   
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_alu_test2_cont2
m0_cst_alu_test2_err2:
    B       m0_cst_alu_test2_end

    
m0_cst_alu_test2_cont2:    
    /*------------------------------------------------------------------------*/
    /*  Test ORR operation                                                    */
    /*------------------------------------------------------------------------*/
    ORR_S   R3,R2   /* 0x55&0x55 - case4 */
    ORR_S   R1,R4   /* 0xAA&0xAA - case4 */
    CMP     R3,R2
    BNE     m0_cst_alu_test2_end
    CMP     R1,R4
    BNE     m0_cst_alu_test2_end
    
    ORR_S   R4,R2   /* 0xAA&0x55 - case2, case3 */   
    ORR_S   R2,R1   /* 0x55&0xAA - case2, case3 */
    CMN     R4,R0
    BNE     m0_cst_alu_test2_end
    CMN     R2,R0
    BNE     m0_cst_alu_test2_end
    
    /* Update Signature !! */
    ORR_S   R6,R1
    EOR_S   R5,R6
    
    
    /* Test Zero flag generation */
    MOV_S   R0,#0
    MOV_S   R1,#1   /* Load Z flag APSR_reg position */
    LSL_S   R1,R1,#30   /* 0x40000000 */
    MVN_S   R7,R6
    MSR     APSR_nzcvq,R0   /* Clear all flags */
    
    /* AND, ORR, EOR instructions trigger Z flag on/off */
    AND_S   R7,R6   /* Z flag set */
    BNE     m0_cst_alu_test2_end
    
    ORR_S   R7,R6   /* Z flag cleared */
    BEQ     m0_cst_alu_test2_end
    
    EOR_S   R7,R6   /* Z flag set */
    BNE     m0_cst_alu_test2_end
    
    EOR_S   R7,R5   /* Z flag cleared */
    BEQ     m0_cst_alu_test2_end
    
    ORR_S   R0,R0   /* Z flag set */
    BNE     m0_cst_alu_test2_end
    
    MRS     R2,APSR
    AND_S   R2,R1   /* Z flag cleared */
    BEQ     m0_cst_alu_test2_end
    
    /* Update Signature !! */
    EOR_S   R5,R1
    
    
    /* Test Negative flag generation */
    MOV_S   R1,#1   /* Load Z flag APSR_reg position */
    LSL_S   R1,R1,#31   /* 0x80000000 */
    MVN_S   R3,R1
    MSR     APSR_nzcvq,R0   /* Clear all flags */
    
    /* AND, ORR, EOR instructions trigger N flag on/off */
    AND_S   R4,R1   /* N flag set */
    BPL     m0_cst_alu_test2_end
    
    EOR_S   R2,R3   /* N flag cleared */
    BMI     m0_cst_alu_test2_end
    
    ORR_S   R4,R2   /* N flag set */  
    BPL     m0_cst_alu_test2_end
    
    ORR_S   R3,R2   /* N flag cleared */
    BMI     m0_cst_alu_test2_end
    
    EOR_S   R4,R3   /* N flag set */
    BPL     m0_cst_alu_test2_end
    
    MRS     R7,APSR
    AND_S   R3,R7   /* N flag cleared */
    BMI     m0_cst_alu_test2_end
    
    /* Update Signature !! */
    EOR_S   R5,R7
    
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
 m0_cst_alu_test2_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
