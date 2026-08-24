/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Diagnostic Event Manager(DEM) 

File Name   : Dem.c

Description : This is the source file for the DEM Module.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Dem_Cfg.h"
#include "Dem.h"
#include "Dem_Cfg.h"
#include "Dem_EventIds.h"
#include "NvM.h"
#include "Fim.h"
#include <string.h>
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Configurable Global Macros -----------------------------------------------------------*/
#define ADCA_CHANNELS          8U
#define ADCB_CHANNELS          2U
#define ADCC_CHANNELS          1U
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------- Global Variables Declaration --------------------------------------------------------------*/
Dem_EventMemoryEntry DemEventMemory[DEM_MAX_EVENT_COUNT];
uint8_t DemEventCount = 0U;

uint16_t adcValue;
uint16_t adcValue1;


extern uint16_t AdcAResult_U16[ADCA_CHANNELS];
extern uint16_t AdcBResult_U16[ADCB_CHANNELS];
extern uint16_t AdcCResult_U16[ADCC_CHANNELS];
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/
/*Dem State*/
typedef enum
{
    DEM_UNINIT = 0,
    DEM_PREINIT,
    DEM_INIT

}Dem_InitStateType;

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

static Dem_InitStateType Dem_InitState = DEM_UNINIT;

/* TRUE between StartOperationCycle() and EndOperationCycle() */

static bool Dem_OperationCycleActive = false;

/* Counts events lost because memory is full */

static uint16_t Dem_LostEventCount = 0U;
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Static Function Prototypes----------------------------------------------------------*/
static Std_ReturnType Dem_UpdateEvent(Dem_EventIdType EventId, Dem_EventStatusType status);

static Dem_EventMemoryEntry* Dem_FindOrCreateEntry(Dem_EventIdType EventId);

static void Dem_RemoveEntry(uint8_t index);

static void Dem_FillFreezeFrame(uint8_t *buffer);
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Dem_PreInit(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_PreInit

Description     : Initializes the Diagnostic Event Manager in the Pre-Initialization phase.
                  Clears the event memory, resets the event count, and prepares DEM to
                  accept fault reports before NvM restoration is completed.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Clear complete event memory */
    memset(DemEventMemory, 0, sizeof(DemEventMemory));

    /* Reset number of stored events */
    DemEventCount = 0U;

    /* Move DEM to PreInit state */
    Dem_InitState = DEM_PREINIT;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/



/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Dem_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_Init

Description     : Initializes the Diagnostic Event Manager after NvM initialization.
                  Restores diagnostic data, rebuilds the event count, merges any faults
                  reported during the PreInit phase, and changes the DEM state to INIT.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Backup events reported during PreInit */
    Dem_EventMemoryEntry PreInitBuffer[DEM_MAX_EVENT_COUNT];

    /* Save current PreInit event count */
    uint8_t PreInitCount = DemEventCount;

    /* Copy PreInit events before clearing memory */
    if(PreInitCount > 0U)
    {
        memcpy(PreInitBuffer, DemEventMemory, PreInitCount * sizeof(Dem_EventMemoryEntry));
    }

    /* Clear event memory before restoring NvM data */  
     memset(DemEventMemory, 0, sizeof(DemEventMemory));

    /* Read NvM */

    // if(NvM_ReadBlock(NVM_BLOCK_ID_FAULT_MEM, DemEventMemory) != E_OK)
    // {
    //     memset(DemEventMemory, 0, sizeof(DemEventMemory));
    // }

    /* Recalculate number of valid events stored */
    DemEventCount = 0U;
    uint8_t i;
    
    for(i = 0U; i < DEM_MAX_EVENT_COUNT; i++)
    {
        /* Count valid stored DTC entries */
        if(DemEventMemory[i].dtc != 0U)
        {
            DemEventCount++;
        }
        else
        {
            /* Stop once an empty slot is found */
            break;
        }
    }

    Dem_InitState = DEM_INIT;

    /* Merge PreInit Events */

    for(i = 0U; i < PreInitCount; i++)
    {
        if(PreInitBuffer[i].status == DEM_EVENT_ACTIVE)
        {
            (void)Dem_UpdateEvent(PreInitBuffer[i].eventId, DEM_EVENT_ACTIVE);
        }
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_StartOperationCycle(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_StartOperationCycle

Description     : Starts a new diagnostic operation cycle.
                  Clears the failedThisCycle flag for all stored events and marks the
                  operation cycle as active.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Operation cycle started successfully.
                  E_NOT_OK - DEM not initialized or operation cycle already active.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;
    /* DEM must be initialized */
    if(Dem_InitState != DEM_INIT)
    {
        return E_NOT_OK;
    }

    /* Prevent starting the same cycle twice */ 
    if(Dem_OperationCycleActive == true)
    {
        return E_NOT_OK;
    }

    /* Clear cycle-specific failure flags */
    for(i = 0U; i < DemEventCount; i++)
    {
        DemEventMemory[i].failedThisCycle = false;
    }

    /* Mark operation cycle as active */
    Dem_OperationCycleActive = true;

    return E_OK;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType status)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_ReportErrorStatus

Description     : Reports the current diagnostic status of a configured event.
                  Validates the input parameters and updates the event information
                  through the internal DEM update function.

In Parameter    : EventId - Diagnostic Event Identifier.
                  status  - Current event status (ACTIVE / INACTIVE).

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Event updated successfully.
                  E_NOT_OK - Invalid parameters or DEM not initialized.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* DEM must be initialized before accepting reports */
    if(Dem_InitState == DEM_UNINIT)
    {
        return E_NOT_OK;
    }

    /* Validate Event ID */
    if(EventId >= DEM_MAX_EVENT_COUNT)
    {
        return E_NOT_OK;
    }

    /* Ensure event is configured */
    if(Dem_EventConfig[EventId].DtcCode == 0U)
    {
        return E_NOT_OK;
    }

    /* Accept only valid event states */
    if((status != DEM_EVENT_ACTIVE) && (status != DEM_EVENT_INACTIVE))
    {
        return E_NOT_OK;
    }

    /* Update event memory */
    return Dem_UpdateEvent(EventId, status);
   

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/




/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_EndOperationCycle(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_EndOperationCycle

Description     : Ends the current diagnostic operation cycle.
                  Performs aging of inactive events, removes healed events, and
                  prepares the DEM for the next operation cycle.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Operation cycle ended successfully.
                  E_NOT_OK - Operation cycle not active or DEM not initialized.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;
    bool MemoryChanged = false;

    if(Dem_InitState != DEM_INIT)
    {
        return E_NOT_OK;
    }

    if(Dem_OperationCycleActive == false)
    {
        return E_NOT_OK;
    }

    for(i = DemEventCount; i > 0U; i--)
    {
        uint8_t index = i - 1U;
        /* Get pointer to current event */
        Dem_EventMemoryEntry *Entry = &DemEventMemory[index];

        /* Get configured healing cycles */
        uint8_t HealingCycles = Dem_EventConfig[Entry->eventId].HealingCycles;

        /* Fault did not occur in this cycle */
        if(Entry->failedThisCycle == false)
        {
            if(HealingCycles > 0U)
            {
                 /* Increase aging counter */
                Entry->agingCounter++;

                MemoryChanged = true;
                
                /* Remove DTC once healing is complete */
                if(Entry->agingCounter >= HealingCycles)
                {
                    Dem_RemoveEntry(index);
                    continue;
                }
            }
        }
        else
        {
            /* Fault occurred again this cycle */
            MemoryChanged = true;
        }
        /* Prepare for next operation cycle */
        Entry->failedThisCycle = false;
    }

    Dem_OperationCycleActive = false;

    // if(MemoryChanged == true)
    // {
    //     (void)NvM_WriteBlock(NVM_BLOCK_ID_FAULT_MEM,
    //                          DemEventMemory);
    // }

    return E_OK;
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_ClearDTC(Dem_DTCType dtc)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_ClearDTC

Description     : Clears the specified Diagnostic Trouble Code (DTC) from the event
                  memory if it exists.

In Parameter    : dtc - Diagnostic Trouble Code.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - DTC cleared successfully.
                  E_NOT_OK - DTC not found.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;

    for(i = 0U; i < DemEventCount; i++)
    {
        if(DemEventMemory[i].dtc == dtc)
        {
            Dem_RemoveEntry(i);

            //(void)NvM_WriteBlock(NVM_BLOCK_ID_FAULT_MEM, DemEventMemory);

            return E_OK;
        }
    }

    return E_NOT_OK;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_GetEventStatus(Dem_EventIdType EventId, Dem_EventStatusType *status)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_GetEventStatus

Description     : Returns the current status of the requested diagnostic event.
                  If the event is not stored in memory, the status is returned
                  as DEM_EVENT_INACTIVE.

In Parameter    : EventId - Diagnostic Event Identifier.

Out Parameter   : status - Pointer to store the current event status.

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Event status returned successfully.
                  E_NOT_OK - Invalid pointer.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint32_t dtc;

    uint8_t i;

    if(status == NULL)
    {
        return E_NOT_OK;
    }

    dtc = Dem_EventConfig[EventId].DtcCode;

    for(i = 0U; i < DemEventCount; i++)
    {
        if(DemEventMemory[i].dtc == dtc)
        {
            *status = DemEventMemory[i].status;
            return E_OK;
        }
    }

    *status = DEM_EVENT_INACTIVE;

    return E_OK;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
Std_ReturnType Dem_GetFreezeFrame(Dem_DTCType dtc, uint8_t *buffer)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_GetFreezeFrame

Description     : Retrieves the freeze frame data associated with the specified
                  Diagnostic Trouble Code.

In Parameter    : dtc - Diagnostic Trouble Code.

Out Parameter   : buffer - Buffer to receive the freeze frame data.

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Freeze frame copied successfully.
                  E_NOT_OK - DTC not found or invalid buffer.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;

    if(buffer == NULL)
    {
        return E_NOT_OK;
    }

    for(i = 0U; i < DemEventCount; i++)
    {
        if(DemEventMemory[i].dtc == dtc)
        {
            memcpy(buffer, DemEventMemory[i].freezeFrame, DEM_MAX_FF_SIZE);

            return E_OK;
        }
    }

    return E_NOT_OK;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static Std_ReturnType Dem_UpdateEvent(Dem_EventIdType EventId, Dem_EventStatusType status)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_UpdateEvent

Description     : Internal function that updates the event memory for the specified
                  diagnostic event. Handles occurrence counting, freeze frame
                  capture, aging reset, status transition, and FiM notification.

In Parameter    : EventId - Diagnostic Event Identifier.
                  status  - Updated event status.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Std_ReturnType
                  E_OK     - Event updated successfully.
                  E_NOT_OK - Event memory full.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    Dem_EventMemoryEntry *Entry;

    /* Find existing event or create a new one */
    Entry = Dem_FindOrCreateEntry(EventId);
    
    Dem_EventStatusType previousStatus;
    if(Entry == NULL)
    {
        return E_NOT_OK;
    }

    previousStatus = Entry->status;
    if(status == DEM_EVENT_ACTIVE)
    {
        if(previousStatus == DEM_EVENT_INACTIVE)
        {
            if(Entry->occurrenceCount < 0xFFFFU)
            {
                Entry->occurrenceCount++;
            }
            /* Reset aging because fault reappeared */
            Entry->agingCounter = 0U;

            /* Store freeze frame data */
            Dem_FillFreezeFrame(Entry->freezeFrame);

            /* Inform FiM that fault became active */
            FiM_DemTriggerOnEventStatus(EventId, DEM_EVENT_ACTIVE);
        }

        /* Update event status */
        Entry->status = DEM_EVENT_ACTIVE;

          /* Mark event failed in current cycle */
        Entry->failedThisCycle = true;
    }
    else
    {
        /* Fault is no longer active */
        Entry->status = DEM_EVENT_INACTIVE;
       
        if (previousStatus == DEM_EVENT_ACTIVE)
        {
            /* Genuine transition: notify FIM */
            FiM_DemTriggerOnEventStatus(EventId, DEM_EVENT_INACTIVE);
        }
    }

    return E_OK;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static Dem_EventMemoryEntry* Dem_FindOrCreateEntry(Dem_EventIdType EventId)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_FindOrCreateEntry

Description     : Searches the event memory for the specified event.
                  If the event is not found and free space is available,
                  a new event entry is created and initialized.

In Parameter    : EventId - Diagnostic Event Identifier.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Pointer to the corresponding event memory entry.
                  NULL if no free event memory is available.
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint32_t dtc;

    uint8_t i;

    dtc = Dem_EventConfig[EventId].DtcCode;
    
    /* Search for existing event */
    for(i = 0U; i < DemEventCount; i++)
    {
        if(DemEventMemory[i].dtc == dtc)
        {
            return &DemEventMemory[i];
        }
    }

    /* Create new entry if memory is available */
    if(DemEventCount < DEM_MAX_EVENT_COUNT)
    {
        Dem_EventMemoryEntry *Entry;

        Entry = &DemEventMemory[DemEventCount];

        memset(Entry, 0, sizeof(Dem_EventMemoryEntry));

        Entry->dtc = dtc;

        Entry->eventId = EventId;

        Entry->status = DEM_EVENT_INACTIVE;

        memset(Entry->freezeFrame, 0xFF, DEM_MAX_FF_SIZE);

        DemEventCount++;

        return Entry;
    }

    if(Dem_LostEventCount < 0xFFFFU)
    {
        Dem_LostEventCount++;
    }

    return NULL;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static void Dem_RemoveEntry(uint8_t index)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_RemoveEntry

Description     : Removes the specified diagnostic event from event memory.
                  Releases any associated FiM inhibition, shifts remaining entries
                  to maintain a contiguous event memory, and updates the event count.

In Parameter    : index - Event memory index to remove.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint8_t i;

    if((DemEventCount == 0U) || (index >= DemEventCount))
    {
        return;
    }
    if (DemEventMemory[index].status == DEM_EVENT_ACTIVE)
    {
        FiM_DemTriggerOnEventStatus(DemEventMemory[index].eventId, DEM_EVENT_INACTIVE);
    }
    /* Shift remaining entries */
    for(i = index; i < (DemEventCount - 1U); i++)
    {
        DemEventMemory[i] = DemEventMemory[i + 1U];
    }

    /* Clear last slot */
    memset(&DemEventMemory[DemEventCount - 1U], 0, sizeof(Dem_EventMemoryEntry));

    DemEventCount--;
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
static void Dem_FillFreezeFrame(uint8_t *buffer)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dem_FillFreezeFrame

Description     : Captures and stores the current diagnostic freeze frame data
                  when a fault becomes active. Currently stores placeholder
                  values and can later be extended with actual system signals.

In Parameter    : buffer - Pointer to the freeze frame storage buffer.

Out Parameter   : N/A

In-Out Parameter: buffer

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    memset(buffer, 0xFF, DEM_MAX_FF_SIZE);

    /* Replace with actual signal values */

    // buffer[0] = 0xAAU;
    // buffer[1] = 0x55U;
    // buffer[2] = 0x01U;
    // buffer[3] = 0x10U;
    /* Store ADC Channel 0 value */
    buffer[0] = (uint8_t)(adcValue & 0xFFU);          /* Low byte */
    buffer[1] = (uint8_t)((adcValue >> 8) & 0xFFU);   /* High byte */

    /* Store ADC Channel 1 value */
    buffer[2] = (uint8_t)(adcValue1 & 0xFFU);         /* Low byte */
    buffer[3] = (uint8_t)((adcValue1 >> 8) & 0xFFU);  /* High byte */
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Check_ADC_Fault(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Check_ADC_Fault

Description     : Reads ADC channel values, evaluates configured fault conditions,
                  and reports the corresponding diagnostic event status to DEM.

                  - Reports THROTTLE1_HIGH when ADC0 exceeds the upper threshold.
                  - Reports THROTTLE1_LOW when ADC0 falls below the lower threshold.
                  - Reports THROTTLE2_HIGH when ADC1 exceeds the upper threshold.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
 {
    adcValue = AdcAResult_U16[0];
    adcValue1 = AdcAResult_U16[1];

    if(adcValue > 3000U)
    {
        (void)Dem_ReportErrorStatus(0, DEM_EVENT_ACTIVE);
    }
    else
    {
        (void)Dem_ReportErrorStatus(0, DEM_EVENT_INACTIVE);
    }
    if(adcValue < 10)
    {
         (void)Dem_ReportErrorStatus(1, DEM_EVENT_ACTIVE);
    }
    else
    {
         (void)Dem_ReportErrorStatus(1, DEM_EVENT_INACTIVE);
    }
    if(adcValue1 > 3000U)
    {
         (void)Dem_ReportErrorStatus(2, DEM_EVENT_ACTIVE);
    }
    else
    {
          (void)Dem_ReportErrorStatus(2, DEM_EVENT_INACTIVE);
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/






