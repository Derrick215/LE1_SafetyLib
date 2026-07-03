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

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_store_registers_content
    CST_EXPORT m0_cst_store_isr_registers_content
    CST_EXPORT m0_cst_restore_registers_content
    CST_EXPORT m0_cst_set_cst_interrupt_vector_table
    CST_EXPORT m0_cst_set_user_interrupt_vector_table
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_user_VTOR
    CST_EXTERN m0_cst_accumulated_signature
    CST_EXTERN m0_cst_fault_inject_value
    CST_EXTERN m0_cst_VTABLE
    CST_EXTERN m0_cst_nvic_registers_dump
    CST_EXTERN m0_cst_scb_registers_dump
    
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    CST_THUMB
    CST_TYPE(m0_cst_store_registers_content, function)
    CST_TYPE(m0_cst_store_isr_registers_content, function)
m0_cst_store_registers_content:
    
    /* Store SHPR2 and SHPR3 registers */
    LDR     R1,=m0_cst_scb_registers_dump
    LDR     R3,=M0_SHPR2_REG
    LDR     R4,[R3]
    STR     R4,[R1,#0]  /* Store SHPR2 */
    LDR     R3,=M0_SHPR3_REG
    LDR     R4,[R3]
    STR     R4,[R1,#4]  /* Store SHPR3 */

m0_cst_store_isr_registers_content:
    /* Store VTOR register */
    LDR     R3,=M0_VTOR_REG
    LDR     R1,[R3]     /* Load current (user) content of VTOR to R1 */
    LDR     R4,=m0_cst_user_VTOR
    STR     R1,[R4]     /* Store R1 to m0_cst_user_VTOR variable */    
    
    MRS     R6,CONTROL  /* Store CONTROL register */
    MRS     R7,PRIMASK  /* Store PRIMASK register */
    
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /* Store NVIC ISER register */
    LDR     R1,=m0_cst_nvic_registers_dump
    LDR     R3,=M0_NVIC_ISER_REG
    LDR     R4,[R3]
    STR     R4,[R1,#0]
    #endif
    
    BX      LR
    
 
    /*------------------------------------------------------------------------*/
    CST_TYPE(m0_cst_restore_registers_content, function)
    CST_TYPE(m0_cst_set_user_interrupt_vector_table, function)
m0_cst_restore_registers_content:

    /* Restore SHPR registers */ 
    LDR     R3,=m0_cst_scb_registers_dump
    LDR     R1,=M0_SHPR2_REG
    LDR     R4,[R3,#0]
    STR     R4,[R1] /* Restore SHPR2 */
    LDR     R1,=M0_SHPR3_REG
    LDR     R4,[R3,#4]
    STR     R4,[R1] /* Restore SHPR3 */
    
m0_cst_set_user_interrupt_vector_table:
    /* Restore user interrupt vector table */
    LDR     R3,=m0_cst_user_VTOR  
    LDR     R4,[R3]                /* Load R4 with content of user_VTOR variable */
    LDR     R3,=M0_VTOR_REG        
    STR     R4,[R3]                /* Restore user content of VTOR from R4 */
    DSB     /* Ensures Vector table is replaced */
    
    MSR     CONTROL,R6  /* Restore CONTROL register */
    ISB
    MSR     PRIMASK,R7  /* Restore PRIMASK register */
    
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /* Enable external interrupts */
    LDR     R3,=m0_cst_nvic_registers_dump
    LDR     R1,=M0_NVIC_ISER_REG
    LDR     R3,[R3,#0]
    STR     R3,[R1]
    #endif
    
    BX      LR
    
    
    /*------------------------------------------------------------------------*/
    CST_TYPE(m0_cst_set_cst_interrupt_vector_table, function)
m0_cst_set_cst_interrupt_vector_table:

    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /* Disable interrupts */
    LDR     R3,=M0_NVIC_ICER_REG
    LDR     R1,[R3]
    STR     R1,[R3] /* Disable external interrupts in NVIC */
    DSB
    #endif
    
    /* Switch stack to MSP */
    MOV_S   R1,#0
    MSR     CONTROL,R1  
    
    /* Replace user interrupt vector table with the CST-specific one */
    LDR     R3,=M0_VTOR_REG
    LDR     R1,=m0_cst_VTABLE
    STR     R1,[R3]     /* Store m0_cst_VTABLE address to the VTOR register */
    
    BX      LR
        

    CST_ALIGN_BYTES_4
    CST_LTORG
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_FILE_END
