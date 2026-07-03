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
 * @file wdgtst_types.h
 */

#ifndef WDGTST_TYPES_H
#define WDGTST_TYPES_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "wdg_driver.h"
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

/*==================================================================================================
 *                                       DEFINES AND MACROS
==================================================================================================*/
/**
 * @brief   Service ID number for all WdgTst driver services
 */
/** @brief API Service ID for WdgTst_Init */
#define WDGTST_SID_INIT         (0x00U)
/** @brief API Service ID for WdgTst_DeInit */
#define WDGTST_SID_DEINIT       (0x01U)
/** @brief API Service ID for WdgTst_InjectFault */
#define WDGTST_SID_INJECT_FAULT (0x02U)
/** @brief API Service ID for WdgTst_Start */
#define WDGTST_SID_START        (0x03U)
/** @brief API Service ID for WdgTst_GetResult */
#define WDGTST_SID_GET_RESULT   (0x04U)

/**
 * @brief   WdgTst possible interrupt masks.
 */
/**< No interrupt mask */
#define WDGTST_INT_MASK_NONE    (0x00U)
/**< WDG interrupt mask */
#define WDGTST_INT_MASK_WDG     (0x01U)

/*==================================================================================================
 *                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
/**
 * @brief   This enumerated type will contain the possible states of the WdgTst driver.
 */
typedef enum
{
    WDGTST_UNINIT   = 0x00U,    /**< WdgTst driver is not initialized */
    WDGTST_INIT     = 0x01U     /**< WdgTst driver is initialized */
} WdgTst_StatusType;

/**
 * @brief   This enumerated type will contain the possible results of all tests.
 */
typedef enum
{
    WDGTST_RESULT_NOT_TESTED    = 0x00U,    /**< Test not executed */
    WDGTST_RESULT_OK            = 0x01U,    /**< Test passed */
    WDGTST_RESULT_NOT_OK        = 0x02U     /**< Test failed */
} WdgTst_ResultType;

/*==================================================================================================
 *                                             TYPEDEF
==================================================================================================*/
/**
 * @brief   The type specifies the WdgTst possible interrupt masks.
 */
typedef uint8_t WdgTst_IntMaskType;

/**
 * @brief   The type specifies the notification.
 */
typedef void (*WdgTst_NotifyType)(void);

/**
 * @brief   The type specifies the init function.
 */
typedef bool(*WdgTst_InitFunctionType)(void);

/**
 * @brief   The type specifies the De-init function.
 */
typedef bool(*WdgTst_DeInitFunctionType)(void);

/**
 * @brief   The type specifies the main function.
 */
typedef bool(*WdgTst_MainFunctionType)(void);

/**
 * @brief   The type specifies the get result function.
 */
typedef WdgTst_ResultType(*WdgTst_GetResultFunctionType)(void);

/**
 * @brief   WDG callback type.
 */
typedef void (*Wdg_CallbackType)(void);

/**
 * @brief   This structure contains all the needed data to configure the test object.
 */
typedef struct
{
    WdgTst_InitFunctionType InitFunc;           /**< Pointer to the init function */
    WdgTst_DeInitFunctionType DeInitFunc;       /**< Pointer to the de-init function */
    WdgTst_MainFunctionType MainFunc;           /**< Pointer to the main function */
    WdgTst_GetResultFunctionType GetResFunc;    /**< Pointer to the get result function */
} WdgTst_TestObjectType;

/**
 * @brief   WDG configuration structure.
 */
typedef struct
{
    wdg_user_config_t Config;   /**< Pointer to the WDG configuration data */
    Wdg_CallbackType Callback;  /**< Pointer to the WDG callback function */
} Wdg_ConfigType;

/**
 * @brief   Definition of the configuration structure for the WdgTst driver.
 */
typedef struct
{
    const Wdg_ConfigType *WdgConfig; /**< Pointer to the WDG configuration data */
} WdgTst_ConfigType;

/**
 * @brief   State structure for the WdgTst driver
 */
typedef struct
{
    WdgTst_IntMaskType TrgMask;         /**< Mask of triggered interrupts  */
    WdgTst_StatusType State;            /**< Current WdgTst execution state */
    WdgTst_ResultType Result;           /**< Last WdgTst execution result */
    const WdgTst_ConfigType *Config;    /**< Pointer to the configuration data */
} WdgTst_DriverStateType;

#ifdef __cplusplus
}
#endif

#endif /* WDGTST_TYPES_H */

/** @} */
