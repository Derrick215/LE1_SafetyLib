/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * YUNTU Confidential. This software is owned or controlled by YUNTU and may
 * only be used strictly in accordance with the applicable license terms. By
 * expressly accepting such terms or by downloading, installing, activating
 * and/or otherwise using the software, you are agreeing that you have read, and
 * that you agree to comply with and are bound by, such license terms. If you do
 * not agree to be bound by the applicable license terms, then you may not
 * retain, install, activate or otherwise use the software. The production use
 * license in Section 2.3 is expressly granted for this software.
 */

/*!
 * @file ecctst_types.h
 */

#ifndef ECCTST_TYPES_H
#define ECCTST_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include "ecctst_config_define.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/*==================================================================================================
 *                                            ENUMS
=================================================================================================*/
/** @brief type of flash ecc test result status*/
typedef enum {
  FLSECC_NOT_TESTED = 0x00, /**< The test is not running,no result to be read */
  FLSECC_OK = 0x01,         /**< The test result is OK */
  FLSECC_NOT_OK = 0x02,     /**< The test result is not OK */
} FlsEcc_ResultStatusType;

/** @brief  status of the flsecc test execution state    */
typedef enum {
  FLSECC_UNINIT = 0x00,    /**< FlsEcc test is uninitialized   */
  FLSECC_INIT = 0x01,      /**< FlsEcc test is initialized   */
  FLSECC_RUNNING = 0x02,   /**< FlsEcc test is running   */
  FLSECC_COMPLETED = 0x03, /**< FlsEcc test is aborted   */
} FlsEcc_StatusType;

/** @brief type of Ram ecc test result status*/
typedef enum {
  RAMECC_NOT_TESTED = 0x00, /**< The test is not running,no result to be read */
  RAMECC_OK = 0x01,         /**< The test result is OK */
  RAMECC_NOT_OK = 0x02,     /**< The test result is not OK */
} RamEcc_ResultStatusType;

/** @brief  status of the ram ecc test execution state    */
typedef enum {
  RAMECC_UNINIT = 0x00,    /**< RamEcc test is uninitialized   */
  RAMECC_INIT = 0x01,      /**< RamEcc test is initialized   */
  RAMECC_RUNNING = 0x02,   /**< RamEcc test is running   */
  RAMECC_COMPLETED = 0x03, /**< RamEcc test is aborted   */
} RamEcc_StatusType;
/** @brief type of ecc test result status*/
typedef enum {
  ECCTST_NOT_TESTED =
      0x00U,             /**< The test is not running,no result to be read */
  ECCTST_OK = 0x01U,     /**< The test result is OK */
  ECCTST_NOT_OK = 0x02U, /**< The test result is not OK */
} EccTst_ResultStatusType;

/** @brief  Ecc object enum*/
typedef enum {
  ECCTST_NO_TEST = 0x00U,   /**< NO test object*/
  ECCTST_CAN_ECC = 0x01U,   /**< CAN ECC */
  ECCTST_RAM_ECC = 0x02U,   /**< RAM ECC */
  ECCTST_FLASH_ECC = 0x04U, /**< FLASH ECC*/
  ECCTST_ALL_ECC = 0x07U,   /**< ALL OBJECT*/
} EccTst_ObjectIdType;

/* @brief  Ecc test result detail type */
typedef enum {
  ECCTST_RAM_NO_ERROR = 0x00U,                 /**< Ram no error */
  ECCTST_RAM_SINGLE_CORRECTABLE_ERROR = 0x01U, /**<Ram single correctable err*/
  ECCTST_RAM_NON_CORRECTABLE_ERROR = 0x02U,    /**< Ram non correctable error */
} RamEccErrorModeType;
/*==================================================================================================
 *                                        TYPEDEF STRUCT
=================================================================================================*/
/**
 * @brief type of flash address
 *
 */
typedef uint32_t FlsEcc_AddressType;

/** @brief Flash ecc error interrupt notification type */
typedef void (*FlsEcc_NotificationType)(void);

/** @brief Flash ecc test block configuration type*/
typedef struct {
  uint8_t BlockIndex; /*!< Flash ecc test block index */
#if 0
        FlsEcc_AddressType OneBitTestAddr;    /*!< Flash ecc one bit test address */
#endif
  FlsEcc_AddressType TwoBitTestAddr; /*!< Flash ecc two bit test address */
  uint16_t TestDataSize;             /*!< Flash ecc test data size */
} FlsEcc_BlockConfigType;

/** @brief Flash ecc configuration type */
typedef struct {
  bool ErrIntcEnable; /*!< Flash ecc error interrupt enable */
  FlsEcc_NotificationType
      ErrIntcNotification; /*!< Flash ecc error interrupt notification */
  uint8_t TestBlockNum;    /*!< Flash ecc test blocks number */
  FlsEcc_BlockConfigType const
      *TestBlockPtr; /*!< Flash ecc test blocks configuration pointer */
} FlsEcc_ConfigType;

typedef struct {
  bool ErrIntcEnable;        /*!< Ram ecc error interrupt enable */
  uint32_t InjectAddress;    /*!< Ram ecc inject address */
  bool InjectDataEnable;     /*!< Ram ecc inject data enable */
  uint32_t InjectDataBit;    /*!< Ram ecc inject data bit */
  bool InjectCheckBitEnable; /*!< Ram ecc inject Check bit enable */
  uint32_t InjectCheckBit;   /*!< Ram ecc inject Check bit */
} RamEcc_ConfigType;

/***/
typedef struct {
  FlsEcc_StatusType TestStatus; /*!< Flash ecc test status */
  uint8_t RunningBlockIndex;    /*!< Flash ecc test running block index */
} FlsEcc_RunningStatusType;

typedef struct {
  RamEcc_StatusType TestStatus; /*!< Ram ecc test status */
} RamEcc_RunningStatusType;

/** @brief Flash ecc test result structure*/
typedef struct {
#if 0
        FlsEcc_ResultStatusType OneBitTestResult[ECCTST_FLASH_ECC_MAX_BLOCK_NUM];    /*!< Flash ecc one bit test result */
#endif
  FlsEcc_ResultStatusType
      TwoBitTestResult[ECCTST_FLASH_ECC_MAX_BLOCK_NUM]; /*!< Flash ecc two bit
                                                           test result */
} FlsEcc_ResultType;

typedef struct {
  RamEcc_ResultStatusType TwoBitTestResult; /*!< Ram ecc test result */
} RamEcc_ResultType;

typedef struct {
  RamEccErrorModeType RamEccErrorMode; /*!< Ram ecc error mode */
  uint32_t RamEccErrorAddress;         /*!< Ram ecc error address */
} RamEcc_ResultDetailType;

typedef struct {
  uint32_t InjectAddress; /*!< Ram ecc inject address */
} RamEccErrorType;

/** @brief type of ecc test configuration data */
typedef struct {
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
  FlsEcc_ConfigType const
      *FlsEccConfig; /**< Flash ecc test configuration pointer */
#endif
#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
  RamEcc_ConfigType const
      *RamEccConfig; /**< Ram ecc test configuration pointer */
#endif
} EccTst_ConfigType;

/** @brief type of ecc test error detail */
typedef struct {
#if defined(ECCTST_ENABLE_FLASH_ECC_TEST)
  FlsEcc_ResultType
      FlsEccResultDetails; /**< Flash ecc test error detail pointer */
#endif
#if defined(ECCTST_ENABLE_RAM_ECC_TEST)
  RamEcc_ResultDetailType RamEccResultDetails;
#endif
} EccTst_InjectErrDetailType;

#ifdef __cplusplus
}
#endif

#endif // ECCTST_TYPES_H
       /** @} */