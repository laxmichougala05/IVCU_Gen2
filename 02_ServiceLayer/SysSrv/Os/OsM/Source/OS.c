/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2025 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : OS Module

File Name   : Os.c

Description : This is the source file for the OS Module.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "OS_Int.h"
#include "c2000_freertos.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/
#define OS_DEM_FLASH_ADDR (0xA0800U)

uint32_t Os_CanTxRequest_U32 = 0U;
uint16_t Os_DemFlashWriteRequest_U16 = 0U;
uint32_t dutyCycle1=0;
uint32_t Osms1, ms2;
uint16_t tx1Data = 0x4002;
extern uint16_t flashBuffer[16];
extern Dem_EventMemoryEntry DemEventMemory[DEM_MAX_EVENT_COUNT];

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Function Declarations -------------------------------------------------------------*/
static void OS_Init(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

static void OS_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : OS_Init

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
    //Spi_Config();
    // Master_SpiConfig();
    /* Initialize EPWM driver */
    //PWM_GlobalInit();
    /* Initialize IO Hardware Analog */
    IoHwAna_Init();
    // /* Initialize UART driver */
    // Uart_Init();
    SPI_Init();
   
    /* Initialize HighSide driver */
   HighSideDriver_Init();

    Dem_PreInit();
     Dem_Init();
     FiM_Init();
    //  Dem_StartOperationCycle();
    // /* Initialize Diagnostic Event Manager */
    // Dem_Init();
    /* Initialize Flash programming interface */
    flash_Init();
    
    
}

void OS_Start(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : OS_Start

Description     : Initializes system modules and starts the FreeRTOS scheduler.

In Parameter    : None

Out Parameter   : None

In-Out Parameter: None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Call Init task */
    OS_Init();
    /* Start the FreeRTOS scheduler */
    vTaskStartScheduler();

    /* Stop execution if start of FreeRTOS scheduler fails */
    while(1)
    {
    }
}

void Cpu_Main_Task100us(void *pvParameters)
/*---------------------------------------------------------------------------
Function Name   : Cpu_Main_Task100us

Description     : Executes all cyclic tasks that need to run every 100us.

In Parameter    : pvParameters

Out Parameter   : None

In-Out Parameter: None

Return          : None
---------------------------------------------------------------------------*/
{
    TickType_t xLastWakeTime;
 
    xLastWakeTime = xTaskGetTickCount();                        // Capture current tick count as reference time

    for(;;)
    {
        vTaskDelayUntil(&xLastWakeTime, 1);      // Wake up task for every 100us
    }
}


void Cpu_Main_Task1ms(void *pvParameters)
/*---------------------------------------------------------------------------
Function Name   : Cpu_Main_Task1ms

Description     : Executes all cyclic tasks that need to run every 1ms.

In Parameter    : pvParameters

Out Parameter   : None

In-Out Parameter: None

Return          : None
---------------------------------------------------------------------------*/
{
    TickType_t xLastWakeTime;
 
    xLastWakeTime = xTaskGetTickCount();                        // Capture current tick count as reference time

    for(;;)
    {
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(1));      // Wake up task for every 1ms
        
       

        //  DINT;     

        // CaptureCurrentTick();

        // DEVICE_DELAY_US(10);

        // elapsedTicks();

        // EINT;     
        Osms1++;

        // setdutycycle(dutyCycle1);

        //  IoHwAna_Proc();
        
        IoHwDio_Proc();
        HighSideDriver_Proc_10ms();

        //Check_ADC_Fault();
        
        // Dem_EndOperationCycle();

        // Uart_Transmit();

        // HighSide_Proc();
    }
}


void Cpu_Main_Task10ms(void *pvParameters)
/*---------------------------------------------------------------------------
Function Name   : Cpu_Main_Task10ms

Description     : Executes all cyclic tasks that need to run every 10ms.

In Parameter    : pvParameters

Out Parameter   : None

In-Out Parameter: None

Return          : None
---------------------------------------------------------------------------*/
{
    TickType_t xLastWakeTime;

    xLastWakeTime = xTaskGetTickCount();                        // Capture current tick count as reference time
    for(;;)
    {
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(10));     // Wake up task for every 10ms
        
       
        // Can_TxMessageDecode();
        // if(Os_CanTxRequest_U32 == 1)
        // {
        //     can_Transmit();
        //     Os_CanTxRequest_U32 = 0;
        // }
        // HighSideDriver_Access_Standard_Diag_Reg();
    //     Spi_Read_HighSideDriver(tx1Data);
        Can_McuMessageDecode();
 
        Can_TxMessageDecode();
   
    // // if(flagx ==1)
    // // {
        can_Transmit();
        

        
        //Dem_EndOperationCycle();
        // if(Os_DemFlashWriteRequest_U16 == 1)
        // {
        //     eraseSector0();
        //     //uint8_t i;
        //     // for(i = 0; i < sizeof(DemEventMemory)/2; i += 8)
        //     // {
        //     //     NvM_WriteBlock((uint32_t *)(OS_DEM_FLASH_ADDR + (i * 2)),
        //     //        &flashBuffer[i]);
        //     // }
        //     NvM_WriteBlock((uint32_t *)OS_DEM_FLASH_ADDR, &flashBuffer[0]);

        //      NvM_WriteBlock((uint32_t *)(OS_DEM_FLASH_ADDR + 8), &flashBuffer[8]);
        //     Os_DemFlashWriteRequest_U16 = 0;
        // }                                
    }
}
