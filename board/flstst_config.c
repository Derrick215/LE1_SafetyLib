/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file flstst_config.c
 * @brief 
 * 
 */


#ifdef __cpluspluscc
extern "C" {
#endif
#include "flstst_config.h"
/****************************************Crc config data for FlsTst************************************/
/*crc16_config*/
const crc_user_config_t crc16_config = {
    .crcWidth=CRC_BITS_16,
    .readTranspose=CRC_TRANSPOSE_NONE,
    .writeTranspose=CRC_TRANSPOSE_NONE,
    .complementChecksum=false,
    .seed=0x0000
};
/*crc32_config*/
const crc_user_config_t crc32_config = {
    .crcWidth=CRC_BITS_32,
    .readTranspose=CRC_TRANSPOSE_NONE,
    .writeTranspose=CRC_TRANSPOSE_NONE,
    .complementChecksum=false,
    .seed=0x00000000
};

/****************************************Back ground test blocks***************************************/

const FlsTst_BlockConfigType FlsTst_BGndBlocks[1] = 
{
    {
        .TestBlockIndex            = 0U,
        .TestBlockBaseAddress      = 0x00000000U,
        .TestBlockSize             = 512U,
        .NumberOfTestedCells   = FLSTST_NUMBER_OF_TESTED_CELLS,
        .SignatureAddress      = 0x10000004U,
        .TestAlgorithm         = FLSTST_16BIT_CRC,
    },
};

/****************************************Fore ground test blocks***************************************/
const FlsTst_BlockConfigType FlsTst_FGndBlocks[1] =
{
    {
        .TestBlockIndex            = 0U,
        .TestBlockBaseAddress      = 0x00000000U,
        .TestBlockSize             = 512U,
        .SignatureAddress      = 0x10000000U,
        .TestAlgorithm         = FLSTST_32BIT_CRC,
    },
};

/****************************************Inject test config***************************************/
FlsTst_InjectBlockConfigType FlsTst_InjectBlocks =
{
    .InjectBlockBaseAddress         = 0x00000000U,
    .InjectBlockSize                = 512U,
    .OriginalSignatureAddress       = 0x10000000U,
    .TestAlgorithm                  = FLSTST_32BIT_CRC,
    .InjectSignatureAddress         = 0x1000000CU,
    .InjectValue                    = 0x5A5A5A5AU,
};

/****************************************The flash test configuration data***************************************/
const FlsTst_ConfigType FlsTst_Config = {
    .BgndBlkConfig  = FlsTst_BGndBlocks,
    .FgndBlkConfig  = FlsTst_FGndBlocks,
    .InjectBlkConfig = &FlsTst_InjectBlocks,
    .MaxBgndBlkNo    = 1U,
    .MaxFgndBlkNo    = 1U,  
};

#ifdef __cplusplus
}
#endif

/** @} */