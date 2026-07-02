/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file flstst_config.h
 * @brief 
 * 
 */


#ifndef FLSTST_CONFIG_H
#define FLSTST_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif
/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "flstst_config_define.h"
#include "flstst.h"



/*==================================================================================================
 *                                          EfmTstGeneral
==================================================================================================*/
extern const crc_user_config_t crc16_config;
extern const crc_user_config_t crc32_config;
extern const FlsTst_ConfigType FlsTst_Config;

#ifdef __cplusplus
}
#endif
#endif /* EMTST_CONFIG_H */
/** @} */
