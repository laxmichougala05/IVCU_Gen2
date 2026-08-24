/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Encode_tx.h

Description: This is the Can message encoding header file 

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_ENCODE_RX_H
#define CAN_ENCODE_RX_H


/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include <stdint.h>
#include "driverlib.h"
#include "device.h"
#include "inc/stw_types.h"
#include "inc/stw_dataTypes.h"
#include <string.h>
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

// Auto-generated CAN_Encode.h -- TX side
// Fill in PHYSICAL values; encode_*() converts to raw CAN bytes.
// raw = clamp( round((physical - offset) / resolution), raw_min, raw_max )

/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/
#define CAN_ID_VCU_Message1 257
#define CAN_ID_VCU_Message2 258
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------Global typedefs--------------------------------------------------------------------*/
typedef struct 
{
    int8_t VCU_ActualOperationMode; // [         -] physical range: 0.0 .. 7.0
    int8_t VCU_IgnitionStatus; // [         -] physical range: 0.0 .. 3.0
    float VCU_TorqueRequest; // [Nm] physical range: -51.2 .. 51.1
    float VCU_TorqueMinLimit; // [Nm] physical range: -51.2 .. 51.1
    float VCU_TorqueMaxLimit; // [Nm] physical range: -51.2 .. 51.1
    int8_t VCU_ActualSystemState; // [         -] physical range: 0.0 .. 7.0
    int8_t VCU_HillHoldRequest; // [         -] physical range: 0.0 .. 1.0
} VCU_Message1_t;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------Global typedefs--------------------------------------------------------------------*/

typedef struct 
{
    float VCU_VoltageMinLimit; // [V] physical range: 0.0 .. 80.0
    float VCU_VoltageMaxLimit; // [V] physical range: 0.0 .. 80.0
    int16_t VCU_CurrentMinLimit; // [A] physical range: -256.0 .. 255.0
    int16_t VCU_CurrentMaxLimit; // [A] physical range: -256.0 .. 255.0
} VCU_Message2_t;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/

/* Encoding Functions */
uint8_t encode_VCU_Message1(uint8_t *data, const VCU_Message1_t *in);
uint8_t encode_VCU_Message2(uint8_t *data, const VCU_Message2_t *in);
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif // CAN_ENCODE_H
