/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2025 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Scheduler Module (SchM)

File Name   : SchM.c

Description : This is the source file for the Scheduler Module.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "SchM_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/
uint32_t ms1=0;
uint32_t dutyCycle1=0;
uint32_t flagx=0;
uint16_t flag3,flag4;
 #define DEM_FLASH_ADDR 0xA0400U
 extern uint16_t flashBuffer[16];
 extern Dem_EventMemoryType Dem_EventMemory[DEM_MAX_EVENT_COUNT];
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Function Declarations -------------------------------------------------------------*/
static void SchM_Init(void);
static void SchM_Task100us(void);
static void SchM_Task1ms(void);
static void SchM_Task10ms(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

static void SchM_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : SchM_Init

Description     : Initializes all system modules used in the application.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Initialize Ecu Manager */
    EcuM_Init();
    /* Initialize CAN driver*/
   can_Init();
    /* Initialize SPI driver*/
    Spi_Config();
    /* Initialize EPWM driver */
    PWM_GlobalInit();
    /* Initialize IO Hardware Analog */
    IoHwAna_Init();
    /* Initialize UART driver */
    Uart_Init();
    /* Initialize DEM driver */
     Dem_Init();

     //Dem_StartOperationCycle();

    //flash_Init();
    //NvM_ReadBlock();
    Dem_Init();
    flash_Init();
    eraseSector0();
             
}

void SchM_Task100us(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : SchM_Task100us

Description     : Executes all cyclic tasks that need to run every 100us.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    

}
void SchM_Task1ms(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : SchM_Task1ms

Description     : Executes all cyclic tasks that need to run every 1ms.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    ms1++;
    setdutycycle(dutyCycle1);
    IoHwAna_Proc();
    IoHwDio_Proc();
    Check_ADC_Fault();
  

}
void SchM_Task10ms(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : SchM_Task10ms

Description     : Executes all cyclic tasks that need to run every 10ms.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    //Can_MessageDecode();
    // Can_TxMessageDecode();
    if(flagx ==1)
    {
        can_Transmit();
        flagx=0;
    }
      //Dem_EndOperationCycle();
     if(flag3 == 1)
        {
            eraseSector0();
           NvM_WriteBlock((uint32_t *)DEM_FLASH_ADDR, 
                   &flashBuffer[0]);

    NvM_WriteBlock((uint32_t *)(DEM_FLASH_ADDR + 8),
                   &flashBuffer[8]);
            flag3=0;
        }
    
  
}

void SchM_Start(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : SchM_Start

Description     : Initializes system modules and runs the scheduler loop.
                  Executes 100us, 1ms and 10ms tasks based on CPU timer ticks.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t TimerTrig1msTask = 0;
    uint8_t Count1msTask = 0;
    uint8_t Count10msTask = 0u;

    /*********** Call Init task ***********/
    SchM_Init();
	/**************************************/
   
    /* Run infinite loop */
    while(1u)
    {
        /* Capture timer at start of 100us task */
        TimerTrig1msTask = getTimerFlag();

        /* Check if the timer triggered for 100us */
        if(TimerTrig1msTask)
        {
            /* Increment 100us Task Counter */
            Count1msTask += 1u;

            /*********** Call 01ms task ***********/
            SchM_Task100us();
			/**************************************/

            /* Reset 100us Timer Trigger status */
            ResetTimerFlag();

            if(Count1msTask == 10u)
            {
                /* Reset 100us task counter */
                Count1msTask = 0u;

                /*********** Call 10ms task ***********/
				SchM_Task1ms();
				/**************************************/

                /* Increment 10ms Task Counter */
                Count10msTask++;
                if(Count10msTask == 10u)
                {
                    /* Reset 10ms task counter */
                    Count10msTask = 0;
                    /*********** Call 10ms task ***********/
                    SchM_Task10ms();
				    /**************************************/
                    
                }
            }
        }
    }
}