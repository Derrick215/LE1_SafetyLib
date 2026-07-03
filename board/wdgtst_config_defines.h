/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 *
 * @file wdgtst_config_defines.h
 * @brief
 *
 */


#ifndef WDGTST_CONFIG_DEFINES_H
#define WDGTST_CONFIG_DEFINES_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                       DEFINES AND MACROS
==================================================================================================*/

/*==================================================================================================
 *                                          WdgTstGeneral
==================================================================================================*/
/**
 * @brief   Switch to indicate that the SafMgr is supported.
 */
#define WDGTST_SAFMGR_SUPPORTED     (0U)

/**
 * @brief   Specifies the timeout for the interrupt.
 */
#define WDGTST_INTERRUPT_TIMEOUT    (65536U)

#ifdef __cplusplus
}
#endif

#endif /* WDGTST_CONFIG_DEFINES_H */

/** @} */
