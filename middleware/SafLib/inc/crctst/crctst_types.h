/**
 * @file    crctst_types.h
 * @version V0.9.0
 *
 * @brief   CrcTst module interface
 * @details API implementation for CrcTst driver
 *
 * @addtogroup CRCTST_MODULE
 * @{
 */

#ifndef CRCTST_TYPES_H
#define CRCTST_TYPES_H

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
 *                                       DEFINES AND MACROS
==================================================================================================*/


/*==================================================================================================
 *                            LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
typedef struct
{
    uint8_t CrcWidth;                 /**< CRC result width */
    uint64_t Polynomial;              /**< CRC Polynomial */
    uint64_t InitialValue;            /**< CRC Initial Value */
    bool InputReflect;           /**< Input data reflect */
    bool OutputReflect;          /**< Output data reflect */
    uint64_t XorValue;                /**< XOR value */
} CrcTst_POLConfigType;
/**
 * @brief   This is a status value returned by the API CrcTst_GetState().
 */
typedef enum
{
    CRCTST_ABORT        = 0x00U, /**< The Crc Test has been cancelled by API CrcTst_Abort(). */
    CRCTST_INIT         = 0x01U, /**< The Crc Test is initialized and can be started. */
    CRCTST_UNINIT       = 0x02U, /**< The Crc Test can be initialized. */
    CRCTST_RUNNING_BGND = 0x03U  /**< The Crc Test is currently executed. */
} CrcTst_StateType;

/**
 * @brief   This is the type of the Crc Test test return if a status is returned from API to the
 *          caller of the API.
 */
typedef enum
{
    CRCTST_E_NOT_OK     = 0x00U, /**< The Crc Test detected at least one single test errors. */
    CRCTST_E_OKAY       = 0x01U, /**< The Crc Test passed without errors. */
    CRCTST_E_NOT_TESTED = 0x02U  /**< There is no Crc Test result available (default). */
} CrcTst_ResultType;

/*==================================================================================================
 *                                             TYPEDEF
==================================================================================================*/
/**
 * @brief   The type specifies the init function.
 */
typedef uint32_t(*CrcTst_CaculFuncType)(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength);
/**
 * @brief   The type specifies the init function.
 */
typedef void (*CrcTst_CompletCallBackType)(void);
/**
 * @brief   This structure contains all the needed data to configure a frontground test.
 */
typedef struct
{
    CrcTst_CaculFuncType CrcTstCaculFunction;   /**< Pointer to the Crc Test calculation function. */
    const uint8_t *CrcTstSignaturData;           /**< Pointer to the data using signature verification */
    uint32_t CrsTstSignatureDataLen;              /*Length of CrcTstSignaturData*/
    const uint32_t *CrcTstSignatureValue;          /**< Pointer to the signature */
} CrcTst_AtomicConfigType;

/**
 * @brief   Configuration data structure of the CrcTst module.
 */
typedef struct
{
    const uint32_t FgndConfigNum;       /**< Number of frontground test configurations. */
    const uint32_t BgndConfigNum;      /**< Number of background test configurations. */
    const CrcTst_AtomicConfigType *FgndConfig;    /**< Pointer to the frontground test configuration. */
    const CrcTst_AtomicConfigType *BgndConfig;    /**< Pointer to the background test configuration. */
    CrcTst_ResultType *FgndResults;    /**< Pointer to results of all atomic test under frontground mode  */
    uint32_t *FgndRegisterSignatureCaculate;   /**< Pointer to the register integrity signature when need to caculate in frontground*/
    CrcTst_ResultType *BgndResults;    /**< Pointer to results of all atomic test under background mode  */
    uint32_t *BgndRegisterSignatureCaculate;   /**< Pointer to the register integrity signature when need to caculate in background*/
    CrcTst_CompletCallBackType CrcTstCompletCallBack;          /**< Pointer to the Crc Test completion callback function */
} CrcTst_ConfigType;

/**
 * @brief   State structure for the CrcTst driver
 */
typedef struct
{
    const CrcTst_ConfigType *CrcTstConfig;                      /**< Pointer to the configuration data */
    CrcTst_StateType State;                                     /**< Current Crc Test execution state */
    uint32_t TestId;
    CrcTst_ResultType FgndResult;                               /**< Last test result in frontground mode */
    uint32_t FgndSignErrCnt;                                      /**< Signature error counters in frontground mode */
    CrcTst_ResultType BgndResult;                               /**< Last test result in background mode */
    uint32_t BgndSignErrCnt;                                      /**< Signature error counters in background mode */
    CrcTst_ResultType LastFgndResult;                           /**< Last BgndResult test result in background mode */
} CrcTst_DriverStateType;

#ifdef __cplusplus
}
#endif

#endif /* CRCTST_TYPES_H */
/** @} */
