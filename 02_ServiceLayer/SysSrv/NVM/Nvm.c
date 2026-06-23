#include "driverlib.h"
#include "device.h"
#include "FlashTech_F28P55x_C28x.h"
#include "flash_programming_f28p55x.h"
#include "Dem_Cfg.h"
#include "NvM.h"
Fapi_StatusType status;
Fapi_FlashStatusType gFlashStatus;
uint8_t NvM_WriteRequest;
 uint16_t i;
 uint16_t flashBuffer[16];
 uint16_t flashData[8];
 extern Dem_EventMemoryType Dem_EventMemory[DEM_MAX_EVENT_COUNT];

#define DEM_FLASH_ADDR 0xA0400U
#define BLANK0_SECTOR1_ADDR 0xA0400U

void flash_Init(void)

{
    Flash_initModule(FLASH0CTRL_BASE, FLASH0ECC_BASE, 3);

    Fapi_initializeAPI(FlashTech_CPU0_BASE_ADDRESS, DEVICE_SYSCLK_FREQ/1000000);
   

}



#pragma CODE_SECTION(ClearFSMStatus, ".TI.ramfunc");
void ClearFSMStatus(void)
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


#pragma CODE_SECTION(eraseSector0, ".TI.ramfunc");
void eraseSector0(void)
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


void NvM_ReadBlock(void)
{
    status = Fapi_setActiveFlashBank(Fapi_FlashBank0);

    status = Fapi_setupBankSectorEnable(
                FLASH_WRAPPER_PROGRAM_BASE +
                FLASH_O_CMDWEPROTA,
                0xFFFFF000);


    uint16_t *flashPtr;
    flashPtr=(uint16_t *)DEM_FLASH_ADDR;
    Dem_EventMemory[0].dtc = flashPtr[0];
    Dem_EventMemory[0].status = (uint8_t)flashPtr[1];
    Dem_EventMemory[0].occurrenceCount =(uint8_t)flashPtr[2];
    Dem_EventMemory[0].agingCounter =(uint8_t)flashPtr[3];
    Dem_EventMemory[0].freezeFrame =(uint8_t)flashPtr[4];
    
    //uint16_t *flashPtr = (uint16_t *)DEM_FLASH_ADDR;

    for(i = 0; i < 5; i++)
    {
        flashData[i] = flashPtr[i];
    }

}

//uint16_t flashBuffer[8] = {0};
#pragma CODE_SECTION(NvM_WriteBlock, ".TI.ramfunc");
void NvM_WriteBlock(uint32_t *var, uint16_t *var1)
{
    ClearFSMStatus();
    // var1=var;
  

    status = Fapi_setActiveFlashBank(Fapi_FlashBank0);

    status = Fapi_setupBankSectorEnable(
                FLASH_WRAPPER_PROGRAM_BASE +
                FLASH_O_CMDWEPROTA,
                0xFFFFF000);
   
   

    memset(flashBuffer, 0xff, sizeof(flashBuffer));

    memcpy(
        flashBuffer,
        Dem_EventMemory,
        sizeof(Dem_EventMemory));

    // NvM_FlashWrite(
    //     DEM_FLASH_ADDR,
    //     flashBuffer,
    //     15);

    status = Fapi_issueProgrammingCommand(
                (uint32_t *)var,
                var1,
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




    



