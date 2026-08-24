/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c)2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Function Inhibition Manager (FIM)

File Name   : FiM.c

Description : This is the source file for the FiM Module.

Version     : 1.0

Date        : 27 dwww February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "FiM.h"
#include "FiM_Cfg.h"
#include "Dem.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Static Global Variables ---------------------------------------------------------*/

/* Inhibition counter for every configured FID.
 *
 * Counter = 0
 *      Function is permitted.
 *
 * Counter > 0
 *      Function is inhibited.
 */
static uint8_t FiM_InhibitionCounter[FIM_MAX_FID_COUNT];

/* Indicates whether FiM has completed initialization */
static bool FiM_Initialized = FALSE;

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Interface Functions -------------------------------------------------------*/

/*------------------------------------------------
 * Initialize FiM
 *-----------------------------------------------*/
void FiM_Init(void)
{
    uint8_t i;

    /* Reset all inhibition counters */
    for(i = 0U; i < FIM_MAX_FID_COUNT; i++)
    {
        FiM_InhibitionCounter[i] = 0U;
    }

    /* Synchronize counters with current DEM Event Memory */
    for(i = 0U; i < FiM_InhibitionLinkCount; i++)
    {
        Dem_EventStatusType status;

        /* Read current status of configured Event */
        if(Dem_GetEventStatus(FiM_InhibitionConfig[i].EventId,
                              &status) == E_OK)
        {
            /* Event already active */
            if(status == DEM_EVENT_ACTIVE)
            {
                /* Increment corresponding FID counter */
                FiM_InhibitionCounter
                [
                    FiM_InhibitionConfig[i].Fid
                ]++;
            }
        }
    }

    /* Mark FiM initialization complete */
    FiM_Initialized = TRUE;
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------
 * DEM Callback
 *-----------------------------------------------*/
void FiM_DemTriggerOnEventStatus
(
    Dem_EventIdType EventId,
    Dem_EventStatusType newStatus
)
{
    uint8_t i;

    /* Ignore notifications before initialization */
    if(FiM_Initialized == FALSE)
    {
        return;
    }

    /* Search every configured Event-FID mapping */
    for(i = 0U; i < FiM_InhibitionLinkCount; i++)
    {
        if(FiM_InhibitionConfig[i].EventId == EventId)
        {
            uint8_t Fid =
            FiM_InhibitionConfig[i].Fid;

            /* Event became ACTIVE */
            if(newStatus == DEM_EVENT_ACTIVE)
            {
                if(FiM_InhibitionCounter[Fid] < 0xFFU)
                {
                    /* Increase inhibition count */
                    FiM_InhibitionCounter[Fid]++;
                }
            }
            else
            {
                /* Event became INACTIVE */
                if(FiM_InhibitionCounter[Fid] > 0U)
                {
                    /* Release inhibition */
                    FiM_InhibitionCounter[Fid]--;
                }
            }
        }
    }
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------
 * Get Function Permission
 *-----------------------------------------------*/
Std_ReturnType FiM_GetFunctionPermission
(
    uint8_t Fid,
    bool *permitted
)
{
    /* Validate input parameters */
    if((permitted == NULL) ||
       (Fid >= FIM_MAX_FID_COUNT) ||
       (FiM_Initialized == FALSE))
    {
        return E_NOT_OK;
    }

    /* Function is permitted only if no active
       Event inhibits it */
    *permitted =
    (
        FiM_InhibitionCounter[Fid] == 0U
    ) ? TRUE : FALSE;

    return E_OK;
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
/* BELOW FUNCTION IS AN EXAMPLE OF HOW WOULD APPLICATION LAYER CALLS THE FUNCTION Fim_GetFunctionPermission
 * Remove it once you understand the flow and showing it to the application layer developers.
 *
 * */
//void RefuelM_Proc10ms(void)
//{
//    boolean permitted = FALSE;
//
//    (void)FiM_GetFunctionPermission(FIM_FID_REFUELING, &permitted);
//
//    if (permitted == TRUE)
//    {
//        /* normal refueling state machine */
//    }
//    else
//    {
//        /* inhibited: abort/hold sequence, close valves, safe state */
//    }
//}
