/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Function Inhibition Manager (FIM)

File Name   : FiM.h

Description : This is the Header file for the FiM Module.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef FIM_H
#define FIM_H

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "FiM_Cfg.h"
#include "Dem_Cfg.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Interface Functions -------------------------------------------------------*/

/*------------------------------------------------
 * Initializes the FiM module.
 *
 * This function synchronizes FiM with the current
 * DEM Event Memory after DEM initialization.
 *-----------------------------------------------*/
void FiM_Init(void);

/*------------------------------------------------
 * Returns whether a Function Identifier (FID)
 * is permitted to execute.
 *
 * Input :
 *      Fid        -> Function Identifier
 *
 * Output :
 *      permitted  -> TRUE  : Function allowed
 *                    FALSE : Function inhibited
 *
 * Return :
 *      E_OK
 *      E_NOT_OK
 *-----------------------------------------------*/
Std_ReturnType FiM_GetFunctionPermission
(
    uint8_t Fid,
    bool *permitted
);

/*------------------------------------------------
 * Callback from DEM.
 *
 * Updates inhibition counters whenever a DEM
 * Event changes state.
 *-----------------------------------------------*/
void FiM_DemTriggerOnEventStatus
(
    Dem_EventIdType EventId,
    Dem_EventStatusType newStatus
);

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif /* FIM_H */