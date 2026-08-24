/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2025 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Main

File Name   : main.c

Description : This is the source file of the main.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000ware_libraries.h"
#include "OS_Ext.h"
#include "c2000_freertos.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------- Function Declarations --------------------------------------------------------------*/
void Cpu_Main_Task1ms(void *pvParameters);
void Cpu_Main_Task10ms(void *pvParameters);
void Cpu_Main_Task100us(void *pvParameters);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


void main(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : main

Description     : Entry point of the application that initializes all required system and peripheral modules.
                  After initialization, it creates application tasks and starts the FreeRTOS scheduler.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    BaseType_t Cpu_Main_Task1msCreateStatusDIN_s32;
    BaseType_t Cpu_Main_Task10msCreateStatusDIN_s32;
    BaseType_t Cpu_Main_Task100usCreateStatusDIN_s32;
    
    /* Initialize device clock and peripherals */
    Device_init();

    /* Initialize GPIO */
    Device_initGPIO();

    /*Initialize PIE and clear PIE registers. Disables CPU interrupts.*/
    Interrupt_initModule();

    
    /* Initialize the PIE vector table with pointers to the shell Interrupt Service Routines (ISR).*/
    Interrupt_initVectorTable();
  
    // Board_init();
    C2000Ware_libraries_init();
    
    /* Initialize FreeRTOS kernel and configured resources */
    // FreeRTOS_init();
    
    /* Create 100us periodic task with priority 10 */
    Cpu_Main_Task100usCreateStatusDIN_s32 = xTaskCreate(Cpu_Main_Task100us,
                                                    "Cpu_Main_Task100us",
                                                    512U,
                                                    NULL,
                                                    11U,
                                                    NULL);

    /* Stop execution if 1ms task creation fails */
    if(Cpu_Main_Task100usCreateStatusDIN_s32 != pdPASS)
    {
        while(1);
    } 

    /* Create 1ms periodic task with priority 10 */
    Cpu_Main_Task1msCreateStatusDIN_s32 = xTaskCreate(Cpu_Main_Task1ms,
                                                    "Cpu_Main_Task1ms",
                                                    512U,
                                                    NULL,
                                                    10U,
                                                    NULL);

    /* Stop execution if 1ms task creation fails */
    if(Cpu_Main_Task1msCreateStatusDIN_s32 != pdPASS)
    {
        while(1);
    } 

     /* Create 10ms periodic task with priority 9 */
    Cpu_Main_Task10msCreateStatusDIN_s32 = xTaskCreate(Cpu_Main_Task10ms,
                                                    "Cpu_Main_Task10ms",
                                                    512U,
                                                    NULL,
                                                    9U,
                                                    NULL);

     /* Stop execution if 10ms task creation fails */
    if(Cpu_Main_Task10msCreateStatusDIN_s32 != pdPASS)
    {
        while(1);
    }

    /* Enable Global Interrupt (INTM) and realtime interrupt (DBGM) */
    EINT;
    ERTM;
    
    /* Initialize OS modules and start FreeRTOS scheduler */
    OS_Start();

    /* Reached only if scheduler startup fails */
    while(1); 
    
}

