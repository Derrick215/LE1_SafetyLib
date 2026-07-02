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
 * @file stktst_types.h
 */

#ifndef STKTST_TYPES_H
#define STKTST_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/*=================================================================================================
 *                                        INCLUDE FILES
=================================================================================================*/
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*==================================================================================================
 *                                       DEFINES AND MACROS
==================================================================================================*/

/**
 * @brief   Service ID number for all StkTst driver services
 */
/** @brief API Service ID for StkTst_Init */
#define STKTST_SID_INIT                 (0x00U)
/** @brief API Service ID for StkTst_DeInit */
#define STKTST_SID_DEINIT               (0x01U)
/** @brief API Service ID for StkTst_InjectFault */
#define STKTST_SID_INJECT_FAULT         (0x02U)
/** @brief API Service ID for StkTst_MainFunction */
#define STKTST_SID_MAIN_FUNCTION        (0x03U)
/** @brief API Service ID for StkTst_GetResult */
#define STKTST_SID_GET_RESULT           (0x04U)

/**
 * @brief   StkTst development errors
 */
/** @brief API StkTst_Init service called while the StkTst driver has already been initialised. */
#define STKTST_E_ALREADY_INITIALIZED    (0x00U)
/** @brief API StkTst_Init service called with wrong parameter. */
#define STKTST_E_INIT_FAILED            (0x01U)
/** @brief API service used without module initialization. */
#define STKTST_E_UNINIT                 (0x02U)
/** @brief StkTst API service is called using an invalid pointer (e.g. the pointer should not be NULL).  */
#define STKTST_E_PARAM_POINTER          (0x03U)

/*==================================================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
 * @brief   This enumerated type will contain the possible states of the StkTst driver.
 */
typedef enum
{
    STKTST_UNINIT               = 0x00U,    /**< StkTst driver is not initialized */
    STKTST_INIT                 = 0x01U     /**< StkTst driver is initialized */
} StkTst_StatusType;

/**
 * @brief   This enumerated type will contain the possible results of all tests.
 */
typedef enum
{
    STKTST_RESULT_NOT_TESTED    = 0x00U,    /**< Test not executed */
    STKTST_RESULT_OK            = 0x01U,    /**< Test passed */
    STKTST_RESULT_NOT_OK        = 0x02U     /**< Test failed */
} StkTst_ResultType;

/*==================================================================================================
 *                                             TYPEDEF
==================================================================================================*/
/**
 * @brief   The type specifies the stack address.
 */
typedef uint32_t StkTst_AddrType;

/**
 * @brief   The type specifies the stack pad value.
 */
typedef uint32_t StkTst_PadType;

/**
 * @brief   The type specifies the stack size.
 */
typedef uint32_t StkTst_SizeType;

/**
 * @brief   The type specifies the stack signature.
 */
typedef uint32_t StkTst_SignType;

/**
 * @brief   The type specifies the notification.
 */
typedef void (*StkTst_NotifyType)(void);

/**
 * @brief   The type specifies the init function.
 */
typedef bool(*StkTst_InitFunctionType)(void);

/**
 * @brief   The type specifies the De-init function.
 */
typedef bool(*StkTst_DeInitFunctionType)(void);

/**
 * @brief   The type specifies the main function.
 */
typedef bool(*StkTst_MainFunctionType)(void);

/**
 * @brief   The type specifies the get result function.
 */
typedef StkTst_ResultType(*StkTst_GetResultFunctionType)(void);

/**
 * @brief   The type specifies the get error details function.
 */
typedef void (*StkTst_GetErrorFunctionType)(void *);

/**
 * @brief   This structure contains all the needed data to configure the test object.
 */
typedef struct
{
    StkTst_InitFunctionType InitFunc;           /**< Pointer to the init function */
    StkTst_DeInitFunctionType DeInitFunc;       /**< Pointer to the de-init function */
    StkTst_MainFunctionType MainFunc;           /**< Pointer to the main function */
    StkTst_GetResultFunctionType GetResFunc;    /**< Pointer to the get result function */
    StkTst_GetErrorFunctionType GetErrFunc;     /**< Pointer to the get error details function */
} StkTst_TestObjectType;

/**
 * @brief   Definition of the configuration structure for the StkTst driver.
 */
typedef struct
{
    StkTst_AddrType TopAddr;    /**< Stack top address */
    StkTst_AddrType BotAddr;    /**< Stack bottom address */
    StkTst_PadType PadValue;    /**< Stack pad value */
    StkTst_PadType InjValue;    /**< Stack injected value */
    StkTst_SizeType DetSize;    /**< Stack detection region size */
    StkTst_SignType OrgSign;    /**< Stack pad original signature */
    StkTst_SignType InjSign;    /**< Stack pad injected signature */
    StkTst_NotifyType OvfCbk;   /**< Stack overflow notification */
} StkTst_ConfigType;

/**
 * @brief   State structure for the CorTst driver
 */
typedef struct
{
    bool InjEn;                      /**< Inject enable */
    StkTst_StatusType State;            /**< Current StkTst execution state */
    StkTst_ResultType Result;           /**< Last StkTst execution result */
    const StkTst_ConfigType *Config;    /**< Pointer to the configuration data */
} StkTst_DriverStateType;

#ifdef __cplusplus
}
#endif

#endif /* STKTST_TYPES_H */

/** @} */
