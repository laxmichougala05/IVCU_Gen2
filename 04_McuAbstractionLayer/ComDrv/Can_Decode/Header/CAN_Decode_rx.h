/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Decode_rx.h

Description: This is the Can message decoding header file 

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_DECODE_RX_H
#define CAN_DECODE_RX_H

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "driverlib.h"
#include "device.h"
#include "inc/stw_types.h"
#include "inc/stw_dataTypes.h"
#include <string.h>
#include <stdint.h>
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/
#define CAN_ID_BMS_Message1 256
#define CAN_ID_MCU_Message1 259
#define CAN_ID_VCU_Message1 257
#define CAN_ID_VCU_Message2 258
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------Global typedefs--------------------------------------------------------------------*/
typedef struct 
{
    float BMS_ActualVoltage; // [V]
    int16_t BMS_ActualCurrent; // [A]
    float BMS_StateOfChargeSOC; // [%]
    int16_t BMS_ActualTemperature; // [°C]
    int16_t BMS_CurrentMinLimit; // [A]
    int16_t BMS_CurrentMaxLimit; // [A]
    uint8_t BMS_SystemState; // [-]
} BMS_Message1_t;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------Global typedefs------------------------------------------------------------------------*/
typedef struct 
{
    uint8_t MCU_ActualSystemState; // [         -]
    float MCU_ActualTorque; // [Nm]
    uint8_t MCU_ActualOperationMode; // [         -]
    int16_t MCU_ActualSpeed; // [rpm]
    float MCU_ActualVoltage; // [V]
    int16_t MCU_ActualCurrent; // [A]
    uint8_t MCU_DeratingState; // [         -]
} MCU_Message1_t;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/

/* Decode Functions */
void decode_BMS_Message1(const uint8_t *data, BMS_Message1_t *out);
void decode_MCU_Message1(const uint8_t *data, MCU_Message1_t *out);
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif // CAN_DECODE_H
