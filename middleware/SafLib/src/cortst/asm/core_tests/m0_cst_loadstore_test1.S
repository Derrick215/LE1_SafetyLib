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
* 2) Tests the following decoders:
*   - 16-bit load-store format 0 (1a) decoder
*   - 16-bit load-store format 0 (1b) decoder
*
* Test details:
* -------------
* Tests the Load Store Unit by loading and storing 6 different data patterns 
* into 2 different memory locations. 
* 
* Covers STR/LDR(immediate), STRB/LDRB(immediate), STRH/LDRH(immediate) 
* instructions decoding as well as logic processing its 
* '<Rt>', '<Rn>' and '<imm5>' fields.
******************************************************************************/

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_loadstore_test1

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    
    CST_EXTERN CST_RAM_TARGET0
    CST_EXTERN CST_RAM_TARGET1

    CST_EXTERN VAL1
    CST_EXTERN VAL2
    CST_EXTERN VAL3

    CST_SET(PRESIGNATURE, 0x6B8D4B1D)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_loadstore_test1" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_loadstore_test1, function)
m0_cst_loadstore_test1:

    PUSH   {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    /* Store R8,R9 to stack */
    MOV     R0,R8
    MOV     R1,R9
    PUSH    {R0,R1}
    
    LDR     R5,=PRESIGNATURE
    
    /* Store R5 to stack - R5 will be used for testing purposes */
    PUSH    {R5}
    
    /* Store CST_RAM_TARGET0 address to R8 and clear this memory area */
    LDR     R7,=CST_RAM_TARGET0
    MOV     R8,R7
    BL      m0_cst_loadstore_test1_clear_target_memory
    /* Store CST_RAM_TARGET0 address to R9 and clear this memory area */
    LDR     R7,=CST_RAM_TARGET1
    MOV     R9,R7
    BL      m0_cst_loadstore_test1_clear_target_memory
    
    /**************************************************************************
    *   - STRB (immediate)   Encoding T1 (16-bit)
    *   - LDRB (immediate)   Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be used by Load Store Unit */
    LDR     R2,=VAL1
    MVN_S   R5,R2       /* Add inverted VAL1 */
     
    /* Prepare addresses and offsets  */
    MOV     R0,R8       /* CST_RAM_TARGET0 */
    MOV     R7,R9       /* CST_RAM_TARGET1 */
    SUB_S   R0,#0x07    /* CST_RAM_TARGET0 - #0x07 */
    SUB_S   R7,#0x1C    /* CST_RAM_TARGET1 - #0x1C */
    MOV     R1,R8       /* CST_RAM_TARGET0 */
    MOV     R6,R9       /* CST_RAM_TARGET1 */
    SUB_S   R1,#0x19    /* CST_RAM_TARGET0 - #0x19 */
    SUB_S   R6,#0x06    /* CST_RAM_TARGET1 - #0x06 */
    
    /* -- Store data -- */
    STRB    R2,[R0,#0x07]   /* Decoder: Rt=0b010 Rn=0b000 imm5=0b00111 */
    STRB    R5,[R7,#0x1C]   /* Decoder: Rt=0b101 Rn=0b111 imm5=0b11100 */
    DSB
    
    /*-- Load data -- */
    LDRB    R3,[R1,#0x19]   /* Decoder: Rt=0b011 Rn=0b001 imm5=0b11001 */
    LDRB    R4,[R6,#0x06]   /* Decoder: Rt=0b100 Rn=0b110 imm5=0b00110 */
    
    /* We need to check data */
    MOV     R6,R8
    MOV     R7,R9
    LDR     R6,[R6]
    LDR     R7,[R7]
    LDR     R0,=0xFFFFFF00
    EOR_S   R6,R0
    EOR_S   R7,R0
    CMP     R3,R6
    BNE     m0_cst_loadstore_test1_failed
    CMP     R4,R7
    BNE     m0_cst_loadstore_test1_failed
      
    /**************************************************************************
    *   - STRH (immediate)   Encoding T1 (16-bit)
    *   - LDRH (immediate)   Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be used by Load Store Unit */
    LDR     R3,=VAL2
    MVN_S   R4,R3       /* Add inverted VAL2 */
    
     /* Prepare addresses and offsets  */
    MOV     R2,R8       /* CST_RAM_TARGET0 */
    MOV     R5,R9       /* CST_RAM_TARGET1 */
    SUB_S   R2,#0x1E    /* CST_RAM_TARGET0 - #0x1E */
    SUB_S   R5,#0x20    /* CST_RAM_TARGET1 - #0x20 */
    MOV     R6,R8       /* CST_RAM_TARGET0 */
    MOV     R1,R9       /* CST_RAM_TARGET1 */
    SUB_S   R6,#0x1C    /* CST_RAM_TARGET0 - #0x19 */
    SUB_S   R1,#0x22    /* CST_RAM_TARGET1 - #0x22 */
    
    STRH    R3,[R2,#0x1E]   /* Decoder: Rt=0b011 Rn=0b010 imm5=0b01111 */    
    STRH    R4,[R5,#0x20]   /* Decoder: Rt=0b100 Rn=0b101 imm5=0b10000 */
    DSB
    
    LDRH    R0,[R6,#0x1C]   /* Decoder: Rt=0b000 Rn=0b110 imm5=0b01110 */
    LDRH    R7,[R1,#0x22]   /* Decoder: Rt=0b111 Rn=0b001 imm5=0b10001 */
    
    /* We need to check data */
    MOV     R6,R8
    MOV     R5,R9
    LDR     R6,[R6]
    LDR     R5,[R5]
    LDR     R2,=0xFFFF0000
    EOR_S   R6,R2
    EOR_S   R5,R2
    CMP     R0,R6
    BNE     m0_cst_loadstore_test1_failed
    CMP     R7,R5
    BNE     m0_cst_loadstore_test1_failed
    
    /**************************************************************************
    * Instructions: 
    *   - STR (immediate)   Encoding T1 (16-bit)
    *   - LDR (immediate)   Encoding T1 (16-bit)
    ***************************************************************************/
    /* Prepare data to be stored and loaded */
    LDR     R0,=VAL3
    MVN_S   R7,R0       /* Add inverted VAL3 */
    
    /* Prepare addresses and offsets  */
    MOV     R2,R8       /* CST_RAM_TARGET0 */
    MOV     R5,R9       /* CST_RAM_TARGET1 */
    SUB_S   R2,#0x54    /* CST_RAM_TARGET0 - #0x54 (0x15*4Bytes) */
    SUB_S   R5,#0x28    /* CST_RAM_TARGET1 - #0x28 (0x0A*4Bytes) */
    MOV     R3,R8       /* CST_RAM_TARGET0 */
    MOV     R4,R9       /* CST_RAM_TARGET1 */
    SUB_S   R3,#0x4C    /* CST_RAM_TARGET0 - #0x4C (0x13*4Bytes) */
    SUB_S   R4,#0x30    /* CST_RAM_TARGET1 - #0x30 (0x0C*4Bytes) */
    
    /* -- Store data -- */
    STR     R0,[R2,#0x54]   /* Decoder: Rt=0b000 Rn=0b010 imm5=0b10101 */
    STR     R7,[R5,#0x28]   /* Decoder: Rt=0b111 Rn=0b101 imm5=0b01010 */
    DSB
    
    /* -- Load data -- */
    LDR     R1,[R3,#0x4C]   /* Decoder: Rt=0b001 Rn=0b011 imm5=0b10011 */
    LDR     R6,[R4,#0x30]   /* Decoder: Rt=0b110 Rn=0b100 imm5=0b01100 */
    
    /* We need to check data */
    CMP     R0,R1
    BNE     m0_cst_loadstore_test1_failed
    CMP     R6,R7
    BNE     m0_cst_loadstore_test1_failed
    
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/  
    /* We need to restore R5 which contains PRESIGNATURE. */
    POP     {R5} 
 m0_cst_loadstore_test1_end:
    /* We need to restore R8, R9 registers */
    POP     {R0,R1}
    MOV     R8,R0
    MOV     R9,R1
    /* Test result is returned in R0, according to the conventions */
    MOV     R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5

    /*------------------------------------------------------------------------*/
    /* Test - error                                                           */
    /*------------------------------------------------------------------------*/
m0_cst_loadstore_test1_failed:
    /* Test failed - we need to destroy PRESIGNATURE in R5 */
    POP     {R5}
    EOR_S   R5,R5
    B       m0_cst_loadstore_test1_end
    
    
m0_cst_loadstore_test1_clear_target_memory:
    EOR_S   R1,R1   /* Clear R1 */
    MVN_S   R1,R1
    STR     R1,[R7]
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
