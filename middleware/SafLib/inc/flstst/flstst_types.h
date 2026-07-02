/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * YUNTU Confidential. This software is owned or controlled by YUNTU and may
 * only be used strictly in accordance with the applicable license terms. By expressly
 * accepting such terms or by downloading, installing, activating and/or otherwise
 * using the software, you are agreeing that you have read, and that you agree to
 * comply with and are bound by, such license terms. If you do not agree to be
 * bound by the applicable license terms, then you may not retain, install,
 * activate or otherwise use the software. The production use license in
 * Section 2.3 is expressly granted for this software.
 */

 /*!
 * @file flstst_types.h
 */

#ifndef FLSTST_TYPES_H
#define FLSTST_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "flstst_config_define.h"

/*==================================================================================================
 *                                             ENUMS
==================================================================================================*/

/**
 * @brief        Current status of the flstst execution state
 */
typedef enum
{
    FLSTST_UNINIT                            = 0x00, /**< FlsTst is uninitialized   */
    FLSTST_INIT                              = 0x01, /**< FlsTst is initialized   */
    FLSTST_RUNNING                           = 0x02, /**< FlsTst is running   */
    FLSTST_ABORTED                           = 0x03, /**< FlsTst is aborted   */
    FLSTST_SUSPENDED                         = 0x04, /**< FlsTst is suspended   */
} FlsTst_StateType;


/**
 * @brief       Type for test result status of foreground flash test
 */
typedef enum
{
    FLSTST_NOT_TESTED                        = 0x00, /**< No foreground run,no result to be read */
    FLSTST_OK                                = 0x01, /**< The last foreground test result is OK */
    FLSTST_NOT_OK                            = 0x02, /**< The last foreground test result is not OK */
} FlsTst_TestResultFgndType;


/**
 * @brief       Type for test result status in background flash test
 */
typedef enum
{
    FLSTST_RESULT_NOT_TESTED                 = 0x00, /**< There is no test result available*/
    FLSTST_RESULT_OK                         = 0x01, /**< The last Flash Test interval has been tested with OK result*/
    FLSTST_RESULT_NOT_OK                     = 0x02, /**< The last Flash Test interval has been tested with NOT-OK result   */
} FlsTst_TestResultType;

/**
 * @brief  Enumeration for foreground check state
 */
typedef enum
{
    FLSTST_BGND_CHECK_INIT                      = 0x00,/**< The test invterval not start*/
    FLSTST_BGND_CHECK_INPROGRESS                = 0x01,/**< The test invterval is in progress*/
    FLSTST_BGND_CHECK_COMPLETE                  = 0x02,/**< The test invterval is complete*/
} FlsTst_BgndStateType;


/**
 * @brief  type specifies the identification (ID) for a Flash block to be tested in
 *         foreground mode.
 */
typedef  uint32_t FlsTst_BlockIdFgndType;

/**
 * @brief      Fls Test Job End Notification Pointer Type
 * @note       Pointer type of FlsTst test completed function
 */
typedef void (*FlsTst_TestCompNotificationType)(void);

/**
 * @brief       Type for algorithm for foreground mode and background mode.
 */
typedef enum
{
    FLSTST_16BIT_CRC              = 0x01, /**< 16-bit CRC calculation */
    FLSTST_32BIT_CRC              = 0x02, /**< 32-bit CRC calculation */
} FlsTst_TestAlgorithmType;

/*==================================================================================================
 *                                        TYPEDEF STRUCT
==================================================================================================*/

/**
 * @brief       Type Declaration to store CRC values.
 */
typedef union
{

    uint32_t Crc32Data;   /**< To get CRC32 value*/
    uint16_t Crc16Data;   /**< To get CRC16 value*/
    uint8_t CrcData4[4];  /**< To store crc value */
} FlsTst_CrcConvertType;


/**
 * @brief       Type declaration for Memory Block
 */
typedef struct
{
    uint32_t TestBlockIndex;  /**< Index of the Flash block */
    uint32_t TestBlockBaseAddress;    /**< Start Address of the Flash block */
    uint32_t TestBlockSize;        /**< Flash test block size */
    uint32_t NumberOfTestedCells; /**< Number of cells to be tested in BGND mode during one scheduled task */
    uint32_t SignatureAddress;/**< Address of the signature reference value of the Flash test block  */
    FlsTst_TestAlgorithmType TestAlgorithm; /**< Test algorithm for foreground mode and background mode */

} FlsTst_BlockConfigType;

#if (FLSTST_INJECT_TEST_API == true)
/**
 * @brief       Type declaration for inject test memory Block
 */
typedef struct
{
    uint32_t InjectBlockBaseAddress;    /**< Start Address of the inject test Flash block */
    uint32_t InjectBlockSize;        /**< Inject test Flash block size */
    uint32_t OriginalSignatureAddress;/**< Address of the signature reference value of the Flash test block without inject value  */
    uint32_t InjectSignatureAddress; /**< Address of the signature reference value of the Flash block with inject value  */
    uint32_t InjectValue; /**< Inject value for the Flash block */
    FlsTst_TestAlgorithmType TestAlgorithm; /**< Test algorithm for the Flash block */
} FlsTst_InjectBlockConfigType;
#endif

/**
 * @brief       Data Structure required for initializing the FLSTST unit
 */
typedef struct
{
    /**
       * @brief    Pointer to Flash Test Block Background configuration.
       */
    const FlsTst_BlockConfigType *BgndBlkConfig;  /**< Pointer to Flash Test Block Background configuration */
    /**
       * @brief    Pointer to Flash Test Block Foreground configuration.
       */
    const FlsTst_BlockConfigType *FgndBlkConfig;  /**< Pointer to Flash Test Block Foreground configuration */
#if (FLSTST_INJECT_TEST_API == true)
    /**
     * @brief   Pointer to Inject Test Block configuration.
     *
     */
    const FlsTst_InjectBlockConfigType *InjectBlkConfig;  /**< Pointer to Inject Test Block configuration */
#endif /* (FLSTST_INJECT_TEST_API == true) */
    /**
      * @brief    Number of test blocks available for the background test.
      */
    uint32_t MaxBgndBlkNo; /**< Number of test blocks available for the background test */
    /**
      * @brief     Number of test blocks available for the foreground test.
      */
    uint32_t MaxFgndBlkNo;  /**< Number of test blocks available for the foreground test */

#if (FLSTST_TEST_COMPLETED_NOTIFICATION_SUPPORTED == true)
    /**
     * @brief    Pointer to flash test complete callback notification.
     */
    FlsTst_TestCompNotificationType BgndCompNotifyFuncPtr;/**< Pointer to Bgnd flash test complete callback notification */
#endif
} FlsTst_ConfigType;

/**
 * @brief     Type Declaration to store values for TestResultBgnd
 */
typedef struct
{
    uint32_t BgndTestIntervalId; /**< This variable will hold the last test interval id of the background test */
    FlsTst_TestResultType BgndTestResult; /**< This variable will hold the last background test result */
} FlsTst_TestResultBgndType;


/**
 * @brief     Type Declaration to store values for TestSignatureBgnd
 */
typedef struct
{
    uint32_t BgndTestIntervalId; /**< This variable will hold the last test interval id of the background test */
    uint32_t BgndSignatureValue; /**< This variable will hold the last background test signature value */
} FlsTst_TestSignatureBgndType;


/**
 * @brief       Type Declaration to store values for TestSignatureFgnd
 */
typedef struct
{
    FlsTst_BlockIdFgndType FgndTestBlockId; /**< This variable will hold the last test interval id of the foreground test */
    uint32_t FgndSignatureValue; /**< This variable will hold the last foreground test signature value */
} FlsTst_TestSignatureFgndType;

/**
 * @brief       Data Structure required for initializing the FLSTST test Block
 */
typedef struct
{
    uint32_t ReadAddress; /**< Variable to store the test block start address */
    uint32_t CalculatedCrc; /**< Variable to store the calculated CRC value */
    uint16_t BgndConfigIndex; /**< Variable to store the index of the test block based on priority */
    FlsTst_BgndStateType BgndCheckState; /**< Variable to store the internal background check state */
} FlsTst_GVarProperType;

/**
 * @brief Test result data structure for background test used in main function
 *
 */
typedef struct
{
    uint32_t TestIntervalId; /**< Variable to store the last test interval id of the background test */
    FlsTst_TestResultType TestResultFlag[FLSTST_MAX_NUMBER_OF_BGND_BLOCKS]; /**< Variable to store the last background test results for all blocks */
    FlsTst_CrcConvertType TestSignature[FLSTST_MAX_NUMBER_OF_BGND_BLOCKS]; /**< Variable to store the last background test signature values for all blocks */

    FlsTst_TestResultType SumResultFlag; /**< The sum result flag */
    uint32_t SumSignature;                /**< The sum signature for all blocks */
} FlsTst_BgndTestResultType;


/**
 * @brief Ecc error detail data structure
 *
 */
typedef struct
{
    uint8_t EccStatus;  /**< This variable will hold the last ECC status */
    uint32_t EccFaultAddress; /**< This variable will hold the last ECC fault address */
} FlsTst_EccErrDetailType;

typedef struct
{
    uint32_t Index;  /**< Index of the Flash block */
    uint32_t ErrSignature; /**< Variable to store the last background test signature values for all blocks */
} FlsTst_ErrBlockType;


/**
 * @brief       Data Structure for background test error details
 */
typedef struct
{
    uint32_t BgndErrIntervalId; /**<  This variable indicates the last interval id */
    uint32_t BgndErrBlockCount; /**< This variable will hold the error block count of the background test in last interval */
    FlsTst_ErrBlockType BgndErrBlock[FLSTST_MAX_NUMBER_OF_BGND_BLOCKS]; /**< This variable will hold the error blocks index of the background test in last interval*/
} FlsTst_BgndErrDetailType;

/**
 * @brief       Data Structure for foreground test error details
 */
typedef struct
{
    uint8_t FgndErrStatus;  /**< This variable indicates  whether a foreground block test error has occurred */
    uint32_t FgndErrBlockIndex; /**< This variable will hold the last error block id of the foreground test*/
    uint32_t FgndErrSignature; /**< This variable will hold the last error foreground test signature value */
} FlsTst_FrngErrDetailType;


/**
 * @brief    Type Declaration to store FlsTst_ErrorDetails
 */
typedef struct
{
    FlsTst_EccErrDetailType EccErrDetail; /**< This variable will hold the last ECC error details */
    FlsTst_FrngErrDetailType FgndErrDetail; /**< This variable will hold the last foreground test error details */
    FlsTst_BgndErrDetailType BgndErrDetail; /**< This variable will hold the last background test error details */
} FlsTst_ErrorDetailsType;


#if (FLSTST_INJECT_TEST_API==true)
/**
 * @brief       Data Structure for inject test error details
 */
typedef struct
{
    uint8_t Status;               /**< This variable will hold the last inject test status*/
    uint32_t InjectErrSignature; /**< Variable to store the last inject test signature */
} FlsTst_InjectErrDetailType;
#endif


#ifdef __cplusplus
}
#endif

#endif // FLSTST_TYPES_H
/** @} */