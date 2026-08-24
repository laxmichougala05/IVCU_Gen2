/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: NvM

File Name  : NvM.c

Description: This is the NvM source file.

Version    : 1.0

Date       : 

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "driverlib.h"
#include "device.h"
#include "Dem_Cfg.h"
#include "NvM.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

Fapi_StatusType status;
Fapi_FlashStatusType gFlashStatus;



//uint16_t flashBuffer[16];
uint16_t flashData[8];


 extern Dem_EventMemoryEntry DemEventMemory[DEM_MAX_EVENT_COUNT];
 uint8_t flashBuffer[sizeof(DemEventMemory)];


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void flash_Init(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : flash_Init

Description     : Initializes the Flash module and Flash API.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

{
    Flash_initModule(FLASH0CTRL_BASE, FLASH0ECC_BASE, 3);

    Fapi_initializeAPI(FlashTech_CPU0_BASE_ADDRESS, DEVICE_SYSCLK_FREQ/1000000);

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#pragma CODE_SECTION(ClearFSMStatus, ".TI.ramfunc");
void ClearFSMStatus(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : ClearFSMStatus

Description     : Clears Flash FSM status before performing erase or
                  programming operations.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void

---------------------------------------------------------------------------------------------------------------------------------------------------------*/
{

    while(Fapi_checkFsmForReady() != Fapi_Status_FsmReady)
    {
    }

    gFlashStatus = Fapi_getFsmStatus();

    if(gFlashStatus != 0)
    {
        Fapi_issueAsyncCommand(Fapi_ClearStatus);

        while(Fapi_getFsmStatus() != 0)
        {
        }
    }
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#pragma CODE_SECTION(eraseSector0, ".TI.ramfunc");
void eraseSector0(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : eraseSector0

Description     : Erases the configured Flash sector used for NvM data
                  storage.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void

---------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
     ClearFSMStatus();
    status = Fapi_setActiveFlashBank(Fapi_FlashBank0);
    if(status != Fapi_Status_Success) while(1);

    status = Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE + FLASH_O_CMDWEPROTA, 0xFFFFF000);

    if(status != Fapi_Status_Success) while(1);

    status = Fapi_issueAsyncCommandWithAddress(Fapi_EraseSector, (uint32_t*)BLANK0_SECTOR1_ADDR);
    if(status != Fapi_Status_Success) while(1);

    while(Fapi_checkFsmForReady() != Fapi_Status_FsmReady);
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void NvM_ReadBlock(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : NvM_ReadBlock

Description     : Reads the stored DEM event data from Flash memory into
                  RAM.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void

---------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;
    status = Fapi_setActiveFlashBank(Fapi_FlashBank0);

    status = Fapi_setupBankSectorEnable(FLASH_WRAPPER_PROGRAM_BASE + FLASH_O_CMDWEPROTA, 0xFFFFF000);
    uint16_t *flashPtr;
    flashPtr=(uint16_t *)DEM_FLASH_ADDR;
    // Dem_EventMemory[0].dtc = flashPtr[0];
    // Dem_EventMemory[0].status = (uint8_t)flashPtr[1];
    // Dem_EventMemory[0].occurrenceCount =(uint8_t)flashPtr[2];
    // Dem_EventMemory[0].agingCounter =(uint8_t)flashPtr[3];
    //Dem_EventMemory[0].freezeFrame =(uint8_t)flashPtr[4];
    
    //uint16_t *flashPtr = (uint16_t *)DEM_FLASH_ADDR;

    for(i = 0; i < 5; i++)
    {
        flashData[i] = flashPtr[i];
    }

}


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#pragma CODE_SECTION(NvM_WriteBlock, ".TI.ramfunc");
void NvM_WriteBlock(uint32_t *address, uint16_t *data)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : NvM_WriteBlock

Description     : Programs the supplied data into the specified Flash
                  memory location.

In Parameter    : address - Flash destination address.
                  data    - Pointer to data buffer.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void

---------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    ClearFSMStatus();
  
    status = Fapi_setActiveFlashBank(Fapi_FlashBank0);

    status = Fapi_setupBankSectorEnable(
                FLASH_WRAPPER_PROGRAM_BASE +
                FLASH_O_CMDWEPROTA,
                0xFFFFF000);
   
   

    memset(flashBuffer, 0xff, sizeof(flashBuffer));

    memcpy(flashBuffer, DemEventMemory, sizeof(DemEventMemory));

 
    status = Fapi_issueProgrammingCommand(
                (uint32_t *)address,
                data,
                8,
                0,
                0,
                  Fapi_AutoEccGeneration);


    while(Fapi_checkFsmForReady()!=Fapi_Status_FsmReady);

    if(status != Fapi_Status_Success)
    {
        ESTOP0;
    }

    //gFlashStatus = Fapi_getFsmStatus();
    //uint16_t *flashPtr = (uint16_t *)DEM_FLASH_ADDR;

// for(i = 0; i < 8; i++)
// {
//     flashData[i] = flashPtr[i];
// }


   

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/



    



