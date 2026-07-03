/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file ramtst_config_defines.h
 * @brief 
 * 
 */


#ifndef RAMTST_CONFIG_DEFINES_H
#define RAMTST_CONFIG_DEFINES_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                       DEFINES AND MACROS
==================================================================================================*/
#define RAMTST_NOT_TESTED 0
#define RAMTST_OK 1
#define RAMTST_NOT_OK 2

#define RAMTST_LIB_ADDR  bss.ramtst_region_start
#define RAMTST_TYPE(name, ident) .type name, %ident
#define RAMTST_EXTERN .global
#define RAMTST_EXPORT .global
#define RAMTST_SECTION_EXEC(SECTION_NAME) .section .SECTION_NAME,"ax"
#define RAMTST_THUMB .thumb
#define RAMTST_FILE_END
#define RAMTST_ADDS ADD
#define RAMTST_LSLS LSL

#define RAMTST_START_ADDRESS    (0x20000000U)
#define RAM_END_ADDRESS         (0x20003FFFU)

#define INJECTION_ERROR_ENABLE  (0U)
#define INJECTION_ERROR_ADDRESS (0x20000000U)

#define RAMTST_SAFMGR_SUPPORTED (0U)

#ifdef __cplusplus
}
#endif

#endif /* RAMTST_CONFIG_DEFINES_H */

/** @} */