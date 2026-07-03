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
* Tests triggering of NMI interrupts.
* Tests NMI exception priority level (trigger NMI from HardFault).
* Tests Privileged/Unprivileged mode.
* Tests registers storing/restoring on exception entry/exit.
* Tests exception return to Thread mode using both PSP and MSP.
*
******************************************************************************/

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_nmi_test
    
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_store_isr_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_set_user_interrupt_vector_table
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0x2262509C)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_nmi_test" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_nmi_test, function)
m0_cst_exception_nmi_test:

    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    LDR     R5,=PRESIGNATURE
    
    /*------------------------------------------------------------------------*/
    /* Store register content                                                 */
    /*------------------------------------------------------------------------*/
    /* !! Don't use R6, R7 for any other purpose until CONTROL and PRIMASK are
          restored !!*/
    BL      m0_cst_store_isr_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - start                                                           */
    /*------------------------------------------------------------------------*/
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_nmi_test_ISR1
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
    MOV_S   R2,#3   /* R2 indicates that CST library will explicitly 
                       initiate an exception with IRQ number 0x3 */
    LDR     R0,=m0_cst_exception_nmi_test_ISR1_addr
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    
    /* Store PSP addresses to stack - We are using MSP stack !!*/
    MRS     R1,PSP
    PUSH    {R1}
    
    CST_OPCODE_START
    /* Disable ISRs - NMI and HardFault shall work !! */
    CST_OPCODE16(0xB672)   /* CPSID i */
    
    /* Set PSP to the same address as MSP */
    CST_OPCODE16(0xF38D)   /* MSR     PSP,R13 */
    CST_OPCODE16(0x8809)
    CST_OPCODE_END
    
    /* Ensure stack is double word aligned before exception is triggered !!
       Note, in Cortex-M0+ processors, CCR.STKALIGN is fixed to 1. So it 
       always enforce 8 byte stack alignment for exception stack frames. */
    MOV     R1,R13
    MOV_S   R3,#7
    BIC_S   R1,R3
    MOV     R13,R1
    
    /* Allocate space on stack for next exception stack frame. 
       We have to set MSP address to be the same as PSP after the exception 
       is triggered. */
    SUB     R13,#0x20
    
    MOV_S   R1,#1 
    LSL_S   R1,R1,#31
    LDR     R3,=M0_ICSR_REG
    LDR     R4,[R3]
    ORR_S   R4,R1   /* Set ICSR[NMIPENDSET] bit to initiate a NMI interrupt */
    
    
    /* Define Thread mode privilege level and used stack */
    MSR     CONTROL,R2  /* R2=3 => Unprivileged mode, PSP stack !! */
    ISB     /* Ensures that subsequent instructions are fetched with 
               correct privileged level. */
    
    /* We are in the Thread uprivileged mode now. Access to the PRIMASK 
       register shall be ignored !! This will be checked later in ISR1 
       because access to PRIMASK is ignored here. */
    CST_OPCODE_START
    CST_OPCODE16(0xB662)   /* CPSIE i - Try to enable */
    CST_OPCODE_END
    
    /* We are in the Thread uprivileged mode now. Access to the ICSR register 
       shall be forbidden => HardFault exception */
m0_cst_exception_nmi_test_ISR1_addr:    
    STR     R4,[R3] /* -> Generate NMI or HardFault exception ! */
    
m0_cst_exception_nmi_test_ISR2_addr:
m0_cst_exception_nmi_test_ISR3_addr:
    B       .

m0_cst_exception_nmi_test_ISR1_3_ret_addr:
    POP     {R1}
    /* Restore PSP address */
    MSR     PSP,R1
    
    /* Destroy signature in case of CONTROL<>0 */
    MRS     R1,CONTROL
    ROR_S   R5,R1
 
    /*------------------------------------------------------------------------*/
    /* Restore interrupt vector table & Enable external interrupts            */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_nmi_test_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5        
    LDR     R5,=m0_cst_test_tail_end
    BX      R5  /* -> Exit test */
    
    
    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/
m0_cst_exception_nmi_test_ISR1:

    MOV_S   R1,#1
    ROR_S   R5,R1   /* !! Update signature !! */
    
    /* Check whether interrupts were not enabled in the Unprivileged Mode
       and update signature !! */
    MRS     R2,PRIMASK
    ROR_S   R5,R2
    
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R2,=m0_cst_exception_nmi_test_ISR2
    ORR_S   R2,R1   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R1,=m0_cst_ISR_address
    STR     R2,[R1]
    
    ADD_S   R0,#2   /* Update expected ISR2 address */
    MOV_S   R2,#2   /* R2 indicates that CST library will explicitly 
                       initiate an exception with IRQ number 0x2 */
                       
    LDR     R3,[SP,#12] /* Load address of the ICSR register from stack ! */     
    MOV_S   R1,#0
    
    ADD     R1,PC       /* Add to R1 ISR2 return address !! */
    
    /* Branch and trigger ISR2 */
    /* We are in the Handler mode, which is always privileged even if
       CONTROL=1. Access to the ICSR register shall work now and NMI
       exception triggering shall be possible now. */
    B       m0_cst_exception_nmi_test_ISR1_addr

m0_cst_exception_nmi_test_ISR2_ret_addr:
    
    /* Both R0, R2 registers were restored from stack here within ISR2 return.
       R0 and R2 now contain expected ISR3 address and vector number.
       Write these values to stack to ensure that R0 and R2 will contain 
       expected values after ISR1 return and just before ISR3 is triggered. */
    MOV     R3,SP
    STMIA   R3!,{R0,R1,R2}
    
    /* Destroy R2, it will be restored from stack within ISR1 return !! */ 
    MOV     R2,LR
    
    /* Define Thread mode privilege level */
    MOV_S   R3,#0   
    MSR     CONTROL,R3  /* 0 = Privileged */ 
    /* ISB instruction is not needed, we are in Hadler mode which is 
       privileged. */
    
    BX      R2  
    

m0_cst_exception_nmi_test_ISR2:
    
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R2,=m0_cst_exception_nmi_test_ISR3
    MOV_S   R3,#1
    ORR_S   R2,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R2,[R3]
    
    /* Update return address which is on stack for return back to the 
       ISR1 label "m0_cst_exception_nmi_test_ISR2_ret_addr" */
    ADD     R0,SP,#4
    LDR     R1,[R0]
    ADD     R0,SP,#24
    STR     R1,[R0]
    
    MOV     R12,LR   /* Destroy R12, it will be restored from stack !! */ 
    BX      R12


m0_cst_exception_nmi_test_ISR3:
    
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* We need to change the return address that is stored in stack:
       it points to error instruction */
    LDR     R3,=m0_cst_exception_nmi_test_ISR1_3_ret_addr
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    /* Return back to the Thread mode using MSP !! */
    MOV     R0,LR       /* Destroy R0, it will be restored from stack !! */ 
    SUB_S   R0,R0,#4    /* 0xFFFFFFF9 = 0xFFFFFFFD - 4  */
    BX      R0
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
