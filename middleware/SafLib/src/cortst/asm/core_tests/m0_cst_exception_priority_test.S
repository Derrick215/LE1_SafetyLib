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
* Tests triggering of tail chain interrupts.
*
******************************************************************************/

#include "m0_cst_config.h"
#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT m0_cst_exception_priority_test

    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_store_registers_content
    CST_EXTERN m0_cst_set_cst_interrupt_vector_table
    CST_EXTERN m0_cst_restore_registers_content
    CST_EXTERN m0_cst_test_tail_end
    CST_EXTERN m0_cst_ISR_address
    
    CST_SET(PRESIGNATURE,0x971A0EA1)

    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    /* The ".type" directive instructs the assembler/linker that the label 
       "m0_cst_exception_priority_test" designates a function.
       This would cause setting the least significant bit to '1' within any 
       pointer to this function, causing change to Thumb mode whenever this 
       function is called. */
    CST_THUMB
    CST_TYPE(m0_cst_exception_priority_test, function)
m0_cst_exception_priority_test:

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
    BL      m0_cst_store_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - start                                                           */
    /*------------------------------------------------------------------------*/
    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_priority_test_ISR1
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
    LDR     R0,=m0_cst_exception_priority_test_ISR_ret_addr_error
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    
    /* We need to set priority for PendSV and SysTick */
    LDR     R3,=M0_SHPR3_REG
    MOV_S   R4,#0x0
    STR     R4,[R3] /* Clear SHPR3 register to enable possibly masked 
                       PendSV and SysTick exceptions */
      
    /* We need to set ICSR[PENDSVSET] and [PENDSTSET] bits to initiate 
       PendSV and SysTick interrupts */
    LDR     R3,=M0_ICSR_REG 
    LDR     R4,[R3]
#if (M0_CST_SYSTICK_IS_RUNNING == 0U)
    MOV_S   R1,#5
#else
    MOV_S   R1,#4
#endif    
    LSL_S   R1,R1,#26
    ORR_S   R4,R1   
    
    /* We need to set PRIMASK.PM to 1 and check */
    CST_OPCODE_START
    CST_OPCODE16(0xB672)   /* CPSID i */
    CST_OPCODE_END    
    MRS     R1,PRIMASK
    CMP     R1,#1   /* Check PRIMASK.PM was set */   
    BNE     m0_cst_exception_priority_test_ISR_ret_addr2
                           
    STR     R4,[R3]     /* First exception will be triggered later !! */  
    
m0_cst_exception_priority_test_ISR_ret_addr_error:
    DSB
    
    /* We need to reload address stored in R0 by correct address */
    LDR     R0,=m0_cst_exception_priority_test_ISR_addr1
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */

    CST_OPCODE_START                   
    CST_OPCODE16(0xB662)   /* CPSIE i -> Generate exceptions and wait... */
    CST_OPCODE_END
   
m0_cst_exception_priority_test_ISR_addr1:
    B       .
    
    
m0_cst_exception_priority_test_ISR_ret_addr1:
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Restore all registers & Enable external interrupts                     */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_restore_registers_content
    #endif

    /* Store address of the CST-own ISR into the m0_cst_ISR_address pointer */
    LDR     R4,=m0_cst_exception_priority_test_ISR3
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    LDR     R0,=m0_cst_exception_priority_test_ISR_addr2
    MOV_S   R3,#1
    BIC_S   R0,R3   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    
    #if (M0_CST_DISABLE_EXTERNAL_INTERRUPTS)
    /*------------------------------------------------------------------------*/
    /* Set CST interrupt vector table & Disable external interrupts          */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_set_cst_interrupt_vector_table
    #endif
    
    /* We need to set priority for PendSV and SysTick */
    LDR     R3,=M0_SHPR3_REG
    MOV_S   R4,#3       /* 0b11 */
    LSL_S   R4,R4,#22
    STR     R4,[R3]     /* Configure priorities PendSV (Low), SysTick (High) */
    
    /* We need to set ICSR[PENDSVSET] and [PENDSTSET] bits to initiate 
       PendSV and SysTick interrupts */
    LDR     R3,=M0_ICSR_REG   
    LDR     R4,[R3]
#if (M0_CST_SYSTICK_IS_RUNNING == 0U)
    MOV_S   R1,#5
    MOV_S   R2,#0xF         /* R2 indicates that CST library will explicitly 
                               initiate an exception with IRQ number 0xF */
#else
    MOV_S   R1,#4
    MOV_S   R2,#0xE         /* R2 indicates that CST library will explicitly 
                               initiate an exception with IRQ number 0xF */
#endif
    LSL_S   R1,R1,#26
    ORR_S   R4,R1
    
    CST_OPCODE_START
    CST_OPCODE16(0xB662)   /* CPSIE i */
    CST_OPCODE_END
    
    STR     R4,[R3]     /* -> Generate exceptions and wait... */ 
     
m0_cst_exception_priority_test_ISR_addr2:
    B       .


m0_cst_exception_priority_test_ISR_ret_addr2:
    /*------------------------------------------------------------------------*/
    /* Restore all registers & Enable external interrupts                     */
    /*------------------------------------------------------------------------*/
    BL      m0_cst_restore_registers_content
    
    /*------------------------------------------------------------------------*/
    /* Test - end                                                             */
    /*------------------------------------------------------------------------*/
m0_cst_exception_priority_test_end:
    /* Test result is returned in R0, according to the conventions */
    MOV_S   R0,R5
    LDR     R5,=m0_cst_test_tail_end
    BX      R5  /* -> Exit test */
    

    /*------------------------------------------------------------------------*/
    /* Test - ISR routines                                                    */
    /*------------------------------------------------------------------------*/
m0_cst_exception_priority_test_ISR1:
        
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
#if (M0_CST_SYSTICK_IS_RUNNING == 0U)    
    /* Store address of next CST-own ISR into the m0_cst_ISR_address ptr */
    LDR     R4,=m0_cst_exception_priority_test_ISR2
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within 
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    /*  Rewrite stacked R2 value to indicate that CST expect interrupt 0xF 
        In case of tail-chain does not work R2 will be correctly restored 
        to new value */
    MOV_S   R1,#0xF
    STR     R1,[SP,#8]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
m0_cst_exception_priority_test_ISR2:

    /* We need to check address */
    LDR     R3,=m0_cst_exception_priority_test_ISR_addr1
    MOV_S   R1,#1
    BIC_S   R3,R1   /* Clear bit [0]. Ensures that label is not treated as 
                       Thumb function */
    CMP     R3,R0
    BNE     m0_cst_exception_priority_test_ISR4  /* Error -> continue to ISR4
                                                     and exit test !! */
#endif
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
  
    /* We need to change the return address that is stored in stack:
    it points to the endless loop instruction */
    LDR     R3,=m0_cst_exception_priority_test_ISR_ret_addr1
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
m0_cst_exception_priority_test_ISR3:
    
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */ 
#if (M0_CST_SYSTICK_IS_RUNNING == 0U)  
    /* Store address of next CST-own ISR into the m0_cst_ISR_address ptr */
    LDR     R4,=m0_cst_exception_priority_test_ISR4
    MOV_S   R3,#1
    ORR_S   R4,R3   /* Set bit [0] as this address will be used within
                       BX command and should indicate the Thumb code */
    LDR     R3,=m0_cst_ISR_address
    STR     R4,[R3]
    
    /*  Rewrite stacked R2 value to indicate that CST expect interrupt 0xF 
        In case of tail-chain does not work R2 will be correctly restored 
        to new value */
    MOV_S   R1,#0xE
    STR     R1,[SP,#8]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
m0_cst_exception_priority_test_ISR4:
#endif
    MOV_S   R3,#1
    ROR_S   R5,R3   /* !! Update signature !! */
  
    /* We need to change the return address that is stored in stack:
    it points to the endless loop instruction */
    LDR     R3,=m0_cst_exception_priority_test_ISR_ret_addr2
    STR     R3,[SP,#24]
    DSB     /* Ensures that stacked value is updated before exception return */
    
    BX      LR
    
    
    CST_ALIGN_BYTES_4
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_LTORG
    
    CST_FILE_END
