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
#include "SchM_Ext.h"

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


void main(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : main

Description     : Entry point of the application that initializes all required system and peripheral modules.
                  After initialization, it starts the scheduler to manage and execute application tasks.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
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

    /* Enable Global Interrupt (INTM) and realtime interrupt (DBGM) */
    EINT;
    ERTM;

    /*Calling the scheduler tasks*/
    SchM_Start();

    
}

