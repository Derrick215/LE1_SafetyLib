/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file clktst_config.h
 * @brief 
 * 
 */


#ifndef CLKTST_CONFIG_H
#define CLKTST_CONFIG_H

#ifdef __cplusplus
extern "C" {
#endif

#include "clktst.h"

#define CLKTST_SAFMGR_SUPPORT                   (false)

extern const ClkTst_ConfigType clktstConfig[CMU_CMP_COUNT];
#ifdef __cplusplus
}
#endif

#endif /* __CLKTST_CONFIG_H__ */