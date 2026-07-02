/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file ecctst_config_define.h
 * @brief 
 * 
 */

#ifndef ECCTST_CONFIG_DEFINE_H
#define ECCTST_CONFIG_DEFINE_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        MACROS
=================================================================================================*/
#define ECCTST_SAFMGR_SUPPORTED                 (false)

/**
 * @brief Flash ECC test enable
 * 
 */
#define ECCTST_ENABLE_FLASH_ECC_TEST 



/**
 * @brief Flash ECC test block number
 * 
 */
#define ECCTST_FLASH_ECC_MAX_BLOCK_NUM             (1U)

/**
 * @brief RAM ECC test enable
 * 
 */
#define ECCTST_ENABLE_RAM_ECC_TEST




#ifdef __cplusplus
}
#endif
#endif /* ECCTST_CONFIG_DEFINE_H */
/** @} */


