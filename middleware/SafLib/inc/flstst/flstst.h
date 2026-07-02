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
* @file flstst.h
*/

#ifndef FLSTST_H
#define FLSTST_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
*                                        INCLUDE FILES
=================================================================================================*/
#include "flstst_types.h"
#include "crc_driver.h"
#if(FLSTST_SAFMGR_SUPPORTED == true)
#include "safmgr_types.h"
#endif /* #if (FLSTST_SAFMGR_SUPPORTED == true) */

/*==================================================================================================
*                                      DEFINES AND MACROS
==================================================================================================*/
/** @brief FlsTst initialized*/
#define FLSTST_INITIALIZED                 (bool)1U
/** @brief FlsTst uninitialized*/
#define FLSTST_UNINITIALIZED               (bool)0U
/** @brief The initialized result for CRC16*/
#define FLSTST_CRC16_INITIAL_VALUE         (uint16_t)0xFFFFU
/** @brief The initialized result for CRC8*/
#define FLSTST_CRC8_INITIAL_VALUE          (uint8_t)0xFFU
/** @brief The initialized result for CRC32*/
#define FLSTST_CRC32_INITIAL_VALUE         (uint32_t)0x00000000U

/** @brief FlsTst zero*/
#define FLSTST_ZERO                        (uint8_t)0x00
/** @brief FlsTst one*/
#define FLSTST_ONE                         (uint8_t)0x01
/** @brief FlsTst two*/
#define FLSTST_TWO                         (uint8_t)0x02
/** @brief FlsTst three*/
#define FLSTST_THREE                       (uint8_t)0x03
/** @brief FlsTst four*/
#define FLSTST_FOUR                        (uint8_t)0x04
/** @brief FlsTst five*/
#define FLSTST_SIX                         (uint8_t)0x06
/** @brief FlsTst seven*/
#define FLSTST_EIGHT                       (uint8_t)0x08
/** @brief FlsTst nine*/
#define FLSTST_NINE                        (uint8_t)0x09
/** @brief FlsTst ten*/
#define FLSTST_TEN                         (uint8_t)0x0A


#define FLSTST_ECC_ERR_FLAGS_MASK          (EFM_STS_UNRECOVERR_MASK|\
                                              EFM_STS_RECOVERR_MASK)



/*==================================================================================================
 *                                         EXTERNAL CONSTANTS
==================================================================================================*/

#if (FLSTST_SAFMGR_SUPPORTED == true)
/** @brief   FlsTst driver fault injection test object structure */
#if(FLSTST_INJECT_TEST_API == true)
extern const SafMgr_TestObjectType FlsTst_InjectTestObject;
#endif
/** @brief   FlsTst driver startup test object structure */
extern const SafMgr_TestObjectType FlsTst_StartupTestObject ;

/** @brief   FlsTst driver runtime test object structure */
extern const SafMgr_TestObjectType FlsTst_RuntimeTestObject ;

#endif /* #if (FLSTST_SAFMGR_SUPPORTED == true) */

/*==================================================================================================
 *                                        FUNCTION PROTOTYPES
==================================================================================================*/

/**
 * @brief            Service for aborting the Flash Test.
 * @details
 * @return           void
 */
void FlsTst_Abort(void);

/**
 * @brief            Service for Flash Test De-Initialization.
 * @details
 * @return           void
 */
void FlsTst_DeInit(void);

/**
 * @brief            Service returns the current Flash Test exection state.
 * @details
 * @return           FlsTst_StateType
 */
FlsTst_StateType FlsTst_GetCurrentState(void);


/**
 * @brief            Service returns error detais monitored from the Flash module.
 * @details
 * @return           FlsTst_ErrorDetailsType
 */
FlsTst_ErrorDetailsType FlsTst_GetErrorDetails(void);

/**
 * @brief            Service returns the Background Flash Test result.
 * @details
 * @return           FlsTst_Var
 */
FlsTst_TestResultBgndType FlsTst_GetTestResultBgnd(void);

/**
 * @brief            Service returns the Foreground Flash Test result.
 * @details
 * @return           FlsTst_TestResultFgndType
 */
FlsTst_TestResultFgndType FlsTst_GetTestResultFgnd(void);

/**
 * @brief            Service returns the Flash Test result in background mode.
 * @details
 * @return           FlsTst_TestSignatureBgndType
 */
FlsTst_TestSignatureBgndType FlsTst_GetTestSignatureBgnd(void);

/**
 * @brief            Service returns the Flash Test result in foreground mode.
 * @details
 * @return           FlsTst_TestSignatureFgndType
 */
FlsTst_TestSignatureFgndType FlsTst_GetTestSignatureFgnd(void);

/**
 * @brief            Service for Flash Test initialization.
 * @details
 * @param[in]        ConfigPtr Pointer to configuration set
 * @return           void
 */
void FlsTst_Init(const FlsTst_ConfigType *ConfigPtr);

/**
 * @brief            Service for executing the Flash Test in background mode.
 * @details
 * @return           void
 */
void FlsTst_MainFunction(void);

/**
 * @brief            Service for continuing the Flash Test at the point it was suspended.
 * @details
 * @return           void
 */
void FlsTst_Resume(void);

/**
 * @brief            Service for executing foreground Flash Test.
 * @details
 * @param[in]        FgndBlockId Number of the foreground test to be executed. This is dependent on configuration.
 * @return           void
 */
void FlsTst_StartFgnd(FlsTst_BlockIdFgndType FgndBlockId);

/**
 * @brief            Service for suspending current operation of the Flash Test, until FlsTst_Resume is called.
 * @details
 * @return           void
 */
void FlsTst_Suspend(void);

/**
 * @brief            The function FlsTst_TestCompleted shall be called every time when a complete test cycle had been tested.
 * @details
 * @return           void
 */
void FlsTst_TestCompletedNotification(void);

/**
 * @brief            Service executes a test of ECC hardware. This is only applicable in case the hardware provices such functionality.
 * @details
 * @return           void
 */
void FlsTst_TestEcc(void);

#if (FLSTST_INJECT_TEST_API == true)

/**
 * @brief           Service for executing the Flash Test in inject mode.
 *
 * @return void
 */
void FlsTst_StartInject(void);

/**
 * @brief           Service for getting the result of inject test.
 *
 * @return FlsTst_TestResultType
 * @retval FLSTST_RESULT_OK Inject test result is OK
 * @retval FLSTST_RESULT_NOT_OK Inject test result is not OK
 * @retval FLSTST_NOT_TESTED Inject test is not tested
 */
FlsTst_TestResultType FlsTst_GetTestResultInject(void);

/**
 * @brief          Service for getting the signature of inject test.
 *
 * @return uint32_t
 */
uint32_t FlsTst_GetTestSignatureInject(void);
#endif /* (FLSTST_INJECT_TEST_API == true) */

#if (FLSTST_SAFMGR_SUPPORTED == true)
/**
 * @brief service for initialization of the FlsTst module for SafMgr.
 *
 * @return bool
 * @retval true initialization was successful
 * @retval false initialization was not successful
 */
bool FlsTst_SafMgrInit(void);

/**
 * @brief service for de-initialization of the FlsTst module for SafMgr.
 *
 * @return bool
 * @retval true de-initialization was successful
 * @retval false de-initialization was not successful
 */
bool FlsTst_SafMgrDeInit(void);

/**
 * @brief service for startup test main function of the FlsTst module for SafMgr.
 *
 * @return bool
 * @retval true startup test main function was successful
 * @retval false startup test main function was not successful
 */
bool FlsTst_SafMgrStartupMain(void);

/**
 * @brief service for runtime test main function of the FlsTst module for SafMgr.
 *
 * @return bool
 * @retval true main function was successful
 * @retval false main function was not successful
 */
bool FlsTst_SafMgrRuntimeMain(void);

#if (FLSTST_INJECT_TEST_API == true)
/**
 * @brief service for inject test main function of the FlsTst module for SafMgr.
 *
 * @return bool
 * @retval true main function was successful
 * @retval false main function was not successful
 */

bool FlsTst_SafMgrInjectMain(void);
#endif /* (FLSTST_INJECT_TEST_API == true) */

/**
 * @brief service for getting the startup test result of the FlsTst module for SafMgr.
 *
 * @return SafMgr_ResultType
 * @retval SAFMGR_RESULT_OK startup test result is OK
 * @retval SAFMGR_RESULT_NOT_OK startup test result is not OK
 * @retval SAFMGR_RESULT_NOT_TESTED startup test is not tested
 */
SafMgr_ResultType FlsTst_SafMgrGetStartupRes(void);

/**
 * @brief service for getting the runtime test result of the FlsTst module for SafMgr.
 *
 * @return SafMgr_ResultType
 * @retval SAFMGR_RESULT_OK runtime test result is OK
 * @retval SAFMGR_RESULT_NOT_OK runtime test result is not OK
 * @retval SAFMGR_RESULT_NOT_TESTED runtime test is not completed
 */
SafMgr_ResultType  FlsTst_SafMgrGetRuntimeRes(void);

#if (FLSTST_INJECT_TEST_API == true)
/**
 * @brief service for getting the inject test result of the FlsTst module for SafMgr.
 *
 * @return SafMgr_ResultType
 * @retval SAFMGR_RESULT_OK inject test result is OK
 * @retval SAFMGR_RESULT_NOT_OK inject test result is not OK
 * @retval SAFMGR_RESULT_NOT_TESTED inject test is not completed
 */
SafMgr_ResultType  FlsTst_SafMgrGetInjectRes(void);
#endif /* (FLSTST_INJECT_TEST_API == true) */

/**
 * @brief service for getting the startup test err details of the FlsTst module for SafMgr.
 *
 * @param[out] FrngErrDetail  Pointer to the structure of startup error detail data.
 * @return void
 */
void FlsTst_SafMgrStartupGetErr(FlsTst_FrngErrDetailType *FrngErrDetail);

/**
 * @brief service for getting the runtime test err details of the FlsTst module for SafMgr.
 *
 * @param[out]  BgndErrDetail  Pointer to the structure of runtime error detail data.
 * @return void
 */
void FlsTst_SafMgrRuntimeGetErr(FlsTst_BgndErrDetailType *BgndErrDetail);

#if (FLSTST_INJECT_TEST_API == true)
/**
 * @brief service for getting the inject test err details of the FlsTst module for SafMgr.
 *
 * @param[out]  InjectErrDetail  Pointer to the structure of inject error detail data.
 * @return void
 */
void FlsTst_SafMgrInjectGetErr(FlsTst_InjectErrDetailType *InjectErrDetail);
#endif /* (FLSTST_INJECT_TEST_API == true) */

#endif /* (FLSTST_SAFMGR_SUPPORTED == true) */



#ifdef __cplusplus
}
#endif

#endif // FLSTST_H
/** @} */