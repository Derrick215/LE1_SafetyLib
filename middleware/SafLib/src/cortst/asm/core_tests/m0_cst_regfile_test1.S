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
* between each port and each register
*
* The register-file has two readports and one writeport.
*
* Test details:
* -------------
*  1) Test connections between readport A, readport B, writeport and all
*     registers.
*
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_regfile_test1
    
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
    CST_SET(PRESIGNATURE, 0x119D3A3E) 

    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/  
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_regfile_test1" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB 
    CST_TYPE(m0_cst_regfile_test1, function)
m0_cst_regfile_test1:
  
    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/      
    /* Store upper R8-R12 registers */
    MOV     R1,R8
    MOV     R2,R9
    MOV     R3,R10
    MOV     R4,R11
    MOV     R5,R12
    
    LDR     R0,=PRESIGNATURE
    PUSH    {R0-R5}     /* Store upper registers & presignature */
     
    LDR     R0,=VAL1    /* Write 0x55555555 */
    BL      m0_cst_regfile_test1_write_regs
    MVN_S   R0,R0       /* Write 0xAAAAAAAA */
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL2
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL3
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL4
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL5
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL6
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL7
    BL      m0_cst_regfile_test1_write_regs
    LDR     R0,=VAL8
    BL      m0_cst_regfile_test1_write_regs
    
    /* Test passed - update signature !! */
    POP     {R0}
    ROR_S   R0,R0
    PUSH    {R0}
    PUSH    {LR}    /* To avoid problem with stack in case of error !! */
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/ 
m0_cst_regfile_test1_end:
    POP     {R0}    /* In case of error we must remove LR from stack !! */
    POP     {R0-R5}
    
    MOV     R8,R1
    MOV     R9,R2   
    MOV     R10,R3
    MOV     R11,R4
    MOV     R12,R5
    
    /* Test result is returned in R0 */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
m0_cst_regfile_test1_write_regs:
    PUSH    {LR}
    BL      m0_cst_regfile_test1_clear_regs 
    /**************************************************************************/
    /*                  writeport   redport A   readport B                    */
    /**************************************************************************/
    ADD     R1,R0       /* R1           R1          R0  */       
    CMP     R0,R1       /* -            R0          R1  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R2,R1       /* R2           R2          R1  */
    CMP     R1,R2       /* -            R1          R2  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R3,R2       /* R3           R3          R2  */
    CMP     R2,R3       /* -            R2          R3  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R4,R3       /* R4           R4          R3  */
    CMP     R3,R4       /* -            R3          R4  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R5,R4       /* R5           R5          R4  */
    CMP     R4,R5       /* -            R4          R5  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R6,R5       /* R6           R6          R5  */
    CMP     R5,R6       /* -            R5          R6  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R7,R6       /* R7           R7          R6  */
    CMP     R6,R7       /* -            R6          R7  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R8,R7       /* R8           R8          R7  */
    CMP     R7,R8       /* -            R7          R8  */
    BNE     m0_cst_regfile_test1_end                   
    ADD     R9,R8       /* R9           R9          R8  */
    CMP     R8,R9       /* -            R8          R9  */
    BNE     m0_cst_regfile_test1_end
    ADD     R10,R9      /* R10          R10         R9  */
    CMP     R9,R10      /* -            R9          R10 */
    BNE     m0_cst_regfile_test1_end
    ADD     R11,R10     /* R11          R11         R10 */
    CMP     R10,R11     /* -            R10         R11 */
    BNE     m0_cst_regfile_test1_end
    ADD     R12,R11     /* R12          R12         R11 */
    CMP     R11,R12     /* -            R11         R12 */
    BNE     m0_cst_regfile_test1_end
    ADD     R14,R12     /* R14          R14         R12 */
    CMP     R12,R14     /* -            R12         R14 */
    BNE     m0_cst_regfile_test1_end
    POP     {PC}
    
    
m0_cst_regfile_test1_clear_regs:
    PUSH    {LR}
    MOV_S   R1,#0
    MOV_S   R2,#0
    MOV_S   R3,#0
    MOV_S   R4,#0
    MOV_S   R5,#0
    MOV_S   R6,#0
    MOV_S   R7,#0
    MOV     R8,R1
    MOV     R9,R2
    MOV     R10,R3
    MOV     R11,R4
    MOV     R12,R5
    MOV     R14,R6
    POP     {PC}
    

    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
