/*
 * Copyright 2020-2024 Yuntu Microelectronics co.,ltd
 * All rights reserved.
 *
 * @file main.h
 * @brief Main application header - includes all module headers and extern declarations
 */

#ifndef MAIN_H
#define MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/*==================================================================================================
 *                                        INCLUDE FILES
==================================================================================================*/
#include "sdk_project_config.h"
#include "stktst_app.h"
#include "clktst_app.h"
#include "crctst_app.h"
#include "ecctst_app.h"
#include "flstst_app.h"
#include "ramtst_app.h"
#include "wdgtst_app.h"
#include "cortst_app.h"

/*==================================================================================================
 *                              GLOBAL VARIABLE DECLARATIONS
==================================================================================================*/
extern status_t status;
extern void ptmr0_interrupt_isr(void);
#ifdef __cplusplus
}
#endif

#endif /* MAIN_H */
