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

#include "m0_cst_compiler.h"

    /* Compatible with ABI. */
    CST_PRES8
    /* Symbols defined outside but used within current module */
    CST_EXTERN m0_cst_fault_inject_value
    
    /* Symbols defined in the current module but to be visible to outside */
    CST_EXPORT CST_RAM_TARGET0
    CST_EXPORT CST_RAM_TARGET1
    CST_EXPORT CST_RAM_TEST_CODE
    CST_EXPORT m0_cst_nvic_registers_dump
    CST_EXPORT m0_cst_scb_registers_dump
    CST_EXPORT m0_cst_accumulated_signature
    CST_EXPORT m0_cst_test_tail_end

    CST_EXPORT VAL1
    CST_EXPORT VAL2
    CST_EXPORT VAL3
    CST_EXPORT VAL4
    CST_EXPORT VAL5
    CST_EXPORT VAL6
    CST_EXPORT VAL7
    CST_EXPORT VAL8
    CST_EXPORT VAL9

    /* Data patterns definition used for Short fault detection within 
       Load/Store module. Note that for stuck-at fault detection inverted 
       patterns to these data patterns are applied as well as. */
    CST_DEFINE(VAL1,0x55555555)    /* <DataToStore>: Short fault pattern #1 */
    CST_DEFINE(VAL2,0x33333333)    /* <DataToStore>: Short fault pattern #2 */
    CST_DEFINE(VAL3,0x77777777)    /* <DataToStore>: Short fault pattern #3 */
    CST_DEFINE(VAL4,0x66666666)    /* <DataToStore>: Short fault pattern #4 */
    CST_DEFINE(VAL5,0x11111111)    /* <DataToStore>: Short fault pattern #5 */
    CST_DEFINE(VAL6,0x13579BDF)    /* <DataToStore>: Short fault pattern #6 */
    CST_DEFINE(VAL7,0xFDB97531)    /* <DataToStore>: Short fault pattern #7 */
    CST_DEFINE(VAL8,0x2468ACE0)    /* <DataToStore>: Short fault pattern #8 */
    CST_DEFINE(VAL9,0x0ECA8642)    /* <DataToStore>: Short fault pattern #9 */
    CST_DEFINE(VAL6REV,0xDF9B5713)

    /*------------------------------------------------------------------------*/
    CST_SECTION_DATA_UNINIT_ALIGN(bss, CST_BYTES_4)
    CST_ALIGN_BYTES_4
    /*------------------------------------------------------------------------*/
CST_RAM_TARGET0:
    /* Allocate space for Load/Store tests */
    CST_ALLOC_BYTES(52)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_DATA_UNINIT_ALIGN(bss, CST_BYTES_4)
    CST_ALIGN_BYTES_4
    /*------------------------------------------------------------------------*/
CST_RAM_TARGET1:
    /* Allocate space for Load/Store tests */
    CST_ALLOC_BYTES(52)

    
    /*------------------------------------------------------------------------*/
    CST_SECTION_EXEC_W_ALIGN(cortst_ram_test_code, CST_BYTES_4)
    CST_ALIGN_BYTES_4
    /*------------------------------------------------------------------------*/
CST_RAM_TEST_CODE:
    /* Allocate space for CST test code running from RAM */
    CST_ALLOC_BYTES(12)
    
    /*------------------------------------------------------------------------*/
    CST_SECTION_DATA_ALIGN(bss, CST_BYTES_4)
    CST_ALIGN_BYTES_4
    /*------------------------------------------------------------------------*/
m0_cst_nvic_registers_dump:
    /* 1 register NVIC_ISER x 4 bytes */
    CST_ALLOC_BYTES(4)    
m0_cst_scb_registers_dump:
    /* 2 registers SHPR2, SHPR3 x 4 bytes */
    CST_ALLOC_BYTES(8)
        
    
    /*------------------------------------------------------------------------*/   
    CST_SECTION_DATA_ALIGN(bss, CST_BYTES_4)
    CST_ALIGN_BYTES_4
    /*------------------------------------------------------------------------*/      
m0_cst_accumulated_signature:
    CST_ALLOC_BYTES(4)
    
  
    /*------------------------------------------------------------------------*/    
    CST_SECTION_EXEC(text)
    /*------------------------------------------------------------------------*/
    CST_THUMB
    CST_TYPE(m0_cst_test_tail_end, function)
m0_cst_test_tail_end:
    
    /* Apply the fault injection */
    LDR     R1,=m0_cst_fault_inject_value
    LDR     R3,[R1]
    EOR_S   R0,R3
    
    /* Accumulate test result into global variable */
    LDR     R1,=m0_cst_accumulated_signature
    LDR     R3,[R1]
    EOR_S   R3,R0
    STR     R3,[R1]
    
    /* Return from test */
    POP     {R4-R7,PC}
  
    
    CST_ALIGN_BYTES_4
    CST_LTORG
    /* Marks the current location for dumping psuedoinstruction pools containing
       numeric values for used symbolic names used within LDR instruction. */
    CST_FILE_END
