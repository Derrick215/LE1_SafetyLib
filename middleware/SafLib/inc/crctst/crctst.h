/**
*   @file    crctst.h
*   @version
*
*   @brief   AUTOSAR CrcTst module interface
*   @details API implementation for CrcTst driver
*
*   @addtogroup CRCTST_MODULE
*   @{
*/
#ifndef CRCTST_H
#define CRCTST_H

#ifdef __cplusplus
extern "C"{
#endif

/**
* @page misra_violations MISRA-C:2004 violations
*
*/

/*=================================================================================================
*                                        INCLUDE FILES
=================================================================================================*/
#include "crctst_types.h"
#include "crctst_define.h"
#if (CRCTST_SAFMGR_SUPPORTED == true)
#include "SafMgr_Types.h"
#endif
/*==================================================================================================
*                                             ENUMS
==================================================================================================*/

/*==================================================================================================
 *                                  GLOBAL CONSTANT DECLARATIONS
==================================================================================================*/
#if (CRCTST_SAFMGR_SUPPORTED == true)
extern const SafMgr_TestObjectType CrcTst_InjectTestObject;
extern const SafMgr_TestObjectType CrcTst_StartupTestObject;
extern const SafMgr_TestObjectType CrcTst_RuntimeTestObject;
#endif
/*==================================================================================================
*                                             TYPEDEF
==================================================================================================*/

/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/**
 * @brief       Service for initialization and change of state of the Crc Test
 * @param[in]   ConfigPtr Pointer to the selected configuration set
 * @return      void
 */
void CrcTst_Init(const CrcTst_ConfigType *ConfigPtr);
/**
 * @brief       Service to change from CRCTST_ABORT or CRCTST_INIT to CRCTST_UNINIT state
 * @param[in]   void
 * @return      void
 */
void CrcTst_DeInit(void);
/**
 * @brief       Service to change from CRCTST_Runing_BGND or CRCTST_INIT to CRCTST_Abort state
 * @param[in]   void
 * @return      void
 */
void CrcTst_Abort(void);
/**
 * @brief       Service to get the register signature.
 * @param[in]   void
 * @return      CrcTst_ResultType
 * @retval      CRCTST_E_OKAY functon is executed successfully
 * @retval      CRCTST_E_NOT_OK parameter or state is not valid
 */
CrcTst_ResultType CrcTst_GetRegisterSigture(void);
/**
 * @brief       Service to get the module CrcTst state.
 * @param[in]   void
 * @return      CrcTst_StateType Module CrcTst state
 */
CrcTst_StateType CrcTst_GetState(void);
/**
 * @brief       Service to get the last result of the foreground test.
 * @param[in]   void
 * @return      CrcTst_ResultType
 * @retval      CRCTST_E_NOT_TESTED Not tested yet
 * @retval      CRCTST_E_OKAY No errors detected
 * @retval      CRCTST_E_NOT_OK At least one error detected
 */
CrcTst_ResultType CrcTst_GetFgndResult(void);
/**
 * @brief       Service to get the current result of the background test
 * @param[in]   void
 * @return      CrcTst_ResultType
 * @retval      CRCTST_E_NOT_TESTED Not tested yet
 * @retval      CRCTST_E_OKAY No errors detected
 * @retval      CRCTST_E_NOT_OK At least one error detected
 */
CrcTst_ResultType CrcTst_GetBgndResult(void);
/**
 * @brief        main function of CrcTst module to process the foreground test.
 * @param[in]   void
 * @return      bool
 * @retval      true function is executed successfully
 * @retval      false parameter or state is not valid
 */
bool CrcTst_MainFunction(void);
/**
 * @brief       main function of CrcTst module to process the frontground test.
 * @param[in]   void
 * @return      bool always return true
 * @retval      true function is executed successfully
 */
bool CrcTst_FgndMain(void);
/**
 * @brief       main function of CrcTst module to process injection fault.
 * @param[in]   void
 * @return      bool
 * @retval      true function is executed successfully
 * @retval      false parameter or state is not valid
 */
bool CrcTst_InjectionMain(void);

#ifdef __cplusplus
}
#endif

#endif /* CRCTST_H */

/** @} */