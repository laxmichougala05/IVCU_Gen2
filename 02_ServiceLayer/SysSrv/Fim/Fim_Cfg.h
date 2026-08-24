/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Function Inhibition Manager (FIM)

File Name   : FiM_Cfg.h

Description : This is the Header file for the FiM Module.

Version     : 1.0

Date        : 01 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef FIM_CFG_H
#define FIM_CFG_H

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Dem_Cfg.h"
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Macros -------------------------------------------------------------------*/

/* Maximum number of Function IDs (FIDs) supported */
#define FIM_MAX_FID_COUNT          8U

/* Maximum number of Event-to-FID inhibition links */
#define FIM_MAX_INHIBITION_LINKS   16U

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs ----------------------------------------------------------------*/

/*==================================================
 * Function Identifiers (FIDs)
 *
 * Each FID represents one application function
 * that can be inhibited by one or more DEM Events.
 *==================================================*/

/* Function ID : Throttle Sensor 1 High Control */
#define FIM_FID_THROTTLE_1H_CONTROL      0U

/* Function ID : Throttle Sensor 1 Low Control */
#define FIM_FID_THROTTLE_1L_CONTROL      1U

/* Function ID : Throttle Sensor 2 High Control */
#define FIM_FID_THROTTLE_2H_CONTROL      2U

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs ----------------------------------------------------------------*/

/*==================================================
 * Event-FID Mapping Structure
 *
 * Each entry defines one inhibition link:
 *
 * DEM Event  --->  Function ID
 *
 * One Event can inhibit multiple Functions.
 * One Function can be inhibited by multiple Events.
 *==================================================*/
typedef struct
{
    Dem_EventIdType EventId;     /* DEM Event Identifier */

    uint8_t         Fid;         /* Function Identifier */

}FiM_InhibitionLinkType;

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------- Global Variables Declaration --------------------------------------------------------------*/
/* Event-to-FID configuration table */
extern const FiM_InhibitionLinkType
FiM_InhibitionConfig[FIM_MAX_INHIBITION_LINKS];

/* Number of valid inhibition links configured */
extern const uint8_t FiM_InhibitionLinkCount;

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif /* FIM_CFG_H */