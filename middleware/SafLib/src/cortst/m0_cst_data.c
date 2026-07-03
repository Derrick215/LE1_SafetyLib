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
* Includes
******************************************************************************/
#include "m0_cst_typedefs.h"
#include "m0_cst_data.h"
#include "m0_cst_compiler.h"

/*****************************************************************************/
extern m0_cst_uint32_t m0_cst_exception_svc_test(void);
extern m0_cst_uint32_t m0_cst_exception_pendsv_test(void);
extern m0_cst_uint32_t m0_cst_exception_systick_test(void);
extern m0_cst_uint32_t m0_cst_exception_hardfault_test1(void);
extern m0_cst_uint32_t m0_cst_exception_hardfault_test2(void);
extern m0_cst_uint32_t m0_cst_exception_nmi_test(void);
extern m0_cst_uint32_t m0_cst_exception_priority_test(void);
extern m0_cst_uint32_t m0_cst_loadstore_test1(void);
extern m0_cst_uint32_t m0_cst_loadstore_test2(void);
extern m0_cst_uint32_t m0_cst_loadstore_test3(void);
extern m0_cst_uint32_t m0_cst_alu_test1(void);
extern m0_cst_uint32_t m0_cst_alu_test2(void);
extern m0_cst_uint32_t m0_cst_alu_test3(void);
extern m0_cst_uint32_t m0_cst_alu_test4(void);
extern m0_cst_uint32_t m0_cst_alu_test5(void);
extern m0_cst_uint32_t m0_cst_branch_test1(void);
extern m0_cst_uint32_t m0_cst_branch_test2(void);
extern m0_cst_uint32_t m0_cst_regfile_test1(void);
extern m0_cst_uint32_t m0_cst_regfile_test2(void);

const m0_cst_atomic_test_icst_DESC_t m0_cst_atomic_test_desc[M0_CST_TESTS_NUM] = {
    {&m0_cst_exception_svc_test,        0x0E68BD66U, 0x05D86B22U},   /* 0  */
    {&m0_cst_exception_pendsv_test,     0x92660DEDU, 0x71DDFB5BU},   /* 1  */
    {&m0_cst_exception_systick_test,    0x2EBF2381U, 0x1A6AE17FU},   /* 2  */
    {&m0_cst_exception_hardfault_test1, 0xC796382EU, 0x428DE81AU},   /* 3  */
    {&m0_cst_exception_hardfault_test2, 0x268CCC96U, 0xE27BBB8DU},   /* 4  */
    {&m0_cst_exception_nmi_test,        0x466A6F1AU, 0xC2262509U},   /* 5  */
    {&m0_cst_exception_priority_test,   0x2B92E13EU, 0x1971A0EAU},   /* 6  */
    {&m0_cst_loadstore_test1,           0xBC97DD27U, 0x6B8D4B1DU},   /* 7  */ 
    {&m0_cst_loadstore_test2,           0x15AB9BFDU, 0xF3668954U},   /* 8  */ 
    {&m0_cst_loadstore_test3,           0x7FBCB2EDU, 0xD56B91A4U},   /* 9  */ 
    {&m0_cst_alu_test1,                 0x91B50605U, 0x8F6CFDFCU},   /* 10 */
    {&m0_cst_alu_test2,                 0xD9819E78U, 0x48808A28U},   /* 11 */
    {&m0_cst_alu_test3,                 0x92CFC721U, 0x8E4542E0U},   /* 12 */ 
    {&m0_cst_alu_test4,                 0xF0E9DB16U, 0x5058B6F2U},   /* 13 */ 
    {&m0_cst_alu_test5,                 0xC00F2083U, 0xBFFAE07EU},   /* 14 */
    {&m0_cst_branch_test1,              0xCCD21ADFU, 0x444E09B5U},   /* 15 */
    {&m0_cst_branch_test2,              0x6D242033U, 0xDB1C1FEEU},   /* 16 */
    {&m0_cst_regfile_test1,             0xCA9D3908U, 0x4674E8F8U},   /* 17 */
    {&m0_cst_regfile_test2,             0x832C87CCU, 0x7EE47D44U}    /* 18 */
};
