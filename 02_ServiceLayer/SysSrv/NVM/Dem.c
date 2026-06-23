#include "Dem.h"
#include "NvM.h"
#include "Dem_Cfg.h"


Dem_EventMemoryType Dem_EventMemory[DEM_MAX_EVENT_COUNT];
uint16_t size = sizeof(Dem_EventMemory);
uint32_t words = sizeof(Dem_EventMemory) / sizeof(uint16_t);
extern uint8_t NvM_WriteRequest;
void Dem_Init(void)
{
    
    uint16_t i;
    if(Dem_EventMemory[0].dtc == 0xFFFFFFFF)
    {
        for(i=0;i<DEM_MAX_EVENT_COUNT;i++)
        {
            Dem_EventMemory[i].dtc = 0;
            Dem_EventMemory[i].status = DEM_EVENT_STATUS_PASSED;
            Dem_EventMemory[i].occurrenceCount = 0;
            Dem_EventMemory[i].agingCounter = 0;
            Dem_EventMemory[i].freezeFrame = 0;
       }
    }
}

void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType status, uint16_t AdcValue)
{
    if(status == DEM_EVENT_STATUS_FAILED)
    {
      
        Dem_EventMemory[EventId].dtc = Dem_EventConfig[EventId].DtcCode;
        Dem_EventMemory[EventId].occurrenceCount++;
        Dem_EventMemory[EventId].freezeFrame = AdcValue;
        Dem_EventMemory[EventId].status = DEM_EVENT_STATUS_FAILED;
          
    }
    else
    {
        
       
        Dem_EventMemory[EventId].status = DEM_EVENT_STATUS_PASSED;
    }

}


void Dem_EndOperationCycle(void)
{
    uint16_t i;

    for(i=0;i<DEM_MAX_EVENT_COUNT;i++)
    {
        if(Dem_EventMemory[i].status == DEM_EVENT_STATUS_PASSED) 
        {
            Dem_EventMemory[i].agingCounter++;

            if(Dem_EventMemory[i].agingCounter >= Dem_EventConfig[i].HealingCycles)
            {
                Dem_EventMemory[i].dtc = 0;
                //Dem_EventMemory[i].occurrenceCount = 0;
                // Dem_EventMemory[i].agingCounter = 0;
                // Dem_EventMemory[i].freezeFrame = 0;

            }
        }
        // else
        // {
        //     Dem_EventMemory[i].agingCounter = 0;
        // }
    }
 
}


#define ADCA_CHANNELS          8U
#define ADCB_CHANNELS          2U
#define ADCC_CHANNELS          1U

#define ADC_MAX_CHANNELS       8U

uint16_t adcValue, adcValue1;
uint8_t faultActive = 0;

extern uint16_t AdcAResult_U16[ADCA_CHANNELS];
extern uint16_t AdcBResult_U16[ADCB_CHANNELS];
extern uint16_t AdcCResult_U16[ADCC_CHANNELS];


void Check_ADC_Fault(void)
{
    adcValue = AdcAResult_U16[0];
    adcValue1 = AdcAResult_U16[1];

    
    if(adcValue > 3000)
        Dem_ReportErrorStatus(0, DEM_EVENT_STATUS_FAILED, adcValue);
    else
        Dem_ReportErrorStatus(0, DEM_EVENT_STATUS_PASSED, adcValue);
       
    if(adcValue < 10)
        Dem_ReportErrorStatus(1, DEM_EVENT_STATUS_FAILED, adcValue);
    else
        Dem_ReportErrorStatus(1, DEM_EVENT_STATUS_PASSED, adcValue);

    if(adcValue1 > 3000)
        Dem_ReportErrorStatus(2, DEM_EVENT_STATUS_FAILED, adcValue1);
    else
        Dem_ReportErrorStatus(2, DEM_EVENT_STATUS_PASSED, adcValue1);
}







