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
    CST_EXPORT m0_cst_VTABLE
   
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_ISR_dispatcher
    
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_CONST_ALIGN(cortst_vector_table, CST_BYTES_256)
    CST_ALIGN_BYTES_256
    /*------------------------------------------------------------------------*/
m0_cst_VTABLE:

    CST_WORD m0_cst_ISR_dispatcher    /* Top of Stack for Initial SP */
    CST_WORD m0_cst_ISR_dispatcher    /* Reset Handler */
    CST_WORD m0_cst_ISR_dispatcher    /* NMI Handler */
    CST_WORD m0_cst_ISR_dispatcher    /* Hard Fault Handler */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* SVCall Handler */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* Reserved */
    CST_WORD m0_cst_ISR_dispatcher    /* PendSV Handler */
    CST_WORD m0_cst_ISR_dispatcher    /* SysTick Handler */ 

    /* External interrupts 0-15 */
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
                                     
    /* External interrupts 16-31 */  
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
    CST_WORD m0_cst_ISR_dispatcher 
                                      
                                      
    CST_FILE_END
