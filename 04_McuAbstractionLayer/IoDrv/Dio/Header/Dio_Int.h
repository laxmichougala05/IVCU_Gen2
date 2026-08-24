/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Driver

File Name   : Dio_Int.h

Description : This is the Dio private header.

Version     : 1.00

Date        : 27 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#ifndef DIO_INT_H_
#define DIO_INT_H_

/*------------------------------------------------------------- Import Module Include Section -------------------------------------------------------------*/
#include "Dio_Ext.h"
#include "driverlib.h"
#include "device.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Configurable Global Macros -----------------------------------------------------------*/
#define IoHwDio_LOW   0U
#define IoHwDio_HIGH  1U
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/
/* Type definition for DIO channel identifier  */
typedef uint16_t Dio_ChannelType_U16;

/* Type definition for DIO signal level (HIGH or LOW) */
typedef uint16_t Dio_LevelType_U16;
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/

/* Reads the level of a specified DIO channel */
Dio_LevelType_U16 Dio_ReadChannel(Dio_ChannelType_U16 ChannelId);

/* To write the Level to Digital ChannelId */
void Dio_WriteChannel(Dio_ChannelType_U16 ChannelId, Dio_LevelType_U16 Level);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#endif