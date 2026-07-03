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
    CST_EXPORT m0_cst_ISR_dispatcher
    CST_EXPORT m0_cst_ISR_address
    CST_EXPORT m0_cst_user_VTOR
    
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_DATA(bss)
    /*------------------------------------------------------------------------*/
m0_cst_user_VTOR:
    CST_ALLOC_BYTES(4)
m0_cst_ISR_address:
    CST_ALLOC_BYTES(4)
  
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    CST_THUMB
    CST_TYPE(m0_cst_ISR_dispatcher, function)
m0_cst_ISR_dispatcher:

    /**************************************************************************/
    /*  !!! We have to find CST exception !!!                                */
    /**************************************************************************/
    /* Check ISR address */
    LDR     R1,[SP,#0]      /* Load stacked R0 register !!! */
    LDR     R3,[SP,#24]     /* Load stacked return address */
    CMP     R1,R3
    BNE     m0_cst_pass_control_to_alien_ISR
    
    /* Check ISR vector */
    LDR     R1,[SP,#8]      /* Load stacked R2 register */
    MRS     R3,IPSR         /* Load IPSR register */
    CMP     R1,R3
    BNE     m0_cst_pass_control_to_alien_ISR
    
    /*************************************************************************/
    /*  !!! CST exception was recognized !!!                                */
    /*************************************************************************/
m0_cst_pass_control_to_cst_ISR:

    LDR     R1,=m0_cst_ISR_address
    LDR     R3,[R1]
    /*************************************************************************/
    BX      R3      /* -> Pass control to CST ISR !! */
    /*************************************************************************/
    
    
    /*************************************************************************/
    /* Alien interrupt was detected !!! */
    /*************************************************************************/
m0_cst_pass_control_to_alien_ISR:
    
    LDR     R3,=m0_cst_user_VTOR
    LDR     R1,[R3]     /* Load R1 with content of user_VTOR variable */
    MRS     R3,IPSR     /* IPSR contains IRQ number of the current ISR */
    LSL_S   R3,R3,#2    /* Multiplied by 4 to get offset address of the ISR */
    ADD     R1,R3,R1    /* Add offset to the base address of the user vtable */
    LDR     R3,[R1]     /* Load the address of the corresponding user ISR... */
    /*************************************************************************/
    BX      R3          /* -> Pass control to user interrupt and exit test   */
    /*************************************************************************/
    
    
    CST_ALIGN_BYTES_4
    CST_LTORG  
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_FILE_END
