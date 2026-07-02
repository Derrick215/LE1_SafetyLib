/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file crctst_config.c
 * @brief 
 * 
 */

#include <stddef.h>
#include "crctst_config.h"
/*================================================================================================== */

/*==================================================================================================*/
          
          
extern uint32_t CrcTst_CalculateCRC16(const uint8_t* CrcTstDataPtr, uint32_t CrcTstLength);

extern uint32_t CrcTst_CalculateCRC32(const uint8_t* CrcTstDataPtr, uint32_t CrcTstLength);

/*CRC signature verification input data*/
static const uint8_t CrcTst_SignatureDataIn[9] = {0X33, 0X22, 0X55, 0XAA, 0XBB, 0XCC, 0XDD, 0XEE, 0XFF};
/*CRC signature verification result data*/
static const uint32_t CrcTst_SignatureResult[2] = { 
    0xF53F,0xB0AE863D
};




/* define atomic test runing under front-ground mode*/
static const CrcTst_AtomicConfigType CrcTst_AtomicFrontGroundConfig[1] =
{
    {
        CrcTst_CalculateCRC16,/**< Pointer to the Crc Test calculation function. */
        CrcTst_SignatureDataIn,/**< Pointer to the data using signature verification */
        9U,/*Length of CrcTstSignaturData*/
        &CrcTst_SignatureResult[0]/**< Pointer to the signature */
    },
};

/* define atomic test runing under back-ground mode*/
static const CrcTst_AtomicConfigType CrcTst_AtomicBackGroundConfig[1] =
{
    {
        CrcTst_CalculateCRC32,/**< Pointer to the Crc Test calculation function. */
        CrcTst_SignatureDataIn,/**< Pointer to the data using signature verification */
        9U,/*Length of CrcTstSignaturData*/
        &CrcTst_SignatureResult[1]/**< Pointer to the signature */
    },
};

 /**< Results of all atomic test under frontground mode  */
static CrcTst_ResultType AtomicFgndResults[1];

 /**< Results of all atomic test under background mode  */
static CrcTst_ResultType AtomicBgndResults[1];

CrcTst_ConfigType CrcTst_Config = 
{
 1U,/**< Number of frontground test configurations. */
 1U, /**< Number of background test configurations. */
  CrcTst_AtomicFrontGroundConfig,/**< Pointer to the frontground test configuration. */
  CrcTst_AtomicBackGroundConfig, /**< Pointer to the background test configuration.*/
  AtomicFgndResults,/**< Pointer to results of all atomic test under frontground mode  */
  NULL,/**< Pointer to the register integrity signature when need to caculate in frontground*/
  AtomicBgndResults,/**< Pointer to results of all atomic test under background mode  */
  NULL, /**< Pointer to the register integrity signature when need to caculate in background*/
  TestCRC_Complete/**< Pointer to the Crc Test completion callback function */
};