/*
 * Copyright (c) 2010-2016, Freescale Semiconductor, Inc.
 * Copyright (c) 2016-2020, 2026 NXP
 * All rights reserved.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */
#include "common.h"
#include "arm_cm0.h"
#include "types.h"
/******************************************************************************
 * data type definitions                                                      *
 ******************************************************************************/
SVC_CALLBACK pCallbackSVC;

/******************************************************************************
 * public function definitions                                                *
 ******************************************************************************/
void SVC_InstallCallback (uint8 ip, SVC_CALLBACK pCallback)
{
  if (pCallback) { pCallbackSVC = pCallback; FAULT_SetIsr(INT_SVCall,ip); }
}

/******************************************************************************
 * interrupt function definitions - please refer to svcall_isr.s module       *
 ******************************************************************************/
/******************************************************************************
 * End of module                                                              *
 ******************************************************************************/