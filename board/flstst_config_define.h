/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file flstst_config_define.h
 * @brief 
 * 
 */

#ifndef FLSTST_CONFIG_DEFINE_H
#define FLSTST_CONFIG_DEFINE_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        MACROS
=================================================================================================*/
/** @brief the number of bgnd test blocks */
#define FLSTST_MAX_NUMBER_OF_BGND_BLOCKS    (1U)

/** @brief Configures the Number of cells to be tested in background mode during one scheduled task (FlsTst_MainFunction() call).*/
#define FLSTST_NUMBER_OF_TESTED_CELLS   (512U)

/** @brief Configures the Number of cells to be tested in background mode without checking user requests (Abort, Suspend).*/
#define FLSTST_NUMBER_OF_TESTED_CELLS_ATOMIC   (256U)

/** @brief        Defines the end value of the Test Interval Id.*/
#define FLSTST_TEST_INTERVAL_ID_END_VALUE             (10U)

/** @brief        Defines the bgnd test enable or not.*/
#define FLSTST_BGND_TEST_ENABLE             (true)

/** @brief        Defines the fgnd test enable or not.*/
#define FLSTST_FGND_TEST_ENABLE             (true)

/** @brief inject block enable*/
#define FLSTST_INJECT_TEST_API              (true)   

/** @brief Bgnd test interval complete notification supported*/
#define FLSTST_TEST_COMPLETED_NOTIFICATION_SUPPORTED   (false)

/** @brief flstst safmgr supported*/
#define FLSTST_SAFMGR_SUPPORTED   (false)  


#ifdef __cplusplus
}
#endif
#endif /* FLSTST_CONFIG_DEFINE_H */
/** @} */


