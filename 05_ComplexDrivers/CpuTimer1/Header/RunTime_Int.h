/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Run Time Measurement

File Name   : RunTime_Int.h

Description : This is the Run Time internal header.

Version     : 1.0

Date        : 23 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef RUNTIME_INT_H_
#define RUNTIME_INT_H_

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "RunTime_Ext.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------- Internal Interface Functions Declaration --------------------------------------------------------*/
/* Initializes CPU Timer1 */
void CpuTimer1_init(void);

/* Configures CPU Timer1 in free-running mode */
void initCpuTimer1FreeRun(void);

/* Converts elapsed CPU timer ticks into milliseconds */
void ticks_to_ms(void);
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif /* RUNTIME_INT_H_ */