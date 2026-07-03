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
* - Test extract SXTB, SXTH, UXTB, UXTH operations
* - Test reverse REV, REV16, REVSH operations 
* - Test decoding of extract and reverse instructions
* 
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_alu_test4

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_SET(PRESIGNATURE, 0x76FB6F51)
    
    CST_SET(VAL32, 0x7BBD2764)
    CST_SET(VAL32REV, 0x6427BD7B)
    CST_SET(VAL32REV16, 0xBD7B6427)
    CST_SET(VAL32REVSH0, 0x00006427)
    CST_SET(VAL32REVSH1, 0xFFFF9BD8)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_alu_test4" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_alu_test4, function)
m0_cst_alu_test4:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R0,=PRESIGNATURE
    
    
    /*------------------------------------------------------------------------*/
    /* SXTB                                                                   */   
    /*------------------------------------------------------------------------*/
    LDR     R1,=VAL32
    MVN_S   R2,R1   /* Load inverted value */
   
    SXTB    R4,R1
    LSL_S   R6,R1,#24
    ASR_S   R6,R6,#24
    CMP     R4,R6
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R4   /* Update signature !! */
    
    SXTB    R5,R2
    LSL_S   R6,R2,#24
    ASR_S   R6,R6,#24
    CMP     R5,R6
    BNE     m0_cst_alu_test4_end 
    
    EOR_S   R0,R5   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* SXTH                                                                   */   
    /*------------------------------------------------------------------------*/
    MOV     R4,R1
    MVN_S   R5,R4   /* Load inverted value */
    
    SXTH    R2,R4
    LSL_S   R6,R4,#16
    ASR_S   R6,R6,#16
    CMP     R2,R6
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R2   /* Update signature !! */
    
    SXTH    R3,R5
    LSL_S   R6,R5,#16
    ASR_S   R6,R6,#16
    CMP     R3,R6
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R3   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* UXTB                                                                   */   
    /*------------------------------------------------------------------------*/
    MOV     R5,R0   /* Add signature to R5 !! */
    MOV     R0,R4
    MVN_S   R3,R0   /* Load inverted value */
    
    UXTB    R6,R0
    LSL_S   R2,R0,#24
    LSR_S   R2,R2,#24
    CMP     R6,R2
    
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R5,R6   /* Update signature !! */
    
    UXTB    R7,R3
    LSL_S   R2,R3,#24
    LSR_S   R2,R2,#24
    CMP     R7,R2
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R5,R7   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* UXTH                                                                   */   
    /*------------------------------------------------------------------------*/
    MOV     R6,R0
    MVN_S   R7,R6   /* Load inverted value */
    
    UXTH    R0,R6
    LSL_S   R2,R6,#16
    LSR_S   R2,R2,#16
    CMP     R0,R2
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R5,R0   /* Update signature !! */
    
    UXTH    R1,R7
    LSL_S   R2,R7,#16
    LSR_S   R2,R2,#16
    CMP     R1,R2
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R5,R1   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* REV                                                                    */   
    /*------------------------------------------------------------------------*/
    MOV     R0,R5   /* Add signature to R0 */
    LDR     R3,=VAL32REV
    
    CST_OPCODE_START
    CST_OPCODE16(0xBA35)   /* REV R5,R6=VAL32 */
    CST_OPCODE_END
    CMP     R5,R3
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R5   /* Update signature !! */
    
    CST_OPCODE_START
    CST_OPCODE16(0xBA2A)   /* REV R2,R5=VAL32REV */
    CST_OPCODE_END
    CMP     R2,R6
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R2   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* REV16                                                                  */     
    /*------------------------------------------------------------------------*/
    LDR     R7,=VAL32REV16
    CST_OPCODE_START
    CST_OPCODE16(0xBA66)   /* REV16 R6,R4=VAL32 */
    CST_OPCODE_END
    CMP     R6,R7
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R6   /* Update signature !! */
    
    CST_OPCODE_START
    CST_OPCODE16(0xBA71)   /* REV16 R1,R6=VAL32REV16 */
    CST_OPCODE_END
    CMP     R1,R4
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R1   /* Update signature !! */
    
    /*------------------------------------------------------------------------*/
    /* REVSH                                                                  */   
    /*------------------------------------------------------------------------*/
    LDR     R4,=VAL32REVSH0
    CST_OPCODE_START
    CST_OPCODE16(0xBACF)   /* REVSH R7,R1=VAL32 */
    CST_OPCODE_END
    CMP     R7,R4
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R7   /* Update signature !! */
    MOV     R5,R0   /* Add signature to R5 !! */
    
    MVN_S   R3,R2
    LDR     R6,=VAL32REVSH1
    CST_OPCODE_START
    CST_OPCODE16(0xBAD8)   /* REVSH R0,R3 */
    CST_OPCODE_END
    CMP     R0,R6
    BNE     m0_cst_alu_test4_end
    
    EOR_S   R0,R5   /* Update signature !! */
    
   
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
 m0_cst_alu_test4_end:
    /* Test result is returned in R0, according to the conventions */
    LDR     R5,=m0_cst_test_tail_end
    BX      R5
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
