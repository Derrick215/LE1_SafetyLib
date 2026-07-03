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
* Tests conditional and unconditional branches as well as their 
* decoding.
* Tests ADR instruction functionality.
* Tests special branch instructions like MOV, ADD, POP which update 
* the PC register.
*
* Test Details:
* -------------
* There are three test labels located on different addresses to test branch 
* addresses are decoded correctly.
*
* Covers decoding of B<c> <label> instruction. 
*  - Encoding T1(conditional) 
*  - Encoding T2 
* Covers decoding of ADR instruction.
* Covers decoding of MOV instruction (Encoding T1). 
* Covers decoding of ADD instruction (Encoding T2).
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_branch_test1
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    /* Local defines */
    CST_SET(PRESIGNATURE, 0x444DFB07) 

    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    CST_THUMB   
    
/*-------------------------------------------------*/
/* This is TEST LABEL2 to test backward branches   */
/* ------------------------------------------------*/
    CST_TYPE(m0_cst_branch_test1_testlabel2, label)
m0_cst_branch_test1_testlabel2:
    ADD_S   R0,#0xAA
    MOV_S   R1,#1
    ORR_S   R2,R1 /* Ensure bit0 is set */
    BX      R2


    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_branch_test1" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_TYPE(m0_cst_branch_test1, function)
m0_cst_branch_test1:

    PUSH    {R4-R7,R14}
    
    LDR     R0,=PRESIGNATURE
    
    /***************************************************************************
    * Branch instruction: 
    *   - B     Encoding T2 (unconditional) - Part1 
    *
    * Note: Unconditional branch (forward/back)
    ***************************************************************************/
    /* ADR Encoding T1 - "Generate PC-relative address" instruction */
    ADR     R5,m0_cst_branch_test1_b_ret1
    B       m0_cst_branch_test1_testlabel1   /* -> branch fwd */
    MOV_S   R0,#0    /* Destroy signature !! */

    /* ADR instruction can generate addresses divisible by 4. Thumb directive
       ensures subsequent instructions are interpreted as execution-mode 
       instructions. */
    CST_ALIGN_BYTES_4
m0_cst_branch_test1_b_ret1:
    CST_THUMB
    /* ADR Encoding T1 - "Generate PC-relative address" instruction */
    ADR     R2,m0_cst_branch_test1_b_ret2
    B       m0_cst_branch_test1_testlabel2   /* -> branch back */
    MOV_S   R0,#0    /* Destroy signature !! */
    
    
m0_cst_branch_test1_cont1: 
    /***************************************************************************
    * Branch instruction: 
    *   - B<cond>   Encoding T1 (conditional) 
    *
    * Note: Conditional branch (fwd/back)
    *
    *   BEQ - BNE
    *   BCS - BCC (equals BHS - BLO)
    *   BMI - BPL
    *   BVS - BVC
    *   BHI - BLS
    *   BGE - BLT
    *   BGT - BLE
    ***************************************************************************/
    LDR     R5,=m0_cst_branch_test1_end 
    MOV_S   R6,R5       /* Save address to R6, it will be used later !! */
    MOV_S   R7,#1
    LSL_S   R4,R7,#30   /* Z=1 0x40000000 */
    
    MSR     APSR_nzcvq,R4
    BNE     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret1
    BEQ     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret2:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    LSL_S   R4,R7,#29   /* C=1 0x20000000 */
    MSR     APSR_nzcvq,R4
    BCC     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret3
    BCS     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret4:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    LSL_S   R4,R7,#31   /* N=1 0x80000000 */
    MSR     APSR_nzcvq,R4
    BPL     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret5
    BMI     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret6:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    LSL_S   R4,R7,#28   /* V=1 0x10000000 */
    MSR     APSR_nzcvq,R4
    BVC     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret7
    BVS     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret8:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    LSL_S   R4,R7,#29   /* C=1 and Z=0 0x20000000 */
    MSR     APSR_nzcvq,R4
    BLS     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret9
    BHI     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret10:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#9
    LSL_S   R4,R4,#28   /* N=V 0x90000000 */
    MSR     APSR_nzcvq,R4
    BLT     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret11
    BGE     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    
m0_cst_branch_test1_bcond_ret12:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#0       /* Z=0 and N=V */
    MSR     APSR_nzcvq,R4
    BLE     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret13
    BGT     m0_cst_branch_test1_testlabel3 /* taken -> fwd */
    MOV_S   R0,#0   /* Destroy signature, never executed in fault free case ! */
    
    /*------------------------------------------------------------------------*/
    /*  This is Test Label3 to test fwd/back branches for B<cond>             */
    /* -----------------------------------------------------------------------*/
    CST_TYPE(m0_cst_branch_test1_testlabel3, label)
m0_cst_branch_test1_testlabel3: 
    ADD_S   R0,#0xAB    /* Update signature */    
    ORR_S   R5,R7       /* Ensure bit0 is set */
    BX      R5          /* Branch */
    
   
m0_cst_branch_test1_bcond_ret1:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#0xB
    LSL_S   R4,R4,#28   /* Z=0 0xB0000000 */
    MSR     APSR_nzcvq,R4
    BEQ     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret2
    BNE     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret3:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#0xD
    LSL_S   R4,R4,#28   /* C=0 0xD0000000 */
    MSR     APSR_nzcvq,R4
    BCS     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret4
    BCC     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret5:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#7
    LSL_S   R4,R4,#28   /* N=0 0x70000000 */
    MSR     APSR_nzcvq,R4
    BMI     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret6
    BPL     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret7:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#7
    LSL_S   R4,R4,#29   /* V=0 0xE0000000 */
    MSR     APSR_nzcvq,R4
    BVS     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret8
    BVC     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret9:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#0xD
    LSL_S   R4,R4,#28   /* C=0 or Z=1 0xD0000000 */
    MSR     APSR_nzcvq,R4
    BHI     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret10
    BLS     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret11:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#1
    LSL_S   R4,R4,#31   /* N!=V 0x80000000 */
    MSR     APSR_nzcvq,R4
    BGE     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_bcond_ret12
    BLT     m0_cst_branch_test1_testlabel3 /* taken -> back */
    
m0_cst_branch_test1_bcond_ret13:
    MOV_S   R5,R6       /* R5=m0_cst_branch_test1_end */
    MOV_S   R4,#3
    LSL_S   R4,R4,#30   /* Z=1 or N!=V 0xC0000000 */
    MSR     APSR_nzcvq,R4
    BGT     m0_cst_branch_test1_testlabel3 /* not taken */
    LDR     R5,=m0_cst_branch_test1_cont2
    BLE     m0_cst_branch_test1_testlabel3 /* taken -> back */
        
        
m0_cst_branch_test1_cont2:
    /***************************************************************************
    * Branch instruction:
    *   - Special branches:
    *        MOV, ADD, POP with PC as argument
    *
    ***************************************************************************/
    /* Load test labels address */
    LDR     R3,=m0_cst_branch_test1_testlabel1    
    LDR     R4,=m0_cst_branch_test1_testlabel2      
    
    /* Start test for "m0_cst_branch_test1_testlabel1" */
m0_cst_branch_test1_bspecial_part1:    
    BIC_S   R3,R1   /* Clear bit0 to ensure address is not interworking !! */
    LDR     R5,=m0_cst_branch_test1_bspecial_part2
    MOV     PC,R3   /* -> branch fwd */
    
    /* Repeat test for "m0_cst_branch_test1_testlabel2" */
m0_cst_branch_test1_bspecial_part2:
    BIC_S   R4,R1   /* Clear bit0 to ensure address is not interworking !! */
    LDR     R2,=m0_cst_branch_test1_bspecial_part3
    MOV     PC,R4   /* -> branch back */
    
    /* Start test for "m0_cst_branch_test1_testlabel1" */
m0_cst_branch_test1_bspecial_part3:
    ORR_S   R3,R1   /* Interworking address requires bit0 to be set  !! */
    PUSH    {R3}
    LDR     R5,=m0_cst_branch_test1_bspecial_part4
    POP     {PC}    /* -> interworking branch fwd */
    
    /* Repeat test for "m0_cst_branch_test1_testlabel2" */
m0_cst_branch_test1_bspecial_part4:
    ORR_S   R4,R1   /* Interworking address requires bit0 to be set  !! */
    PUSH    {R4}
    LDR     R2,=m0_cst_branch_test1_cont3
    POP     {PC}    /* -> interworking branch back */
    
    
    /* Start test for ADD PC,Rm */
m0_cst_branch_test1_cont3:
    MOV_S   R1,#2
    ADD     PC,R1   /* Branch over next twoo instructions !! */
    MOV_S   R0,#0   /* Destroy signature, never executed in fault free case ! */
    MOV_S   R0,#0   /* Destroy signature, never executed in fault free case ! */
   

    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/ 
m0_cst_branch_test1_end:
    /* Test result is returned in R0 */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5       

    
    
    /***************************************************************************
    * Branch instruction: 
    *   - B     Encoding T2 (unconditional) - Part2 
    *
    * Note: Unconditional branch (forward/back)
    **************************************************************************/
    /* ADR instruction can generate addresses divisible by 4. Thumb directive
       ensures subsequent instructions are interpreted as execution-mode 
       instructions. */
    CST_ALIGN_BYTES_4
m0_cst_branch_test1_b_ret2:
    CST_THUMB
    /* ADR Encoding T1 - "Generate PC-relative address" instruction */
    ADR     R5,m0_cst_branch_test1_b_ret3
    B       m0_cst_branch_test1_testlabel1   /* -> branch fwd */
    MOV_S   R0,#0    /* Destroy signature !! */
    
    /* ADR instruction can generate addresses divisible by 4. Thumb directive
       ensures subsequent instructions are interpreted as execution-mode 
       instructions. */
    CST_ALIGN_BYTES_4
m0_cst_branch_test1_b_ret3:
    CST_THUMB
    /* Use LDR since ADR supports forward adresses only !! */
    LDR     R2,=m0_cst_branch_test1_cont1
    B       m0_cst_branch_test1_testlabel2   /* -> branch back */
    /* Never executed in fault free case !! */
    /* Try to exit test on next BX R5 instruction  */
    LDR     R5,=m0_cst_test_tail_end
    

    /*------------------------------------------------------------------------*/
    /* This is TEST LABEL to test forward branches                            */
    /*------------------------------------------------------------------------*/
    CST_TYPE(m0_cst_branch_test1_testlabel1, label)
m0_cst_branch_test1_testlabel1:
    ADD_S   R0,#0xAB    /* Update signature */
    MOV_S   R1,#1
    ORR_S   R5,R1       /* Ensure bit0 is set */
    BX      R5
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
