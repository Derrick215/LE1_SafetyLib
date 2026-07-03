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
* Tests triggering of HardFault exceptions. 
* - Unaligned memory access (ISR1)
* - Attempt to execute an instruction when EPSR.T==0 (ISR2)
* - SVCall escalation when PRIMASK.PM=1 (ISR3)
* 
* Tests return to Thread mode using PSP.
*
******************************************************************************/

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_hardfault_test2

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_store_isr_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_set_user_interrupt_vector_table
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0x13DDDC5F)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_hardfault_test2" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_hardfault_test2, function)
m0_cst_exception_hardfault_test2:
    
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
    LDR     R4,=m0_cst_exception_hardfault_test2_ISR1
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
                       initiate an exception with IRQ number 3 */
    LDR     R0,=m0_cst_exception_hardfault_test2_ISR_addr1
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
                       
m0_cst_exception_hardfault_test2_ISR_addr1:
    /* !! Due to the fact that R2=3 access to the memory is UNALIGNED !! */
    LDR     R3,[R0,R2]  /* -> Generate exception ! */ 
                           

m0_cst_exception_hardfault_test2_ISR_ret_addr1: 
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_hardfault_test2_ISR2
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
                       
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    LDR     R0,=m0_cst_exception_hardfault_test2_ISR_addr2
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0] as this address will be used within 
                       BX command and should indicate the ARM code */
    
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
                           
    BX      R0      /* Interworking branch clears the EPSR.T bit 
                        => Next instruction will generate a Hard Fault */ 
m0_cst_exception_hardfault_test2_ISR_addr2:
    NOP         /* -> Generate exception !! */

    
m0_cst_exception_hardfault_test2_ISR_ret_addr2:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_hardfault_test2_ISR3
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    LDR     R0,=m0_cst_exception_hardfault_test2_ISR_ret_addr3
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
                       
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    /* Store both MSP and PSP to R1 and R3, both registers will be stacked */
    MRS     R1,MSP
    MRS     R3,PSP     
    
    CST_OPCODE_START
    CST_OPCODE16(0xB672)   /* CPSID i - Disable ISRs => Next SVCall will be 
                               escalated to HardFault */       
    CST_OPCODE16(0xDF00)   /* SVC 0  -> Generate exception !! */
    CST_OPCODE_END
     
     
m0_cst_exception_hardfault_test2_ISR_ret_addr3:
    
    /* Check that PSP was used for exception return. The PSP shall be 
       the same as MSP before the exception was triggered. */
    MRS     R2,PSP
    /* Check R1,R5 were restored correctly using POP {R1,R5,PC} instruction */
    SUB_S   R2,R2,R1    /* R1 and R2 must be the same here !! */
    ADD_S   R5,R5,R2    /* Destroys signature in R5 case of error R1<>R2. */
    /* Restore MSP and PSP from R1 and R3 registers. 
       Note, that interrupts are disabled here. */
    MSR     PSP,R3
    MSR     MSP,R1
    
    /* Load CONTROL to R0 and use it for signature update !! 
       The CONTROL register shall contain value 2 ! */
    MRS     R0,CONTROL
    
    /*------------------------------------------------------------------------*/
    /* Restore interrupt vector table & Enable external interrupts            */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_hardfault_test2_end:
    /* Test result is returned in R0, according to the conventions */
    ADD_S   R0,R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5  /* -> Exit test */
    

    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/
m0_cst_exception_hardfault_test2_ISR1: 
   
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* We need to change return address that is stored in stack:
       it points again to unaligned access instruction */
    LDR     R3,=m0_cst_exception_hardfault_test2_ISR_ret_addr1
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
m0_cst_exception_hardfault_test2_ISR2:

    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* We need to change xPSR that is stored in stack: */
    MOV_S   R2,#1
    MOV     R3,SP
    STRB    R2,[R3,#31] /* Set the EPSR.T bit */
    
    /* We need to change return address that is stored in stack: */
    LDR     R3,=m0_cst_exception_hardfault_test2_ISR_ret_addr2
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
m0_cst_exception_hardfault_test2_ISR3:
   
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* We need to change return address that is stored in stack: */
    LDR     R3,=m0_cst_exception_hardfault_test2_ISR_ret_addr3
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    /* Add to PSP value from MSP */
    MRS     R4,MSP
    MSR     PSP,R4
     
    /* Add to LR 0xFFFFFFFD to return to Thread using PSP !! */
    MOV_S   R1,#4
    ADD     R14,R1  /* LR(R14) = 0xFFFFFFFD */
    
    PUSH    {R1,R5,LR}  /* Push R1,R5,LR to stack */
    MOV     R5,LR       /* Destroy R5 */   
    
    /* Return from exception using POP {...,PC} where PC is utilizing 
       an EXC_RETURN value. POP instruction must ensure:
       a) restoring R1*,R5 (Signature) from stack.
       b) exception return, where R1* from step a) must be restored again!! */
    POP     {R1,R5,PC}
                
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END   
