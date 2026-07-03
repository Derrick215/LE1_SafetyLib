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
* Tests triggering of SVC interrupts.
* Tests return to the Handler mode.
* Tests registers storing/restoring on exception entry/exit.
*
******************************************************************************/
    
#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_svc_test
       
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_store_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_restore_registers_content
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0x1761AC88)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_svc_test" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_svc_test, function)
m0_cst_exception_svc_test:
    
    PUSH    {R4-R7,R14}
    
    /*------------------------------------------------------------------------*/
    /* Test - preparation                                                     */
    /*------------------------------------------------------------------------*/
    /* Load PRESIGNATURE to R5  */
    LDR    R5,=PRESIGNATURE
    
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
    LDR     R4,=m0_cst_exception_svc_test_ISR1
    MOV_S   R3,#1
    ORR_S   R4,R3    /* Set bit [0] as this address will be used within 
                        BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]

    /* Before vector table is changed to the CST-own one, set R2 to
       to the expected ISR number and R0 to the expected ISR address.
       
       Content of R0 and R2 will allow determining whether interrupt was 
       triggered by CST library or by alien SW.

    !! Don't use R0, R2 for any other purpose until vector table is changed 
       to a user one. !! */
    MOV_S   R2,#0xB     /* R2 indicates that CST library will explicitly 
                           initiate an exception with IRQ number 0xB */
    LDR     R0,=m0_cst_exception_svc_test_ISR1_ret_addr
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
                       
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    
    /* Set SVCall for highest priority */
    LDR     R3,=M0_SHPR2_REG
    MOV_S   R4,#0
    STR     R4,[R3] /* Clear SHPR2[PRI_11] to enable possibly masked 
                       SVCcall exception */
    
    /* Add to R1 and R3 registers expected values for the R14(LR) register,
       these values will be added to stack when ISR1 is entered and 
       restored after ISR1 exit. */
    MOV_S   R4,#0xE
    MVN_S   R1,R4   /* R1=0xFFFFFFF1 */
    MOV_S   R4,#0x6   
    MVN_S   R3,R4   /* R3=0xFFFFFFF9 */    

    CST_OPCODE_START
    CST_OPCODE16(0xB662)   /* CPSIE i */
    CST_OPCODE16(0xDF00)   /* SVC -> Generate exception */
    CST_OPCODE_END
        
m0_cst_exception_svc_test_ISR1_ret_addr:
    EOR_S   R1,R4       /* Both R1,R4 must be 0xFFFFFFF1 */
    ADD_S   R5,R5,R1    /* Destroys signature in case of R1<>0 */
    /*------------------------------------------------------------------------*/
    /* Restore all registers & Enable external interrupts                     */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_restore_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_svc_test_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5        
    LDR     R5,=m0_cst_test_tail_end
    BX      R5    /* -> Exit test */
    
    
    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/ 
m0_cst_exception_svc_test_ISR1:
    /* Check LR contains 0xFFFFFFF9 value */
    MVN_S   R2,R4   /* R4=0x6 => R2=0xFFFFFFF9 */
    CMP     R2,R14
    BNE     m0_cst_exception_svc_test_ISR2_ret_addr
    
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_svc_test_ISR2
    MOV_S   R3,#1
    ORR_S   R4,R3    /* Set bit [0] as this address will be used within 
                        BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    /* Check that stacking of R12 is correct !! 
       For exception processing R4 is replaced with R12
       to support the architecturally stored list of {R0-R3,R12,LR,PC}
       and xPSR. 
       We can destroy R12, it will be restored from stack within ISR1 exit. */
    MOV     R12,R14  /* Add 0xFFFFFFF9 value to R12 */      
    
    MOV_S   R2,#0x3     /* R2 indicates that CST library will explicitly 
                           initiate an exception with IRQ number 0x3 */
                           
    LDR     R0,=m0_cst_exception_svc_test_ISR2_ret_addr
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
                       
    /* Generete nested ISR - SVCall ISR will be escalated to HardFault */
    CST_OPCODE_START                   
    CST_OPCODE16(0xDF00)   /* SVC -> Generate exception */
    CST_OPCODE_END
    
m0_cst_exception_svc_test_ISR2_ret_addr:
    /* Check that R12 was restored correctly and update signature */
    MOV_S   R3,#8
    ADD     R3,R12  /* R3=1  (0xFFFFFFF9 + 8) */
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* This is an ISR for SVC exception which is synchronous.
       We do not need to change the Return Address that is stored in stack. */
    BX      LR
    

m0_cst_exception_svc_test_ISR2:
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
    
    /* Add to R4 value from the R14(LR) register. LR shall contain 
       value 0xFFFFFFF1 because we will return to ISR1 */
    MOV     R4,R14
    
    /* Destroy R12 it will be restored back from stack
       to value 0xFFFFFFF9 comming from ISR1    */
    MOV     R12,R5  
    
    /* This is an ISR for SVC exception which is synchronous.
       We do not need to change the Return Address that is stored in stack. */
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
