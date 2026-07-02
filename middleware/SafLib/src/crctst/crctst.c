/**
*   @file    crctst.c
*   @version
*   @brief   AUTOSAR CrcTstTst module interface
*   @details API implementation for CRCTST driver
*/
/*==================================================================================================
==================================================================================================*/
#ifdef __cplusplus
extern "C"
{
#endif

/**
 * @page misra_violations MISRA-C:2012 violations list
 * PRQA S 2986 Rule 2.2:  The operation here is redundant as the result's value is always that of the left-hand operand.
 * PRQA S 3417 Rule-12.3: The comma operator has been used outside a 'for' statement.
 * PRQA S 1840 Rule-10.4: The %1s operand is constant, 'essentially signed' (%2s) and non-negative
 *                        but will be implicitly converted to an unsigned type (%3s) in this arithmetic operation.
 * PRQA S 0313          : Casting to different function pointer type.
 */
/*==================================================================================================
*                                        INCLUDE FILES
==================================================================================================*/
#include "crctst_config.h"
#include "device_registers.h"
#include "devassert.h"
/*==================================================================================================
*                                       LOCAL MACROS
==================================================================================================*/
/* CRC_CTRL Register */
#define CRCTST_CTRL_INV_OUT_MASK                              (0x40U)
#define CRCTST_CTRL_INV_OUT_SHIFT                             (6U)
#define CRCTST_CTRL_INV_OUT(x)                                (((uint32_t)(((uint32_t)(x)) << CRCTST_CTRL_INV_OUT_SHIFT)) & CRCTST_CTRL_INV_OUT_MASK)
#define CRCTST_CTRL_SWAP_OUT_MASK                             (0x20U)
#define CRCTST_CTRL_SWAP_OUT_SHIFT                            (5U)
#define CRCTST_CTRL_SWAP_OUT(x)                               (((uint32_t)(((uint32_t)(x)) << CRCTST_CTRL_SWAP_OUT_SHIFT)) & CRCTST_CTRL_SWAP_OUT_MASK)
#define CRCTST_CTRL_SWAP_IN_MASK                              (0x10U)
#define CRCTST_CTRL_SWAP_IN_SHIFT                             (4U)
#define CRCTST_CTRL_SWAP_IN(x)                                (((uint32_t)(((uint32_t)(x)) << CRCTST_CTRL_SWAP_IN_SHIFT)) & CRCTST_CTRL_SWAP_IN_MASK)
#define CRCTST_CTRL_MODE_MASK                                 (0x3U)
#define CRCTST_CTRL_MODE_SHIFT                                (0U)
#define CRCTST_CTRL_MODE(x)                                   (((uint32_t)(((uint32_t)(x)) << CRCTST_CTRL_MODE_SHIFT)) & CRCTST_CTRL_MODE_MASK)

#define CRC_REG_ADDR32_READ(address)                          (*(volatile uint32_t *)(address))
#define CRC_REG_ADDR32_WRITE(address, value)                  ((*(volatile uint32_t *)(address)) = (value))
#define CRC_REG_ADDR8_WRITE(address, value)                   ((*(volatile uint8_t *)(address)) = (value))

#define CRC0_BASE_ADDR32                                      ((uint32_t)CRC0_BASE)
#define CRC_CTRL_OFFSET32                                     ((uint32_t)0x0000U)                    /**< Offset for Control Register */
#define CRC_INIT_OFFSET32                                     ((uint32_t)0x0004U)                    /**< Offset for Initial Seed Register */
#define CRC_DATA_OFFSET32                                     ((uint32_t)0x0008U)                    /**< Offset for DATA Register */
#define CRC_DATA_IN32_OFFSET32                                ((uint32_t)0x0008U)                    /**< Offset for Data in 32 bits */
#define CRC_DATA_IN16_OFFSET16                                ((uint32_t)0x0008U)                    /**< Offset for Data in 16 bits */
#define CRC_DATA_IN8_OFFSET8                                  ((uint32_t)0x0008U)                    /**< Offset for Data in 8 Bits */
#define CRC_RESULT_OFFSET32                                   ((uint32_t)0x000CU)                    /**< Offset for Result Register */
/*Const*/
#define CRCTST_POLYNOMIAL_16                                  (0x1021U)
#define CRCTST_POLYNOMIAL_32                                  (0x04C11DB7U)
/*==================================================================================================
*                          LOCAL TYPEDEFS (STRUCTURES, UNIONS, ENUMS)
==================================================================================================*/
#define CRCTST_BYTESOFU32          (0x04U)

#define CRCTST_INDEX_FIRST       (0x01U)
#define CRCTST_INDEX_SENCOND     (0x02U)
#define CRCTST_INDEX_THIRD       (0x03U)

#define CRCTST_HARDMODE_16BITS   (0x01U)
#define CRCTST_HARDMODE_32BITS   (0x02U)
/*==================================================================================================
*                                      GLOBAL CONSTANTS
==================================================================================================*/
static CrcTst_DriverStateType CrcTst_DriverState =
{
    NULL, CRCTST_UNINIT, 0U, CRCTST_E_NOT_TESTED, 0U,
    CRCTST_E_NOT_TESTED, 0U, CRCTST_E_NOT_TESTED
};
/*==================================================================================================
*                                      GLOBAL VARIABLES
==================================================================================================*/

/*==================================================================================================
*                                       LOCAL VARIABLES
==================================================================================================*/
volatile static bool CrcTst_FaultInjectEn = false;
volatile static bool CrcTst_CrcHardIsBusy = false;
/*==================================================================================================
*                                      LOCAL CONSTANTS
==================================================================================================*/

/*==================================================================================================
*                                   LOCAL FUNCTION PROTOTYPES
==================================================================================================*/
uint64_t CrcTst_Reflect_Whole(uint64_t CrcTstData, uint8_t Width);
uint64_t CrcTst_XOR_Whole(uint64_t CrcTstData, uint64_t XORValue);
uint32_t CrcTst_Hardware(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength, const CrcTst_POLConfigType *TempCrcTstConfig);
uint32_t CrcTst_CalculateCRC16(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength);
uint32_t CrcTst_CalculateCRC32(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength);
void Crc_Lld_WriteCtlCmd(uint32_t CtrlCmd);
void Crc_Lld_WriteInitalValue(uint32_t CrcInitialValue);
void Crc_Lld_WriteDataU32(uint32_t CrcData);
uint32_t Crc_Lld_ReadCrcResult(void);
void Crc_Lld_WriteDataU8(uint8_t CrcData);

#if (CRCTST_SAFMGR_SUPPORTED == true)
static bool CrcTst_SafMgrInit(void);
static bool CrcTst_SafMgrDeInit(void);
static SafMgr_ResultType CrcTst_SafMgrGetFgndRes(void);
static SafMgr_ResultType CrcTst_SafMgrGetBgndRes(void);
/** @brief   CrcTst driver fault injection test object structure */
const SafMgr_TestObjectType CrcTst_InjectTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)CrcTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = (SafMgr_MainFunctionType)CrcTst_InjectionMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)CrcTst_SafMgrGetFgndRes,
    .GetErrFunc = NULL
};

/** @brief   CrcTst driver startup test object structure */
const SafMgr_TestObjectType CrcTst_StartupTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)CrcTst_SafMgrInit,
    .DeInitFunc = NULL,
    .MainFunc   = (SafMgr_MainFunctionType)CrcTst_FgndMain,
    .GetResFunc = (SafMgr_GetResultFunctionType)CrcTst_SafMgrGetFgndRes,
    .GetErrFunc = NULL
};

/** @brief   CrcTst driver runtime test object structure */
const SafMgr_TestObjectType CrcTst_RuntimeTestObject =
{
    .InitFunc   = (SafMgr_InitFunctionType)CrcTst_SafMgrInit,
    .DeInitFunc = (SafMgr_DeInitFunctionType)CrcTst_SafMgrDeInit,
    .MainFunc   = (SafMgr_MainFunctionType)CrcTst_MainFunction,
    .GetResFunc = (SafMgr_GetResultFunctionType)CrcTst_SafMgrGetBgndRes,
    .GetErrFunc = NULL
};
#endif
/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/

/**
* @brief        Reflect CRCTST data.
* @details
* @param[in]        CrcTstData Original data to calculate CRCTST.
* @param[in]        Width    CRCTST width.
* @return           uint64_t
*/
uint64_t CrcTst_Reflect_Whole(uint64_t CrcTstData, uint8_t Width)
{
    uint64_t Ret = 0;
    uint8_t Tempi = 0;
    for (; Tempi < Width; ++Tempi)
    {
        Ret |= (((CrcTstData >> Tempi) & 1U) << (Width - 1U - Tempi));
    }
    return Ret;
}
/*
    * @brief   This function is used to get the CRC control command.
    * @details This function is used to get the CRC control command.
    *
    * @param[in]   CrcConfig - Pointer to the CRC configuration structure.
    *
    * @return      CtrlCmd - The CRC control command.
*/
static uint32_t CrcTst_Lld_GetCtlCmd(const CrcTst_POLConfigType *CrcConfig, uint8_t PolyModSet)
{
    uint32_t CtrlCmd = 0;
    /* MR12 RULE 2.2 VIOLATION: The operation here is redundant as the result's value is always that of the left-hand operand.
     * This line of code has been maintained for the sake of code clarity and readability.
     */
    CtrlCmd = CRCTST_CTRL_INV_OUT(0) |
              CRCTST_CTRL_SWAP_OUT(0) | /*PRQA S 2986*/
              CRCTST_CTRL_SWAP_IN(CrcConfig->InputReflect) |
              CRCTST_CTRL_MODE(PolyModSet); /*PRQA S 2986, 2985*/
    return CtrlCmd;
}
/*
    * @brief   This function is used to write the CRC control command.
    * @details This function is used to write the CRC control command.
    *
    * @param[in]   CtrlCmd - The CRC control command.
    *
    * @return      void
*/
 void Crc_Lld_WriteCtlCmd(uint32_t CtrlCmd)
{
    CRC_REG_ADDR32_WRITE(CRC0_BASE_ADDR32 + CRC_CTRL_OFFSET32, CtrlCmd);
}
/*
    * @brief   This function is used to write the CRC Initial value.
    * @details This function is used to write the CRC Initial value.
    *
    * @param[in]   CrcInitialValue - The CRC Initial value.
    *
    * @return      void
*/
void Crc_Lld_WriteInitalValue(uint32_t CrcInitialValue)
{
    CRC_REG_ADDR32_WRITE(CRC0_BASE_ADDR32 + CRC_INIT_OFFSET32, CrcInitialValue);
}
/*
    * @brief   This function is used to write the CRC Inputdata in 4 bytes.
    * @details This function is used to write the CRC Inputdata in 4 bytes.
    *
    * @param[in]    CrcData - The CRC Inputdata in 4 bytes.
    *
    * @return      void
*/
void Crc_Lld_WriteDataU32(uint32_t CrcData)
{
    CRC_REG_ADDR32_WRITE(CRC0_BASE_ADDR32 + CRC_DATA_OFFSET32, CrcData);
}
/*
    * @brief   This function is used to read the CRC result.
    * @details This function is used to read the CRC result.
    *
    * @param[in]    void
    *
    * @return      TempResult - The CRC result.
*/
uint32_t Crc_Lld_ReadCrcResult(void)
{
    uint32_t  TempResult;
    TempResult = CRC_REG_ADDR32_READ(CRC0_BASE_ADDR32 + CRC_RESULT_OFFSET32);
    return TempResult;
}
/*
    * @brief   This function is used to write the CRC Inputdata in  byte.
    * @details This function is used to write the CRC Inputdata in  byte.
    *
    * @param[in]    CrcData - The CRC Inputdata in  byte.
    *
    * @return      void
*/
void Crc_Lld_WriteDataU8(uint8_t CrcData)
{
    CRC_REG_ADDR8_WRITE(CRC0_BASE_ADDR32 + CRC_DATA_IN8_OFFSET8, CrcData);
}
/**
* @brief            CrcTst_XOR_Whole.
* @details
* @param[in]        CrcTstData  CRCTST Result;
* @param[in]        XORValue  XOR Value;
* @return           uint64_t
*/
uint64_t CrcTst_XOR_Whole(uint64_t CrcTstData, uint64_t XORValue)
{
    uint64_t Ret = 0;
    Ret = (CrcTstData^ XORValue);
    return Ret;
}

/**
* @brief            Calculate CRC by Hardware.
* @details
* @param[in]        CrcTstDataPtr Pointer to start address of data block to be calculated.
* @param[in]        CrcTstLength Length of data block to be calculated in bytes.
* @param[in]        TempCrcTstConfig Pointer which include CRCTST Standard Parameters.
* @return           uint32_t
*/
/*
 * PRQA S 3417 Rule-12.3 :The use of this comma operator is safe.
 * PRQA S 1840 Rule-10.4: he calculation result of this formula((Tempj*4) + Tempi) is safe.
*/
uint32_t CrcTst_Hardware(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength, const CrcTst_POLConfigType *TempCrcTstConfig)
{
    uint32_t Ctrl;
    uint32_t Result;
    uint32_t Tempi = 0;
    uint32_t Tempj = 0;
    uint32_t Tempk = 0;
    uint32_t Temp = 0;
    uint32_t Temp1 = 0;
    uint8_t PolyModSet = 0;
    CrcTst_CrcHardIsBusy = true;
    if (CRCTST_POLYNOMIAL_16 == TempCrcTstConfig->Polynomial)
    {
        PolyModSet = CRCTST_HARDMODE_16BITS;
    }
    else if (CRCTST_POLYNOMIAL_32 == TempCrcTstConfig->Polynomial)
    {
        PolyModSet = CRCTST_HARDMODE_32BITS;
    }
    else
    {
        /*nothing*/
    }
    /* autosar spec can't decide xor and outReflect. */
    Ctrl =  CrcTst_Lld_GetCtlCmd(TempCrcTstConfig, PolyModSet);
    /* Initial CRCTST module with Ctrl. */
    Crc_Lld_WriteCtlCmd(Ctrl);
    /* Load CRCTST initialValue. */
    Crc_Lld_WriteInitalValue((uint32_t)(TempCrcTstConfig->InitialValue));
    /* Load CRCTST data. First write as uint32_t. */
    Tempj = CrcTstLength / CRCTST_BYTESOFU32;
    Tempk = CrcTstLength % CRCTST_BYTESOFU32;
    for (; Tempi < Tempj; ++Tempi)
    {
        Temp1 = CrcTstDataPtr[Tempi * CRCTST_BYTESOFU32];
        Temp = Temp1 << 24U;
        Temp1 = CrcTstDataPtr[(Tempi * CRCTST_BYTESOFU32) + CRCTST_INDEX_FIRST];
        Temp |= Temp1 << 16U;
        Temp1 = CrcTstDataPtr[(Tempi * CRCTST_BYTESOFU32) + CRCTST_INDEX_SENCOND];
        Temp |= Temp1 << 8U;
        Temp |= (CrcTstDataPtr[(Tempi * CRCTST_BYTESOFU32) + CRCTST_INDEX_THIRD]);
        Crc_Lld_WriteDataU32(Temp);
    }
    /* Load CRCTST data. Second write as a byte. */
    Tempi = 0;
    for (; Tempi < Tempk; ++Tempi)
    {
        Crc_Lld_WriteDataU8(CrcTstDataPtr[(Tempj * CRCTST_BYTESOFU32) + Tempi]);
    }
    /* Read out CRCTST value. */
    Result = Crc_Lld_ReadCrcResult();
    if ((true == TempCrcTstConfig->OutputReflect) && (CRCTST_HARDMODE_32BITS == PolyModSet))
    {
        /*32-bits*/
        Result = (uint32_t)CrcTst_Reflect_Whole(Result, 32);
    }
    else
    {
        /*nothing*/
    }
    Result = (uint32_t)CrcTst_XOR_Whole(Result, TempCrcTstConfig->XorValue);
    CrcTst_CrcHardIsBusy = false;
    return Result;
}
/**
* @brief            Implenment CRC16 polynomials.
* @details
* @param[in]        CrcTst_DataPtr Pointer to start address of data block to be calculated.
* @param[in]        CrcTst_Length Length of data block to be calculated in bytes.
* @return           uint32_t
*/
uint32_t CrcTst_CalculateCRC16(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength)
{
    uint16_t Result = 0xFFFFU;
    CrcTst_POLConfigType CrcTst_UserConfig;
    CrcTst_UserConfig.CrcWidth      = 0x10U;
    CrcTst_UserConfig.Polynomial    = 0x1021U;
    CrcTst_UserConfig.InitialValue  = 0xFFFFU;
    CrcTst_UserConfig.InputReflect  = false;
    CrcTst_UserConfig.OutputReflect = false;
    CrcTst_UserConfig.XorValue      = 0x0000U;
    /* default use hardware */
    if (false == CrcTst_CrcHardIsBusy)
    {
        Result = (uint16_t)CrcTst_Hardware(CrcTstDataPtr, CrcTstLength, &CrcTst_UserConfig);
    }
    return Result;
}
/**
* @brief            Implenment CRC32 polynomials.
* @details
* @param[in]        CrcTst_DataPtr Pointer to start address of data block to be calculated.
* @param[in]        CrcTst_Length Length of data block to be calculated in bytes.
* @return           uint32_t
*/
uint32_t CrcTst_CalculateCRC32(const uint8_t *CrcTstDataPtr, uint32_t CrcTstLength)
{
    uint32_t Result = 0xFFFFFFFFU;
    CrcTst_POLConfigType CrcTst_UserConfig;
    CrcTst_UserConfig.CrcWidth      = 0x20U;
    CrcTst_UserConfig.Polynomial    = 0x04C11DB7U;
    CrcTst_UserConfig.InitialValue  = 0xFFFFFFFFU;
    CrcTst_UserConfig.InputReflect  = true;
    CrcTst_UserConfig.OutputReflect = true;
    CrcTst_UserConfig.XorValue      = 0xFFFFFFFFU;
    /* default use hardware */
    if (false == CrcTst_CrcHardIsBusy)
    {
        Result = CrcTst_Hardware(CrcTstDataPtr, CrcTstLength, &CrcTst_UserConfig);
    }
    return Result;
}
/*==================================================================================================
                                       GLOBAL FUNCTIONS
==================================================================================================*/
/*Service for initialization and change of state of the Crc Test*/
void CrcTst_Init(const CrcTst_ConfigType *ConfigPtr)
{
    switch (CrcTst_DriverState.State)
    {
        case CRCTST_ABORT:
        case CRCTST_INIT:
        case CRCTST_RUNNING_BGND:
            DEV_ASSERT(false);
            break;
        case CRCTST_UNINIT:
#if defined(TESSY)
            CrcTst_DriverState.CrcTstConfig = ConfigPtr;
#else
            CrcTst_DriverState.CrcTstConfig = &CrcTst_Config;
            (void)ConfigPtr;
#endif
            DEV_ASSERT(CrcTst_DriverState.CrcTstConfig != NULL);
            CrcTst_DriverState.TestId = 0U;
            if (NULL != CrcTst_DriverState.CrcTstConfig->BgndConfig)
            {
                for (uint32_t AtomicTestId = 0; AtomicTestId < CrcTst_DriverState.CrcTstConfig->BgndConfigNum; AtomicTestId++)
                {
                    CrcTst_DriverState.CrcTstConfig->BgndResults[AtomicTestId] = CRCTST_E_NOT_TESTED;
                }

            }
            if (NULL != CrcTst_DriverState.CrcTstConfig->FgndConfig)
            {
                for (uint32_t AtomicTestId = 0; AtomicTestId < CrcTst_DriverState.CrcTstConfig->FgndConfigNum; AtomicTestId++)
                {
                    CrcTst_DriverState.CrcTstConfig->FgndResults[AtomicTestId] = CRCTST_E_NOT_TESTED;
                }
            }
            CrcTst_DriverState.FgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.FgndSignErrCnt = 0U;
            CrcTst_DriverState.BgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.BgndSignErrCnt = 0U;
            CrcTst_DriverState.LastFgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.State = CRCTST_INIT;
            break;
        default:
            CrcTst_DriverState.State = CRCTST_UNINIT;
            break;
    }
}

/*Service to change from CRCTST_ABORT or CRCTST_INIT to CRCTST_UNINIT state*/
void CrcTst_DeInit(void)
{
    switch (CrcTst_DriverState.State)
    {
        case CRCTST_RUNNING_BGND:
            DEV_ASSERT(false);
            break;
        case CRCTST_ABORT:
        case CRCTST_INIT:
            CrcTst_DriverState.TestId = 0U;
            if (NULL != CrcTst_DriverState.CrcTstConfig->BgndConfig)
            {
                for (uint32_t AtomicTestId = 0; AtomicTestId < CrcTst_DriverState.CrcTstConfig->BgndConfigNum; AtomicTestId++)
                {
                    CrcTst_DriverState.CrcTstConfig->BgndResults[AtomicTestId] = CRCTST_E_NOT_TESTED;
                }

            }
            if (NULL != CrcTst_DriverState.CrcTstConfig->FgndConfig)
            {
                for (uint32_t AtomicTestId = 0; AtomicTestId < CrcTst_DriverState.CrcTstConfig->FgndConfigNum; AtomicTestId++)
                {
                    CrcTst_DriverState.CrcTstConfig->FgndResults[AtomicTestId] = CRCTST_E_NOT_TESTED;
                }
            }
            CrcTst_DriverState.FgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.FgndSignErrCnt = 0U;
            CrcTst_DriverState.BgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.BgndSignErrCnt = 0U;
            CrcTst_DriverState.LastFgndResult = CRCTST_E_NOT_TESTED;
            CrcTst_DriverState.State = CRCTST_UNINIT;
            CrcTst_DriverState.CrcTstConfig = NULL;
            break;
        case CRCTST_UNINIT:
            DEV_ASSERT(false);
            break;
        default:
            CrcTst_DriverState.State = CRCTST_UNINIT;
            break;
    }
}

/*Service to change from CRCTST_Runing_BGND or CRCTST_INIT to CRCTST_Abort state*/
void CrcTst_Abort(void)
{
    switch (CrcTst_DriverState.State)
    {
        case CRCTST_RUNNING_BGND:
            CrcTst_DriverState.State = CRCTST_ABORT;
            break;
        case CRCTST_INIT:
            CrcTst_DriverState.State = CRCTST_ABORT;
            break;
        case CRCTST_UNINIT:
            DEV_ASSERT(false);
            break;
        case CRCTST_ABORT:
            break;
        default:
            CrcTst_DriverState.State = CRCTST_UNINIT;
            break;
    }
}

/*Service to get the register signature*/
CrcTst_ResultType CrcTst_GetRegisterSigture(void)
{
    CrcTst_ResultType ReturnStatus = CRCTST_E_NOT_OK;
#if (CRCTST_SIGINFLASH_SUPPORT == false)
    uint32_t AtomicTestId = 0U, RegisterSignatureIndex = 0U;
    uint32_t AtomicTestSignature = 0U;
    uint32_t AtomicDataLength = 0U;
    const uint8_t *AtomicDataPtr = NULL;
    CrcTst_CaculFuncType AtomicCaculFunc = NULL;
#endif
    DEV_ASSERT(NULL != CrcTst_DriverState.CrcTstConfig);
    DEV_ASSERT(CrcTst_DriverState.State != CRCTST_UNINIT);
    /*Only when the signature is stored in RAM can it be calculated*/
#if (CRCTST_SIGINFLASH_SUPPORT == false)
    /*Calculate registe CRC in front ground cofigure*/
    if (NULL != CrcTst_DriverState.CrcTstConfig->FgndConfig)
    {
        RegisterSignatureIndex = 0U;
        for (AtomicTestId = 0U; AtomicTestId < CrcTst_DriverState.CrcTstConfig->FgndConfigNum; AtomicTestId++)
        {
            if (9U != CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrsTstSignatureDataLen)
            {
                /*Check if register integrity check*/
                AtomicCaculFunc = *(CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrcTstCaculFunction);
                AtomicDataLength = CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrsTstSignatureDataLen;
                AtomicDataPtr = CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrcTstSignaturData;
                /*Calculate CRC*/
                AtomicTestSignature = AtomicCaculFunc(AtomicDataPtr, AtomicDataLength);
                /*store the signature*/
                CrcTst_DriverState.CrcTstConfig->FgndRegisterSignatureCaculate[RegisterSignatureIndex] = AtomicTestSignature;
                RegisterSignatureIndex++;
            }
        }
    }
    /*Calculate registe CRC in back ground cofigure*/
    if (NULL != CrcTst_DriverState.CrcTstConfig->BgndConfig)
    {
        RegisterSignatureIndex = 0U;
        for (AtomicTestId = 0U; AtomicTestId < CrcTst_DriverState.CrcTstConfig->BgndConfigNum; AtomicTestId++)
        {
            if (9U != CrcTst_DriverState.CrcTstConfig->BgndConfig[AtomicTestId].CrsTstSignatureDataLen)
            {
                /*Check if register integrity check*/
                AtomicCaculFunc = *(CrcTst_DriverState.CrcTstConfig->BgndConfig[AtomicTestId].CrcTstCaculFunction);
                AtomicDataLength = CrcTst_DriverState.CrcTstConfig->BgndConfig[AtomicTestId].CrsTstSignatureDataLen;
                AtomicDataPtr = CrcTst_DriverState.CrcTstConfig->BgndConfig[AtomicTestId].CrcTstSignaturData;
                /*Calculate CRC*/
                AtomicTestSignature = AtomicCaculFunc(AtomicDataPtr, AtomicDataLength);
                /*store the signature*/
                CrcTst_DriverState.CrcTstConfig->BgndRegisterSignatureCaculate[RegisterSignatureIndex] = AtomicTestSignature;
                RegisterSignatureIndex++;
            }
        }
    }
#endif
    ReturnStatus = CRCTST_E_OKAY;
    return ReturnStatus;
}

/*Service to get the module CrcTst state*/
CrcTst_StateType CrcTst_GetState(void)
{
    return CrcTst_DriverState.State;
}

/*Service to get the last result of the foreground test*/
CrcTst_ResultType CrcTst_GetFgndResult(void)
{
    CrcTst_ResultType RetResult = CRCTST_E_NOT_TESTED;
    DEV_ASSERT(CRCTST_UNINIT != CrcTst_DriverState.State);
    RetResult = CrcTst_DriverState.FgndResult;
    return RetResult;
}

/*Service to get the current result of the background test*/
 CrcTst_ResultType CrcTst_GetBgndResult(void)
{
    CrcTst_ResultType RetResult = CRCTST_E_NOT_TESTED;
    DEV_ASSERT(CRCTST_UNINIT != CrcTst_DriverState.State);
    RetResult = CrcTst_DriverState.LastFgndResult;
    return RetResult;
}
/**
 * @brief       Service to inject fault into the specific atomic test.
 * @param[in]   void
 * @return      void
 */
static void CrcTst_InjectFault(void)
{
    CrcTst_FaultInjectEn = true;
}
/**
 * @brief       Cyclically called by scheduler to perform processing of atomic testcase in background mode.
 * @param[in]   void
 * @return      void
 */
static CrcTst_ResultType CrcTst_BgndMain(void)
{
    CrcTst_ResultType ReturnStatus = CRCTST_E_NOT_OK;
    uint32_t AtomicTestSignature = 0U;
    uint32_t  AtomicSignature = 0U, AtomicDataLength = 0U;
    const uint8_t *AtomicDataPtr = NULL;
    CrcTst_CaculFuncType AtomicCaculFunc = NULL;
    switch (CrcTst_DriverState.State)
    {
        case CRCTST_RUNNING_BGND:
            if ((NULL != CrcTst_DriverState.CrcTstConfig)
                    && (NULL != CrcTst_DriverState.CrcTstConfig->BgndConfig))
            {
                /* Execute an atomic test here, test all selected Crc hardware entities. */
                AtomicCaculFunc = *(CrcTst_DriverState.CrcTstConfig->BgndConfig[CrcTst_DriverState.TestId].CrcTstCaculFunction);
                AtomicDataLength = CrcTst_DriverState.CrcTstConfig->BgndConfig[CrcTst_DriverState.TestId].CrsTstSignatureDataLen;
                AtomicDataPtr = CrcTst_DriverState.CrcTstConfig->BgndConfig[CrcTst_DriverState.TestId].CrcTstSignaturData;
                AtomicSignature = *(CrcTst_DriverState.CrcTstConfig->BgndConfig[CrcTst_DriverState.TestId].CrcTstSignatureValue);
                AtomicTestSignature = AtomicCaculFunc(AtomicDataPtr, AtomicDataLength);
                /* After the atomic test. */
                /* Calculate the background accumulated signature. */
                if (AtomicSignature != AtomicTestSignature)
                {
                    /* Store atomic test results */
                    CrcTst_DriverState.CrcTstConfig->BgndResults[CrcTst_DriverState.TestId] = CRCTST_E_NOT_OK;
                    CrcTst_DriverState.BgndSignErrCnt++;
                }
                else
                {
                    /* Store atomic test results */
                    CrcTst_DriverState.CrcTstConfig->BgndResults[CrcTst_DriverState.TestId] = CRCTST_E_OKAY;
                }
                /* Start a new atomic test.  */
                CrcTst_DriverState.TestId++;
                /* Completed all the tests of the current background configuration. */
                if (CrcTst_DriverState.TestId >= CrcTst_DriverState.CrcTstConfig->BgndConfigNum)
                {
                    CrcTst_DriverState.TestId = 0U;
                    /* Completed all the tests of all the background configurations. */
                    if (0U == CrcTst_DriverState.BgndSignErrCnt)
                    {
                        CrcTst_DriverState.BgndResult = CRCTST_E_OKAY;
                        CrcTst_DriverState.LastFgndResult = CRCTST_E_OKAY;
                    }
                    else
                    {
                        CrcTst_DriverState.BgndResult = CRCTST_E_NOT_OK;
                        CrcTst_DriverState.LastFgndResult = CRCTST_E_NOT_OK;
                    }
                    if (NULL != CrcTst_DriverState.CrcTstConfig->CrcTstCompletCallBack)
                    {
                        (*(CrcTst_DriverState.CrcTstConfig->CrcTstCompletCallBack))();
                    }
                    CrcTst_DriverState.State = CRCTST_INIT;
                }
            }
            ReturnStatus = CRCTST_E_OKAY;
            break;
        case CRCTST_INIT:
            CrcTst_DriverState.TestId = 0U;
            if ((NULL != CrcTst_DriverState.CrcTstConfig)
                    && (NULL != CrcTst_DriverState.CrcTstConfig->BgndConfig))
            {
                for (uint32_t TestId = 0; TestId < CrcTst_DriverState.CrcTstConfig->BgndConfigNum; TestId++)
                {
                    CrcTst_DriverState.CrcTstConfig->BgndResults[TestId] = CRCTST_E_NOT_TESTED;
                }
                CrcTst_DriverState.BgndResult = CRCTST_E_NOT_TESTED;
                CrcTst_DriverState.BgndSignErrCnt = 0U;
                CrcTst_DriverState.State = CRCTST_RUNNING_BGND;
            }
            ReturnStatus = CRCTST_E_OKAY;
            break;
        case CRCTST_UNINIT:
            DEV_ASSERT(false);
            ReturnStatus = CRCTST_E_OKAY;
            break;
        case CRCTST_ABORT:
            break;
        default:
            CrcTst_DriverState.State = CrcTst_DriverState.State;
            break;
    }
    return ReturnStatus;
}
/*main function of CrcTst module to process the foreground test.*/
bool CrcTst_MainFunction(void)
{
    bool ReturnStatus = false;
    ReturnStatus = CrcTst_BgndMain();
    return ReturnStatus;
}

/* main function of CrcTst module to process the frontground test*/
bool CrcTst_FgndMain(void)
{
    bool ReturnStatus = false;
    uint32_t AtomicTestId = 0;
    uint32_t AtomicTestSignature = 0U, AtomicSignature = 0U;
    uint32_t AtomicDataLength = 0U;
    const uint8_t *AtomicDataPtr = NULL;
    CrcTst_CaculFuncType AtomicCaculFunc = NULL;
    if (CRCTST_RUNNING_BGND == CrcTst_DriverState.State)
    {
        ReturnStatus = true;
    }
    else if ((NULL == CrcTst_DriverState.CrcTstConfig)
             || (NULL == CrcTst_DriverState.CrcTstConfig->FgndConfig))
    {
       DEV_ASSERT(false);
    }
    else if (CRCTST_UNINIT == CrcTst_DriverState.State)
    {
       DEV_ASSERT(false);
    }
    else
    {
        CrcTst_DriverState.FgndResult = CRCTST_E_NOT_TESTED;
        CrcTst_DriverState.FgndSignErrCnt = 0U;
        for (AtomicTestId = 0U; AtomicTestId < CrcTst_DriverState.CrcTstConfig->FgndConfigNum; AtomicTestId++)
        {
            /* Execute an atomic test here, test all selected Crc hardware entities. */
            AtomicCaculFunc = *(CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrcTstCaculFunction);
            AtomicDataLength = CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrsTstSignatureDataLen;
            AtomicDataPtr = CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrcTstSignaturData;
            AtomicSignature = *(CrcTst_DriverState.CrcTstConfig->FgndConfig[AtomicTestId].CrcTstSignatureValue);
            AtomicTestSignature = AtomicCaculFunc(AtomicDataPtr, AtomicDataLength);
            /*If injection default*/
            if (true == CrcTst_FaultInjectEn)
            {
                AtomicTestSignature = ~AtomicTestSignature;
            }
            /* Calculate the foreground accumulated signature. */
            if (AtomicSignature != AtomicTestSignature)
            {
                /* Store atomic test results */
                CrcTst_DriverState.CrcTstConfig->FgndResults[AtomicTestId] = CRCTST_E_NOT_OK;
                CrcTst_DriverState.FgndSignErrCnt++;
            }
            else
            {
                /* Store atomic test results */
                CrcTst_DriverState.CrcTstConfig->FgndResults[AtomicTestId] = CRCTST_E_OKAY;
            }
        }
        CrcTst_FaultInjectEn = false;
        /* Completed all the atomic test sequences. */
        if (0U == CrcTst_DriverState.FgndSignErrCnt)
        {
            CrcTst_DriverState.FgndResult = CRCTST_E_OKAY;
        }
        else
        {
            CrcTst_DriverState.FgndResult = CRCTST_E_NOT_OK;
        }
        ReturnStatus = true;
    }
    return ReturnStatus;

}
/*main function of CrcTst module to process injection fault*/
bool CrcTst_InjectionMain(void)
{
    CrcTst_InjectFault();
    (void)CrcTst_FgndMain();
    return true;
}

#if (CRCTST_SAFMGR_SUPPORTED == true)
/**
 * @brief       Service for initialization of the CrcTst driver for SafMgr.
 * @return      bool
 * @retval      true Initialized successfully
 * @retval      false Initialized failed
 */
static bool CrcTst_SafMgrInit(void)
{
    bool ReturnStatus = false;

    if (CrcTst_DriverState.State != CRCTST_INIT)
    {
        CrcTst_Init(NULL);
    }
    if (CRCTST_INIT == CrcTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for de-initialization of the CrcTst driver for SafMgr.
 * @return      bool
 * @retval      true De-initialized successfully
 * @retval      false De-initialized failed
 */
static bool CrcTst_SafMgrDeInit(void)
{
    bool ReturnStatus = false;

    CrcTst_Abort();
    CrcTst_DeInit();
    if (CRCTST_UNINIT == CrcTst_DriverState.State)
    {
        ReturnStatus = true;
    }

    return ReturnStatus;
}

/**
 * @brief       Service for getting startup test result of the CrcTst driver for SafMgr.
 * @param[out]  Result Pointer to the result
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType CrcTst_SafMgrGetFgndRes(void)
{
    SafMgr_ResultType ReturnResult = SAFMGR_RESULT_NOT_TESTED;

    if (CRCTST_E_NOT_TESTED == CrcTst_DriverState.FgndResult)
    {
        ReturnResult = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (CRCTST_E_OKAY == CrcTst_DriverState.FgndResult)
    {
        ReturnResult = SAFMGR_RESULT_OK;
    }
    else
    {
        ReturnResult = SAFMGR_RESULT_NOT_OK;
    }

    return ReturnResult;
}

/**
 * @brief       Service for getting runtime test result of the CrcTst driver for SafMgr.
 * @param[out]  Result Pointer to the result
 * @return      SafMgr_ResultType
 * @retval      SAFMGR_RESULT_OK Result is OK
 * @retval      SAFMGR_RESULT_NOT_OK Result is not OK
 * @retval      SAFMGR_RESULT_NOT_TESTED Result is not tested
 */
static SafMgr_ResultType CrcTst_SafMgrGetBgndRes(void)
{
    SafMgr_ResultType ReturnResult = SAFMGR_RESULT_NOT_TESTED;

    if (CRCTST_E_NOT_TESTED == CrcTst_DriverState.LastFgndResult)
    {
        ReturnResult = SAFMGR_RESULT_NOT_TESTED;
    }
    else if (CRCTST_E_OKAY == CrcTst_DriverState.LastFgndResult)
    {
        ReturnResult = SAFMGR_RESULT_OK;
    }
    else
    {
        ReturnResult = SAFMGR_RESULT_NOT_OK;
    }

    return ReturnResult;
}
#endif /* (CRCTST_SAFMGR_SUPPORTED == true) */

#ifdef __cplusplus
}
#endif
