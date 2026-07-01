/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file crc_config.c
 * @brief 
 * 
 */



#include "crc_config.h"


/*crc_config0*/
const crc_user_config_t crc_config0 = {
    .crcWidth=CRC_BITS_16,
    .readTranspose=CRC_TRANSPOSE_NONE,
    .writeTranspose=CRC_TRANSPOSE_NONE,
    .complementChecksum=false,
    .seed=0xFFFF
};

