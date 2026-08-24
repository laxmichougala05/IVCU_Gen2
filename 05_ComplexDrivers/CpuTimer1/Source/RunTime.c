/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Run Time Measurement

File Name   : RunTime.c

Description : This is the Run Time source file.

Version     : 1.0

Date        : 23 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "RunTime_Int.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/* Stores elapsed execution time in milliseconds */
float32_t ElapsedTimeMs_F32;

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/* Stores CPU timer count captured at the start of measurement */
static uint32_t StartTick_U32;

/* Stores current CPU timer count */
static uint32_t CurrentTick_U32;

/* Stores elapsed CPU timer ticks */
static uint32_t ElapsedTick_U32;

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void CaptureCurrentTick(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : CaptureCurrentTick

Description     : Captures the current CPU Timer1 count to mark the
                  starting point for execution time measurement.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Capture current timer count */
    StartTick_U32 = CPUTimer_getTimerCount(CPUTIMER1_BASE);
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void elapsedTicks(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : elapsedTicks

Description     : Calculates the elapsed CPU timer ticks since the
                  previously captured timer count and converts the
                  elapsed time into milliseconds.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Read current timer count */
    CurrentTick_U32 = CPUTimer_getTimerCount(CPUTIMER1_BASE);

    /* Handle timer wrap-around */
    if(CurrentTick_U32 <= StartTick_U32)
    {
        ElapsedTick_U32 = StartTick_U32 - CurrentTick_U32;
    }
    else
    {
        ElapsedTick_U32 = (0xFFFFFFFFU - StartTick_U32) + CurrentTick_U32 + 1U;
    }

    /* Convert elapsed ticks into milliseconds */
    ticks_to_ms();
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void ticks_to_ms(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : ticks_to_ms

Description     : Converts the elapsed CPU timer ticks into
                  milliseconds.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Convert CPU timer ticks to milliseconds (150 MHz CPU clock) */
    ElapsedTimeMs_F32 = (float32_t)ElapsedTick_U32 / 150000.0f;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void CpuTimer1_init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : CpuTimer1_init

Description     : Initializes CPU Timer1 in free-running mode and
                  starts the timer.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Configure CPU Timer1 */
    initCpuTimer1FreeRun();

    /* Start CPU Timer1 */
    CPUTimer_startTimer(CPUTIMER1_BASE);
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void initCpuTimer1FreeRun(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : initCpuTimer1FreeRun

Description     : Configures CPU Timer1 as a free-running timer with
                  maximum period and no clock prescaling.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Stop timer before configuration */
    CPUTimer_stopTimer(CPUTIMER1_BASE);

    /* Configure timer to use system clock */
    CPUTimer_setPreScaler(CPUTIMER1_BASE, 0);

    /* Set maximum timer period */
    CPUTimer_setPeriod(CPUTIMER1_BASE, 0xFFFFFFFF);

    /* Reload timer counter */
    CPUTimer_reloadTimerCounter(CPUTIMER1_BASE);

    /* Keep timer running during debugger halt */
    CPUTimer_setEmulationMode(CPUTIMER1_BASE,
                              CPUTIMER_EMULATIONMODE_RUNFREE);
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/