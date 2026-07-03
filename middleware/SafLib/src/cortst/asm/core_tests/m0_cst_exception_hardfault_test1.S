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
* 1) Tests triggering of HardFault exceptions.
* 2) Tests undefined instructions decoders.
*
* Test details:
* -------------
* - 16 bit undefined instruction decoder 
*   - Undefined instruction UDF test (ISR1)
*   - Undefined Thumb (16-bit) instruction test (ISR3)
*   - BX which is UNPREDICTABLE 
*
* - 32 bit undefined instruction decoder
*   - Undefined instruction UDF.W test (ISR2)
*   - Undefined Thumb (32-bit) instruction test (ISR4)
*
******************************************************************************/

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_hardfault_test1

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_store_isr_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_set_user_interrupt_vector_table
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0x51BD0348)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_hardfault_test1" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_hardfault_test1, function)
m0_cst_exception_hardfault_test1:
    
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
    LDR     R4,=m0_cst_exception_hardfault_test1_ISR1_5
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
    MOV_S   R2,#3   /* R2 indicates that CST library will explicitly initiate 
                       an exception with IRQ number 3 */
    LDR     R0,=m0_cst_exception_hardfault_test1_ISR_addr1
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    
    MOV_S   R4,#2   /* R4 indicates Thumb 16-bit undefined instruction */ 
m0_cst_exception_hardfault_test1_ISR_addr1:
    /* Run UDF     #0xFF */
    CST_OPCODE_START
    CST_OPCODE16(0xDEFF)   /* -> Generate exception - ISR1_5 1st run */
    CST_OPCODE_END
    
m0_cst_exception_hardfault_test1_ISR_ret_addr1:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    LDR     R0,=m0_cst_exception_hardfault_test1_ISR_addr2
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    MOV_S   R4,#2   /* R4 indicates Thumb 16-bit undefined instruction */  
m0_cst_exception_hardfault_test1_ISR_addr2:
    /* Run unsupported Thumb 16-bit instruction e.g. CBZ R2, <label> */ 
    CST_OPCODE_START
    CST_OPCODE16(0xB102)   /* -> Generate exception - ISR1_5 2nd run */
    CST_OPCODE_END
    
    
m0_cst_exception_hardfault_test1_ISR_ret_addr2:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    LDR     R0,=m0_cst_exception_hardfault_test1_ISR_addr3
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    MOV_S   R4,#2   /* R4 indicates Thumb 16-bit undefined instruction */
m0_cst_exception_hardfault_test1_ISR_addr3:
    /* Run BX PC which is UNPREDICRABLE */
    BX      R15             /* -> Generate exception - ISR1_5 3rd run */
    
m0_cst_exception_hardfault_test1_ISR_ret_addr3:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    LDR     R0,=m0_cst_exception_hardfault_test1_ISR_addr4
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    MOV_S   R4,#4   /* R4 indicates Thumb 32-bit undefined instructions */
m0_cst_exception_hardfault_test1_ISR_addr4:
    /* Run UDF.W instruction */
    CST_OPCODE_START
    CST_OPCODE16(0xF7F0)   /* -> Generate exception - ISR1_5 4th run */
    CST_OPCODE16(0xA000)
    CST_OPCODE_END

m0_cst_exception_hardfault_test1_ISR_ret_addr4:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore registers & Enable external interrupts                         */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    #endif
    
    LDR     R0,=m0_cst_exception_hardfault_test1_ISR_addr5
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    MOV_S   R4,#4   /* R4 indicates Thumb 32-bit undefined instructions */
m0_cst_exception_hardfault_test1_ISR_addr5:
    /* Run unsupported Thumb 32-bit instruction e.g NOP.W */
    CST_OPCODE_START
    CST_OPCODE16(0xF3AF)   /* -> Generate exception ISR1_5 5th run */
    CST_OPCODE16(0x8000)
    CST_OPCODE_END   

m0_cst_exception_hardfault_test1_ISR_ret_addr5:     
    /*------------------------------------------------------------------------*/
    /* Restore interrupt vector table & Enable external interrupts            */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_user_interrupt_vector_table
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_hardfault_test1_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5        
    LDR     R5,=m0_cst_test_tail_end
    BX      R5  /* -> Exit test */
    

    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/     
m0_cst_exception_hardfault_test1_ISR1_5:   /* ISR routine is reached 5 times */
  
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* We need to change return address that is stored in stack:
       it points to current undefined instruction */
    ADD_S   R0,R0,R4
    
    /* We need to Set ISR return address to next instruction !! */
    STR     R0,[SP,#24] 
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
