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
* Tests the register-file and multiplexors to test all possible connections 
* between each port and R13 (MSP, PSP) registers.
* Tests switching between MSP and PSP registers.  
*
* The register-file has two separate SP registers (MSP, PSP).
*
* Test details:
* -------------
*  1) Test connections between readport A, readport B, writeport and R13
*     MSP, PSP registers.
*  2) Tests the least two significant bits of SP are always zero.
*  3) Tests TST, MSR, MRS instructions decoding.   
*
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_regfile_test2
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN VAL1
    CST_EXTERN VAL2
    CST_EXTERN VAL3
    CST_EXTERN VAL4
    CST_EXTERN VAL5
    CST_EXTERN VAL6
    CST_EXTERN VAL7
    CST_EXTERN VAL8
    
    
    /* Local defines */
    CST_SET(PRESIGNATURE, 0xF723EA23) 

    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/  
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_regfile_test2" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB 
    CST_TYPE(m0_cst_regfile_test2, function)
m0_cst_regfile_test2:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    /* Store upper R8-R11 registers */
    MOV     R1,R8
    MOV     R2,R9
    MOV     R3,R10
    MOV     R4,R11
    
    LDR     R0,=PRESIGNATURE
    PUSH    {R0-R4}     /* Store upper registers & presignature */
    
    MOV_S   R0,#0
    MOV_S   R1,#1
    MOV_S   R2,#2
    MOV_S   R5,R0
    MOV_S   R6,R0
    
    MRS     R8,CONTROL  /* Save CONTROL register */
    MRS     R9,PRIMASK  /* Save PRIMASK register */
    
    LDR     R3,=VAL1    /* MSP = 0x55555555 */
    MVN_S   R4,R3       /* PSP = 0xAAAAAAAA */
    BL      m0_cst_regfile_test2_sp_register
    
    MOV     R3,R4       /* MSP = 0xAAAAAAAA */
    MVN_S   R4,R3       /* PSP = 0x55555555 */
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL2    
    MVN_S   R4,R3       
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL3    
    MVN_S   R4,R3   
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL4
    MVN_S   R4,R3
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL5
    MVN_S   R4,R3
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL6
    MVN_S   R4,R3
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL7
    MVN_S   R4,R3
    BL      m0_cst_regfile_test2_sp_register
    
    LDR     R3,=VAL8
    MVN_S   R4,R3
    BL      m0_cst_regfile_test2_sp_register
    
    /* Update signature !! */
    POP     {R0}
    ROR_S   R0,R0
    PUSH    {R0}
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/ 
m0_cst_regfile_test2_end:
    POP     {R0-R4}
    
    MOV     R8,R1
    MOV     R9,R2
    MOV     R10,R3
    MOV     R11,R4
    
    /* Test result is returned in R0 */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
m0_cst_regfile_test2_sp_register:
    CST_OPCODE_START
    /*------------------------------------------------------------------------*/
    CST_OPCODE16(0xB672)   /* CPSID i - Disable all interrupts !!            */
    /*------------------------------------------------------------------------*/
    CST_OPCODE_END
    /**************************************************************************/
    /*                      writeport   redport A   readport B                */
    /**************************************************************************/
    /* Select Main SP */
    MSR     CONTROL,R0      
    MOV     R10,R13
    MOV     R13,R0      
    ADD     R13,R3          /*  MSP       MSP           -    */
    /* Select Process SP */
    MSR     CONTROL,R2
    MOV     R11,R13
    MOV     R13,R0      
    ADD     R13,R4          /*  PSP       PSP           -    */
    /* Select Main SP */
    MSR     CONTROL,R0
    ADD     R5,R13          /*  -          -            MSP  */
    MOV     R13,R10         /* Restore MSP !! */
    /* Select Process SP */
    MSR     CONTROL,R2        
    ADD     R6,R13          /*  -          -            PSP  */
    MOV     R13,R11         /* Restore PSP !! */
    /*------------------------------------------------------------------------*/ 
    MSR     CONTROL,R8      /* Restore CONTROL register                       */
    ISB
    MSR     PRIMASK,R9      /* Restore PRIMASK - Enable interrupts !!         */
    /*------------------------------------------------------------------------*/
    
    /* Check the least two significant bits of SP are always zero !! */
    TST     R5,R1
    BNE     m0_cst_regfile_test2_end
    TST     R5,R2
    BNE     m0_cst_regfile_test2_end
    TST     R6,R1
    BNE     m0_cst_regfile_test2_end
    TST     R6,R2
    BNE     m0_cst_regfile_test2_end
    
    /* Check MSP, PSP registers values */
    LSR_S   R3,R3,#2
    LSL_S   R3,R3,#2
    EOR_S   R5,R3
    BNE     m0_cst_regfile_test2_end
    LSR_S   R4,R4,#2
    LSL_S   R4,R4,#2
    EOR_S   R6,R4
    BNE     m0_cst_regfile_test2_end
    
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
