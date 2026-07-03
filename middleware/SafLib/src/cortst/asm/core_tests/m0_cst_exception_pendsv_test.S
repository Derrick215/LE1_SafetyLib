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
* Tests triggering of PendSV interrupts.
*
******************************************************************************/

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_pendsv_test
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_store_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_restore_registers_content
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0xE3BBF6B6)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_pendsv_test" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_pendsv_test, function)
m0_cst_exception_pendsv_test:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    /* Load PRESIGNATURE to R5  */
    LDR     R5,=PRESIGNATURE
    
    /*------------------------------------------------------------------------*/
    /* Store register content                                                 */
    /*------------------------------------------------------------------------*/ 
    /* !! Don't use R6, R7 for any other purpose until CONTROL and PRIMASK are
          restored !!*/
    BL      m0_cst_store_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - start                                                           */
    /*------------------------------------------------------------------------*/
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_pendsv_test_ISR1
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    /* Before vector table is changed to the CST-own one, set R2 to
       to the expected ISR number and R0 to the expected ISR address.
       
       Content of R0 and R2 will allow determining whether interrupt was 
       triggered by CST library or by alien SW.

    !! Don't use R0, R2 for any other purpose until vector table is changed 
       to a user one. !! */
    MOV_S   R2,#0xE     /* R2 indicates that CST library will explicitly 
                           initiate an exception with IRQ number 0xE */
    LDR     R0,=m0_cst_exception_pendsv_test_ISR_addr
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    
    LDR     R3,=M0_SHPR3_REG
    LDR     R4,[R3]
    LSR_S   R4,R4,#24
    LSL_S   R4,R4,#24
    STR     R4,[R3]     /* Clear SHPR3[PRI_14] to enable possibly masked 
                           PendSV exception */
    LDR     R3,=M0_ICSR_REG
    LDR     R4,[R3]
    MOV_S   R1,#1
    LSL_S   R1,R1,#28
    ORR_S   R4,R1   /* Set ICSR[PENDSVSET] bit to initiate PendSV interrupt */
    
    CST_OPCODE_START
    CST_OPCODE16(0xB662)   /* CPSIE i */
    CST_OPCODE_END
    
    STR     R4,[R3]     /* -> Generate exception and wait... */
    
m0_cst_exception_pendsv_test_ISR_addr:
    B       .

m0_cst_exception_pendsv_test_ISR_ret_addr:    
    /*------------------------------------------------------------------------*/
    /* Restore all registers & Enable external interrupts                     */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_restore_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_pendsv_test_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5    /* -> Exit test */
    

    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/
m0_cst_exception_pendsv_test_ISR1:

    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* This is an ISR for PendSV exception which is asynchronous.
    We need to change the return address that is stored in stack:
    it points to the endless loop instruction */
    LDR     R3,=m0_cst_exception_pendsv_test_ISR_ret_addr
    STR     R3,[SP,#24]
    
    /* Rewrite stacked R2 to indicate that CST does not expect further ISR */
    MOV_S   R2,#0
    STR     R2,[SP,#8]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
                   
    CST_FILE_END
