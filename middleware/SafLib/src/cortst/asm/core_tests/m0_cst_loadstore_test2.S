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

/*******************************************************************************
* Test summary:
* -------------
*
* 1) Tests Load Store Unit
* 2) Tests the following decoders:
*   - 16-bit load-store format 2 decoder
*   - 16-bit load-store format 3 decoder
*   - 16-bit load-store format 4 decoder
*
* Test details:
* -------------
* Tests the Load Store Unit by loading and storing 6 different data patterns 
* to 2 different memory locations. 
* 
* Covers STR/LDR, STRB/LDRB, STRH/LDRH(register) instructions decoding 
* as well as logic processing its '<Rt>', '<Rn>' and '<Rm>' fields.
*
* Covers STR/LDR(SP plus imm8) instructions decoding as well as logic 
* processing its '<Rt>' and '<imm8>' fields.
*******************************************************************************/  

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_loadstore_test2

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_EXTERN CST_RAM_TARGET0
    CST_EXTERN CST_RAM_TARGET1

    CST_EXTERN VAL4
    CST_EXTERN VAL5
    CST_EXTERN VAL6
    CST_EXTERN VAL7

    CST_SET(PRESIGNATURE, 0xF3668954)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_loadstore_test2" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_loadstore_test2, function)
m0_cst_loadstore_test2:

    PUSH   {R4-R7,R14}
    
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
    BL      m0_cst_loadstore_test2_clear_target_memory
    /* Store CST_RAM_TARGET0 address to R9 and clear this memory area */
    LDR     R7,=CST_RAM_TARGET1
    MOV     R9,R7
    BL      m0_cst_loadstore_test2_clear_target_memory
    /* Store current SP */
    MOV     R10,SP
    
    /*------------------------------------------------------------------------*/
    /* Test - start                                                           */
    /*------------------------------------------------------------------------*/
    /**************************************************************************
    * Instructions:
    *   - STRB  (register)  Encoding T1 (16-bit)
    *   - LDRB  (register)  Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be used by Load Store Unit */
    LDR     R2,=VAL4
    MVN_S   R5,R2       /* Add inverted VAL4 */
     
    /* Prepare addresses and offsets  */
    MOV     R0,R8       /* CST_RAM_TARGET0 */
    MOV     R7,R9       /* CST_RAM_TARGET1 */
    SUB_S   R0,R0,R2    /* Subtract offset from address */
    SUB_S   R7,R7,R5    /* Subtract offset from address */
    
    /* -- Store data (Byte) -- */
    STRB    R2,[R0,R2]  /* Decoder: Rt=0b010 Rn=0b000 Rm=0b010 */
    STRB    R5,[R7,R5]  /* Decoder: Rt=0b101 Rn=0b111 Rm=0b101 */
    DSB
    
    /* -- Load data (Byte) -- */
    LDRB    R3,[R2,R0]   /* Decoder: Rt=0b011 Rn=0b010 Rm=0b000 */
    LDRB    R4,[R5,R7]   /* Decoder: Rt=0b100 Rn=0b101 Rm=0b111 */
    
    /* We need to check that only 1-Byte was Stored and Loaded */
    MOV     R6,R8
    MOV     R7,R9
    LDR     R6,[R6]
    LDR     R7,[R7]
    MOV_S   R0,#0xFF
    MVN_S   R0,R0   /* 0xFFFFFF00 */
    EOR_S   R6,R0
    EOR_S   R7,R0
    CMP     R3,R6
    BNE     m0_cst_loadstore_test2_err1
    CMP     R4,R7
    BNE     m0_cst_loadstore_test2_err1
    
    /**************************************************************************
    * Instructions:
    *   - STRH (register)  Encoding T1 (16-bit)
    *   - LDRH (register)  Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be used by Load Store Unit */
    LDR     R3,=VAL5
    MVN_S   R4,R3       /* Add inverted VAL5 */
    
    /* Prepare addresses and offsets  */
    MOV     R6,R8       /* CST_RAM_TARGET0 */
    MOV     R1,R9       /* CST_RAM_TARGET1 */
    SUB_S   R6,R6,R3    /* Subtract offset from address */
    SUB_S   R1,R1,R4    /* Subtract offset from address */
    
    /* -- Store data (Halfword) -- */
    STRH    R3,[R6,R3]  /* Decoder: Rt=0b011 Rn=0b110 Rm=0b011 */    
    STRH    R4,[R1,R4]  /* Decoder: Rt=0b100 Rn=0b001 Rm=0b100 */
    DSB
    
    /* -- Load data (Halfword) -- */
    LDRH    R0,[R3,R6]  /* Decoder: Rt=0b000 Rn=0b011 Rm=0b110 */
    LDRH    R7,[R4,R1]  /* Decoder: Rt=0b111 Rn=0b100 Rm=0b001 */
    
    /* We need to check data */
    MOV     R6,R8
    MOV     R5,R9
    LDR     R6,[R6]
    LDR     R5,[R5]
    LDR     R2,=0xFFFF0000
    EOR_S   R6,R2
    EOR_S   R5,R2
    CMP     R0,R6
    BNE     m0_cst_loadstore_test2_err1
    CMP     R7,R5
    BNE     m0_cst_loadstore_test2_err1
      
    /**************************************************************************
    * Instructions: 
    *   - STR (register)   Encoding T1 (16-bit)
    *   - LDR (register)   Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be stored and loaded */
    LDR     R0,=VAL6
    MVN_S   R7,R0       /* Add inverted VAL6 */
    
    /* Prepare addresses and offsets  */
    MOV     R2,R8       /* CST_RAM_TARGET0 */
    MOV     R5,R9       /* CST_RAM_TARGET1 */
    SUB_S   R2,R2,R0    /* Subtract offset from address */
    SUB_S   R5,R5,R7    /* Subtract offset from address */
    
    /* -- Store data -- */
    STR     R0,[R2,R0]   /* Decoder: Rt=0b000 Rn=0b010 Rm=0b000 */
    STR     R7,[R5,R7]   /* Decoder: Rt=0b111 Rn=0b101 Rm=0b111 */
    DSB
    
    /* -- Load data -- */
    LDR     R1,[R0,R2]   /* Decoder: Rt=0b001 Rn=0b000 Rm=0b010 */
    LDR     R6,[R7,R5]   /* Decoder: Rt=0b110 Rn=0b111 Rm=0b101 */
    
    /* We need to check data */
    CMP     R1,R0
    BNE     m0_cst_loadstore_test2_err1
    CMP     R6,R7
    BNE     m0_cst_loadstore_test2_err1
    
    /*************************************************************************** 
     Internal error label to avoid compiler branch optimization.
     Some compilers may replace long conditional branch with two branches !!
     Example: 
        BNE  <test_end_label>
     Repaced with:
        BEQ  <code continue address>
        B    <test_end_label>
    ***************************************************************************/
    B       m0_cst_loadstore_test2_cont1
m0_cst_loadstore_test2_err1:    
    B       m0_cst_loadstore_test2_failed
    
m0_cst_loadstore_test2_cont1:    
    /**************************************************************************
    * Instructions: 
    *   - LDRSH (register)   Encoding T1 (16-bit)
    ***************************************************************************/
    LDR     R3,=0xFFFF7FFF  /* Clear Sign-extend bit */
    MOV     R2,R8   /* CST_RAM_TARGET0 */
    MOV     R5,R9   /* CST_RAM_TARGET1 */
    
    /* Prepare data which will be stored to memory */
    AND_S   R1,R3   /* Ensure Sign-extend bit15 is always cleared */
    MVN_S   R6,R1   /* Ensure Sign-extend bit15 is always set */
    LSR_S   R3,R3,#16
    MVN_S   R4,R3
    ORR_S   R1,R4   /* Ensure Upper 16Bits are always set */
    AND_S   R6,R3   /* Ensure Upper 16Bits are always cleared */
    STR     R1,[R2] 
    STR     R6,[R5] 
    DSB
   
    SUB_S   R2,R2,R3    /* Subtract offset from address */
    SUB_S   R5,R5,R4    /* Subtract offset from address */
    EOR_S   R1,R3       /* Add inverted expected value into the dest. reg. */
    EOR_S   R6,R3       /* Add inverted expected value into the dest. reg. */
    
    /* -- Load Signed Extended Data (Halfword) -- */
    /* Expected value R1=0x00002CE0 */
    /* Expected value R6=0xFFFFD31F */
    LDRSH   R1,[R2,R3]  /* Decoder: Rt=0b001 Rn=0b010 Rm=0b011 */   
    LDRSH   R6,[R5,R4]  /* Decoder: Rt=0b110 Rn=0b101 Rm=0b100 */  
    
    /* We need to check data */
    EOR_S   R1,R6
    MVN_S   R1,R1
    BNE     m0_cst_loadstore_test2_failed
    
    /**************************************************************************
    * Instructions:
    *   - LDRSB (register)   Encoding T1 (16-bit)
    ***************************************************************************/
    MOV_S   R3,#0x80
    MVN_S   R3,R3   /* 0xFFFFFF7F - Clear Sign-extend bit */
    MOV     R2,R8   /* CST_RAM_TARGET0 */
    MOV     R5,R9   /* CST_RAM_TARGET1*/
    
    /* Prepare data which will be stored to memory */
    MVN_S   R1,R6
    AND_S   R1,R3   /* Ensure Sign-extend bit7 is always cleared */
    MVN_S   R6,R1   /* Ensure Sign-extend bit7 is always set */
    MVN_S   R1,R6
    LSR_S   R3,R3,#24
    MVN_S   R4,R3
    ORR_S   R1,R4   /* Ensure Upper 24Bits are always set */
    AND_S   R6,R3   /* Ensure Upper 24Bits are always cleared */
    STR     R1,[R2]
    STR     R6,[R5]
    DSB
    
    SUB_S   R2,R2,R3   /* Subtract offset from address */
    SUB_S   R5,R5,R4   /* Subtract offset from address */
    EOR_S   R1,R3   /* Add inverted expected value into the destination reg. */
    EOR_S   R6,R3   /* Add inverted expected value into the destination reg. */
    
    /* -- Load Signed Extended Data (Byte) -- */
    LDRSB   R0,[R3,R2]  /* Decoder: Rt=0b000 Rn=0b011 Rm=0b010 */
    LDRSB   R7,[R4,R5]  /* Decoder: Rt=0b111 Rn=0b100 Rm=0b101 */
    
    /* We need to check data */
    EOR_S   R0,R7
    MVN_S   R0,R0
    BNE     m0_cst_loadstore_test2_failed
   
    /**************************************************************************
    * Instructions:
    *   - STR (SP,imm8) Encoding T2 (16-bit) 
    *   - LDR (SP,imm8) Encoding T2 (16-bit)
    ***************************************************************************/
    LDR     R2,=VAL7
    MVN_S   R5,R2
    MRS     R1,PRIMASK  /* Save PRIMASK register */
    
    CST_OPCODE_START
    CST_OPCODE16(0xB672)   /* CPSID i  !! Disable interrupts !! */
    CST_OPCODE_END
    
    /* prepare SP offset */
    SUB     SP,#4    /* We have to preserve R5 value on stack !! */
    SUB     SP,#204  /* Subtract offset from stack */
    /* -- Store data -- */
    STR     R2,[SP,#204]    /* Decoder: Rt=0b010 imm8=0b00110011 */
    
    /* prepare SP offset */
    SUB     SP,#4
    SUB     SP,#136
    /* -- Store data -- */
    STR     R5,[SP,#340]    /* Decoder: Rt=0b101 imm8=0b01010101 */
    
    /* prepare SP offset */
    SUB     SP,#340
    /* -- Load data -- */
    LDR     R4,[SP,#680]    /* Decoder: Rt=0b100 imm8=0b10101010 */
    
    /* prepare SP offset */
    ADD     SP,#4
    SUB     SP,#136
    /* -- Load data -- */
    LDR     R3,[SP,#816]    /* Decoder: Rt=0b011 imm8=0b11001100 */ 
    
    MOV     SP,R10  /* Restore stack !! */  
    MSR     PRIMASK,R1   /*!! Enable interrupts !! */
    
    /* We need to check data */
    CMP     R2,R3
    BNE     m0_cst_loadstore_test2_failed
    CMP     R5,R4
    BNE     m0_cst_loadstore_test2_failed
   
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
    /* We need to restore R5 which contains PRESIGNATURE. */
    POP     {R5} 
 m0_cst_loadstore_test2_end:
    /* We need to restore R8,R9,R10 registers */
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
m0_cst_loadstore_test2_failed:
    /* Test failed - we need to destroy PRESIGNATURE in R5 */
    POP     {R5}
    MVN_S   R5,R5
    B       m0_cst_loadstore_test2_end
    
    
m0_cst_loadstore_test2_clear_target_memory:
    EOR_S   R1,R1   /* Clear R1 */
    MVN_S   R1,R1
    STR     R1,[R7]   
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
