/*
 * Copyright 2020-2026 Yuntu Microelectronics Co., Ltd.
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 * 
 * @file m0_cst_config.h
 * @brief 
 * 
 */


#ifndef M0_CST_CONFIG_H
#define M0_CST_CONFIG_H

/**
 * @brief   Define whether SysTick timer is running or not, where:
 *          1U - SysTick timer is used by user application or operating system
 *          0U - SysTick timer is not running
 */
#define M0_CST_SYSTICK_IS_RUNNING   (0U)

/**
 * @brief   Switch to indicate that the SafMgr is supported.
 */
#define CORTST_SAFMGR_SUPPORTED     (0U)

/*****************************************************************************
* Do not modify definitions below !!!
*****************************************************************************/

#define M0_CST_TESTS_NUM    19U

/* Nested Vector Interrupt (NVIC) registers */
#define M0_ICTR_REG         0xE000E004

/* System Control Block (SCB) registers  */
#define M0_ICSR_REG         0xE000ED04
#define M0_VTOR_REG         0xE000ED08
#define M0_CCR_REG          0xE000ED14
#define M0_SHPR2_REG        0xE000ED1C
#define M0_SHPR3_REG        0xE000ED20
#define M0_SHCSR_REG        0xE000ED24
#define M0_NVIC_ISER_REG    0xE000E100
#define M0_NVIC_ICER_REG    0xE000E180

#define M0_CST_DISABLE_EXTERNAL_INTERRUPTS  1U

#endif /* M0_CST_CONFIG_H */
