/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file ecctst_config.c
 * @brief 
 * 
 */


#ifdef __cpluspluscc
extern "C" {
#endif
#include "ecctst_config.h"

/**************************Flash Ecc Test Configuration********************************************/

static const FlsEcc_BlockConfigType FlsEcc_TestBlock[1]=
{
    {
        .BlockIndex = 0,
        .TwoBitTestAddr = 0x00000000U,
        .TestDataSize = 4U,
    },
};

static const FlsEcc_ConfigType FlsEcc_TestConfig = 
{
    .ErrIntcEnable = true,
    .TestBlockNum = 1,
    .TestBlockPtr = FlsEcc_TestBlock,
};

static const RamEcc_ConfigType RamEcc_TestConfig = 
{
    .ErrIntcEnable = false, 
    .InjectAddress = 0x20000000,
    .InjectDataEnable = true,
    .InjectDataBit = 0,
    .InjectCheckBitEnable = false,
    .InjectCheckBit = 0,
};
/**************************Ram ECC Test Configuration********************************************/

/**************************ECC Test Configuration************************************************/
const EccTst_ConfigType EccTst_Config=
{
    .FlsEccConfig = &FlsEcc_TestConfig,
    .RamEccConfig = &RamEcc_TestConfig,
};

#ifdef __cplusplus
}
#endif

/** @} */