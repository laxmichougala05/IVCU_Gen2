/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Decode_rx.c

Description: This is the Can message decoding source file

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section ----------------------------------------------------*/
#include "CAN_Decode_rx.h"
#include <stdint.h>
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

// Auto-generated CAN_Decode.c -- DO NOT EDIT
// Physical values stored directly (factor and offset applied)

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void decode_BMS_Message1(const uint8_t *data, BMS_Message1_t *out)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : decode_BMS_Message1

Description     : Decodes the received BMS message.

In Parameter    : data, out

Out Parameter   : out

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if (!data || !out) return;

    /* NOTE: decoder will access bytes 0..6 in 'data'. Ensure caller provides at least 7 bytes. */

    /* BMS_ActualVoltage: Intel start=0, len=10, factor=0.1, offset=0.0 (bytes 0..1) */
    uint64_t temp_BMS_ActualVoltage = 0ULL;
    temp_BMS_ActualVoltage |= ((uint64_t)data[0] << 0);
    temp_BMS_ActualVoltage |= ((uint64_t)data[1] << 8);
    uint64_t raw_BMS_ActualVoltage = (temp_BMS_ActualVoltage & 0x3FFULL);
    out->BMS_ActualVoltage = (float)((float)raw_BMS_ActualVoltage * 0.1f + 0.0f);

    /* BMS_ActualCurrent: Intel start=10, len=9, factor=1.0, offset=-256.0 (bytes 1..2) */
    uint64_t temp_BMS_ActualCurrent = 0ULL;
    temp_BMS_ActualCurrent |= ((uint64_t)data[1] << 0);
    temp_BMS_ActualCurrent |= ((uint64_t)data[2] << 8);
    temp_BMS_ActualCurrent >>= 2;
    uint64_t raw_BMS_ActualCurrent = (temp_BMS_ActualCurrent & 0x1FFULL);
    out->BMS_ActualCurrent = (int16_t)((int64_t)raw_BMS_ActualCurrent * 1L + (-256L));

    /* BMS_StateOfChargeSOC: Intel start=19, len=8, factor=0.5, offset=0.0 (bytes 2..3) */
    uint64_t temp_BMS_StateOfChargeSOC = 0ULL;
    temp_BMS_StateOfChargeSOC |= ((uint64_t)data[2] << 0);
    temp_BMS_StateOfChargeSOC |= ((uint64_t)data[3] << 8);
    temp_BMS_StateOfChargeSOC >>= 3;
    uint64_t raw_BMS_StateOfChargeSOC = (temp_BMS_StateOfChargeSOC & 0xFFULL);
    out->BMS_StateOfChargeSOC = (float)((float)raw_BMS_StateOfChargeSOC * 0.5f + 0.0f);

    /* BMS_ActualTemperature: Intel start=27, len=8, factor=1.0, offset=0.0 (bytes 3..4) */
    uint64_t temp_BMS_ActualTemperature = 0ULL;
    temp_BMS_ActualTemperature |= ((uint64_t)data[3] << 0);
    temp_BMS_ActualTemperature |= ((uint64_t)data[4] << 8);
    temp_BMS_ActualTemperature >>= 3;
    uint64_t raw_BMS_ActualTemperature = (temp_BMS_ActualTemperature & 0xFFULL);
    int64_t sval_BMS_ActualTemperature = (raw_BMS_ActualTemperature & 0x80ULL) ?
        (int64_t)raw_BMS_ActualTemperature - 0x100LL : (int64_t)raw_BMS_ActualTemperature;
    out->BMS_ActualTemperature = (int16_t)sval_BMS_ActualTemperature;

    /* BMS_CurrentMinLimit: Intel start=35, len=9, factor=1.0, offset=-256.0 (bytes 4..5) */
    uint64_t temp_BMS_CurrentMinLimit = 0ULL;
    temp_BMS_CurrentMinLimit |= ((uint64_t)data[4] << 0);
    temp_BMS_CurrentMinLimit |= ((uint64_t)data[5] << 8);
    temp_BMS_CurrentMinLimit >>= 3;
    uint64_t raw_BMS_CurrentMinLimit = (temp_BMS_CurrentMinLimit & 0x1FFULL);
    out->BMS_CurrentMinLimit = (int16_t)((int64_t)raw_BMS_CurrentMinLimit * 1L + (-256L));

    /* BMS_CurrentMaxLimit: Intel start=44, len=9, factor=1.0, offset=-256.0 (bytes 5..6) */
    uint64_t temp_BMS_CurrentMaxLimit = 0ULL;
    temp_BMS_CurrentMaxLimit |= ((uint64_t)data[5] << 0);
    temp_BMS_CurrentMaxLimit |= ((uint64_t)data[6] << 8);
    temp_BMS_CurrentMaxLimit >>= 4;
    uint64_t raw_BMS_CurrentMaxLimit = (temp_BMS_CurrentMaxLimit & 0x1FFULL);
    out->BMS_CurrentMaxLimit = (int16_t)((int64_t)raw_BMS_CurrentMaxLimit * 1L + (-256L));

    /* BMS_SystemState: Intel start=53, len=1, factor=1.0, offset=0.0 (bytes 6..6) */
    uint64_t temp_BMS_SystemState = 0ULL;
    temp_BMS_SystemState |= ((uint64_t)data[6] << 0);
    temp_BMS_SystemState >>= 5;
    uint64_t raw_BMS_SystemState = (temp_BMS_SystemState & 0x1ULL);
    out->BMS_SystemState = (uint8_t)raw_BMS_SystemState;

}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void decode_MCU_Message1(const uint8_t *data, MCU_Message1_t *out)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : decode_MCU_Message1

Description     : Decodes the received MCU message.

In Parameter    : data, out

Out Parameter   : out

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if (!data || !out) return;

    /* NOTE: decoder will access bytes 0..6 in 'data'. Ensure caller provides at least 7 bytes. */

    /* MCU_ActualSystemState: Intel start=0, len=3, factor=1.0, offset=0.0 (bytes 0..0) */
    uint64_t temp_MCU_ActualSystemState = 0ULL;
    temp_MCU_ActualSystemState |= ((uint64_t)data[0] << 0);
    uint64_t raw_MCU_ActualSystemState = (temp_MCU_ActualSystemState & 0x7ULL);
    out->MCU_ActualSystemState = (uint8_t)raw_MCU_ActualSystemState;

    /* MCU_ActualTorque: Intel start=3, len=10, factor=0.1, offset=-51.2 (bytes 0..1) */
    uint64_t temp_MCU_ActualTorque = 0ULL;
    temp_MCU_ActualTorque |= ((uint64_t)data[0] << 0);
    temp_MCU_ActualTorque |= ((uint64_t)data[1] << 8);
    temp_MCU_ActualTorque >>= 3;
    uint64_t raw_MCU_ActualTorque = (temp_MCU_ActualTorque & 0x3FFULL);
    out->MCU_ActualTorque = (float)((float)raw_MCU_ActualTorque * 0.1f + -51.2f);

    /* MCU_ActualOperationMode: Intel start=13, len=3, factor=1.0, offset=0.0 (bytes 1..1) */
    uint64_t temp_MCU_ActualOperationMode = 0ULL;
    temp_MCU_ActualOperationMode |= ((uint64_t)data[1] << 0);
    temp_MCU_ActualOperationMode >>= 5;
    uint64_t raw_MCU_ActualOperationMode = (temp_MCU_ActualOperationMode & 0x7ULL);
    out->MCU_ActualOperationMode = (uint8_t)raw_MCU_ActualOperationMode;

    /* MCU_ActualSpeed: Intel start=16, len=12, factor=6.0, offset=-2048.0 (bytes 2..3) */
    uint64_t temp_MCU_ActualSpeed = 0ULL;
    temp_MCU_ActualSpeed |= ((uint64_t)data[2] << 0);
    temp_MCU_ActualSpeed |= ((uint64_t)data[3] << 8);
    uint64_t raw_MCU_ActualSpeed = (temp_MCU_ActualSpeed & 0xFFFULL);
    out->MCU_ActualSpeed = (int16_t)((int64_t)raw_MCU_ActualSpeed * 6L + (-2048L));

    /* MCU_ActualVoltage: Intel start=28, len=10, factor=0.1, offset=0.0 (bytes 3..4) */
    uint64_t temp_MCU_ActualVoltage = 0ULL;
    temp_MCU_ActualVoltage |= ((uint64_t)data[3] << 0);
    temp_MCU_ActualVoltage |= ((uint64_t)data[4] << 8);
    temp_MCU_ActualVoltage >>= 4;
    uint64_t raw_MCU_ActualVoltage = (temp_MCU_ActualVoltage & 0x3FFULL);
    out->MCU_ActualVoltage = (float)((float)raw_MCU_ActualVoltage * 0.1f + 0.0f);

    /* MCU_ActualCurrent: Intel start=38, len=9, factor=1.0, offset=-256.0 (bytes 4..5) */
    uint64_t temp_MCU_ActualCurrent = 0ULL;
    temp_MCU_ActualCurrent |= ((uint64_t)data[4] << 0);
    temp_MCU_ActualCurrent |= ((uint64_t)data[5] << 8);
    temp_MCU_ActualCurrent >>= 6;
    uint64_t raw_MCU_ActualCurrent = (temp_MCU_ActualCurrent & 0x1FFULL);
    out->MCU_ActualCurrent = (int16_t)((int64_t)raw_MCU_ActualCurrent * 1L + (-256L));

    /* MCU_DeratingState: Intel start=47, len=3, factor=1.0, offset=0.0 (bytes 5..6) */
    uint64_t temp_MCU_DeratingState = 0ULL;
    temp_MCU_DeratingState |= ((uint64_t)data[5] << 0);
    temp_MCU_DeratingState |= ((uint64_t)data[6] << 8);
    temp_MCU_DeratingState >>= 7;
    uint64_t raw_MCU_DeratingState = (temp_MCU_DeratingState & 0x7ULL);
    out->MCU_DeratingState = (uint8_t)raw_MCU_DeratingState;

}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
