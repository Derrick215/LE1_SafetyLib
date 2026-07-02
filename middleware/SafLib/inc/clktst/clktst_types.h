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

#ifndef CLKTST_TYPES_H
#define CLKTST_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif


/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>


/*==================================================================================================
 *                                            ENUMS
==================================================================================================*/
typedef enum
{
    CLKTST_UNINIT               = 0U,           /**< ClkTst is not initialized */
    CLKTST_INITED               = 1U            /**< ClkTst is initialized */
} ClkTst_StateType;

/**
 * @brief This enumeration defines the supported types of error detection.
 */
typedef enum
{
    OUT_OF_RANGE_ERROR          = 0U,           /**< OUTRNG, the monitored clk frequency is out of 
                                                     range. */
} ClkTst_CheckErrorType;

/**
 * @brief This enumeration defines the possible test results for the CLKTST module.
 */
typedef enum
{
    CLKTST_RESULT_NOT_TESTED    = 0x00U,        /**< ClkTst not executed */
    CLKTST_RESULT_OK            = 0x01U,        /**< ClkTst passed */
    CLKTST_RESULT_NOT_OK        = 0x02U         /**< ClkTst failed */
} ClkTst_ResultType;

/**
 * @brief This enumeration defines the possible test results for each item.
 */
typedef enum
{
    CLKTST_ITEM_NOT_TESTED      = 0x00U,        /**< Items that do not need testing */
    CLKTST_ITEM_PASS            = 0x01U,        /**< Items test passed */
    CLKTST_ITEM_FAILED          = 0x02U         /**< Items test failed */
} ClkTst_ItemResultType;

/**
 * @brief This enumeration defines the CMU channel name.
 */
typedef enum
{
    CLKTST_CHANNEL_CMU0         = 0x00U,        /**< Channel 0, monitor FIRC */
    CLKTST_CHANNEL_CMU1         = 0x01U,        /**< Channel 1, monitor FXOSC */
} ClkTst_ChannelName;

/**
 * @brief This enumeration defines the name of the monitored clock in CMU.
 */
typedef enum
{
    CLKTST_CLK_ID_FIRC          = 0x00U,        /**< Clock FIRC */
    CLKTST_CLK_ID_FXOSC         = 0x01U,        /**< Clock FXOSC */
} ClkTst_ClockID;

/*==================================================================================================
 *                                        TYPEDEF STRUCT
==================================================================================================*/
/**
 * @brief This structure contains all the configuration content for ClkTst.
 */
typedef bool ClkTst_ConfigType;

typedef struct
{
    ClkTst_ResultType result;                      /**< ClkTst result */
    ClkTst_ItemResultType* channelResult;          /**< ClkTst channel result */
} ClkTst_DetailResultType;

#ifdef __cplusplus
}
#endif

#endif
