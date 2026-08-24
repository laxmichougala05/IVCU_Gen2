/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Decode_rx.h

Description: This is the Can message decoding header file 

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "CAN_Encode_tx.h"
#include <string.h>
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// Auto-generated CAN_Encode.c -- TX side -- DO NOT EDIT
// Physical value -> clamp -> raw -> bit-packed CAN bytes

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint8_t encode_VCU_Message1(uint8_t *data, const VCU_Message1_t *in)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : encode_VCU_Message1

Description     : Encodes the VCU Message1 for CAN transmission.

In Parameter    : data, in

Out Parameter   : data

Return          : Data Length Code (DLC)
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if (!data || !in) return 0;
    memset(data, 0, 8);

    /* VCU_ActualOperationMode: start=0, len=3, factor=1.0, offset=0.0 */
    double phys_VCU_ActualOperationMode = (double)in->VCU_ActualOperationMode;
    if (phys_VCU_ActualOperationMode < 0.0) phys_VCU_ActualOperationMode = 0.0;
    if (phys_VCU_ActualOperationMode > 7.0) phys_VCU_ActualOperationMode = 7.0;
    double tmp_VCU_ActualOperationMode = (phys_VCU_ActualOperationMode - (0.0)) / (1.0);
    int64_t raw_signed_VCU_ActualOperationMode = (tmp_VCU_ActualOperationMode >= 0) ? (int64_t)(tmp_VCU_ActualOperationMode + 0.5) : (int64_t)(tmp_VCU_ActualOperationMode - 0.5);
    if (raw_signed_VCU_ActualOperationMode < 0) raw_signed_VCU_ActualOperationMode = 0;
    if (raw_signed_VCU_ActualOperationMode > 7) raw_signed_VCU_ActualOperationMode = 7;
    uint32_t raw_VCU_ActualOperationMode = (uint32_t)raw_signed_VCU_ActualOperationMode;
    if (raw_VCU_ActualOperationMode & (1u << 0)) data[0] |= (1u << 0); else data[0] &= (uint8_t)~(1u << 0);
    if (raw_VCU_ActualOperationMode & (1u << 1)) data[0] |= (1u << 1); else data[0] &= (uint8_t)~(1u << 1);
    if (raw_VCU_ActualOperationMode & (1u << 2)) data[0] |= (1u << 2); else data[0] &= (uint8_t)~(1u << 2);

    /* VCU_IgnitionStatus: start=3, len=2, factor=1.0, offset=0.0 */
    double phys_VCU_IgnitionStatus = (double)in->VCU_IgnitionStatus;
    if (phys_VCU_IgnitionStatus < 0.0) phys_VCU_IgnitionStatus = 0.0;
    if (phys_VCU_IgnitionStatus > 3.0) phys_VCU_IgnitionStatus = 3.0;
    double tmp_VCU_IgnitionStatus = (phys_VCU_IgnitionStatus - (0.0)) / (1.0);
    int64_t raw_signed_VCU_IgnitionStatus = (tmp_VCU_IgnitionStatus >= 0) ? (int64_t)(tmp_VCU_IgnitionStatus + 0.5) : (int64_t)(tmp_VCU_IgnitionStatus - 0.5);
    if (raw_signed_VCU_IgnitionStatus < 0) raw_signed_VCU_IgnitionStatus = 0;
    if (raw_signed_VCU_IgnitionStatus > 3) raw_signed_VCU_IgnitionStatus = 3;
    uint32_t raw_VCU_IgnitionStatus = (uint32_t)raw_signed_VCU_IgnitionStatus;
    if (raw_VCU_IgnitionStatus & (1u << 0)) data[0] |= (1u << 3); else data[0] &= (uint8_t)~(1u << 3);
    if (raw_VCU_IgnitionStatus & (1u << 1)) data[0] |= (1u << 4); else data[0] &= (uint8_t)~(1u << 4);

    /* VCU_TorqueRequest: start=5, len=10, factor=0.1, offset=-51.2 */
    double phys_VCU_TorqueRequest = (double)in->VCU_TorqueRequest;
    if (phys_VCU_TorqueRequest < -51.2) phys_VCU_TorqueRequest = -51.2;
    if (phys_VCU_TorqueRequest > 51.1) phys_VCU_TorqueRequest = 51.1;
    double tmp_VCU_TorqueRequest = (phys_VCU_TorqueRequest - (-51.2)) / (0.1);
    int64_t raw_signed_VCU_TorqueRequest = (tmp_VCU_TorqueRequest >= 0) ? (int64_t)(tmp_VCU_TorqueRequest + 0.5) : (int64_t)(tmp_VCU_TorqueRequest - 0.5);
    if (raw_signed_VCU_TorqueRequest < 0) raw_signed_VCU_TorqueRequest = 0;
    if (raw_signed_VCU_TorqueRequest > 1023) raw_signed_VCU_TorqueRequest = 1023;
    uint32_t raw_VCU_TorqueRequest = (uint32_t)raw_signed_VCU_TorqueRequest;
    if (raw_VCU_TorqueRequest & (1u << 0)) data[0] |= (1u << 5); else data[0] &= (uint8_t)~(1u << 5);
    if (raw_VCU_TorqueRequest & (1u << 1)) data[0] |= (1u << 6); else data[0] &= (uint8_t)~(1u << 6);
    if (raw_VCU_TorqueRequest & (1u << 2)) data[0] |= (1u << 7); else data[0] &= (uint8_t)~(1u << 7);
    if (raw_VCU_TorqueRequest & (1u << 3)) data[1] |= (1u << 0); else data[1] &= (uint8_t)~(1u << 0);
    if (raw_VCU_TorqueRequest & (1u << 4)) data[1] |= (1u << 1); else data[1] &= (uint8_t)~(1u << 1);
    if (raw_VCU_TorqueRequest & (1u << 5)) data[1] |= (1u << 2); else data[1] &= (uint8_t)~(1u << 2);
    if (raw_VCU_TorqueRequest & (1u << 6)) data[1] |= (1u << 3); else data[1] &= (uint8_t)~(1u << 3);
    if (raw_VCU_TorqueRequest & (1u << 7)) data[1] |= (1u << 4); else data[1] &= (uint8_t)~(1u << 4);
    if (raw_VCU_TorqueRequest & (1u << 8)) data[1] |= (1u << 5); else data[1] &= (uint8_t)~(1u << 5);
    if (raw_VCU_TorqueRequest & (1u << 9)) data[1] |= (1u << 6); else data[1] &= (uint8_t)~(1u << 6);

    /* VCU_TorqueMinLimit: start=15, len=10, factor=0.1, offset=-51.2 */
    double phys_VCU_TorqueMinLimit = (double)in->VCU_TorqueMinLimit;
    if (phys_VCU_TorqueMinLimit < -51.2) phys_VCU_TorqueMinLimit = -51.2;
    if (phys_VCU_TorqueMinLimit > 51.1) phys_VCU_TorqueMinLimit = 51.1;
    double tmp_VCU_TorqueMinLimit = (phys_VCU_TorqueMinLimit - (-51.2)) / (0.1);
    int64_t raw_signed_VCU_TorqueMinLimit = (tmp_VCU_TorqueMinLimit >= 0) ? (int64_t)(tmp_VCU_TorqueMinLimit + 0.5) : (int64_t)(tmp_VCU_TorqueMinLimit - 0.5);
    if (raw_signed_VCU_TorqueMinLimit < 0) raw_signed_VCU_TorqueMinLimit = 0;
    if (raw_signed_VCU_TorqueMinLimit > 1023) raw_signed_VCU_TorqueMinLimit = 1023;
    uint32_t raw_VCU_TorqueMinLimit = (uint32_t)raw_signed_VCU_TorqueMinLimit;
    if (raw_VCU_TorqueMinLimit & (1u << 0)) data[1] |= (1u << 7); else data[1] &= (uint8_t)~(1u << 7);
    if (raw_VCU_TorqueMinLimit & (1u << 1)) data[2] |= (1u << 0); else data[2] &= (uint8_t)~(1u << 0);
    if (raw_VCU_TorqueMinLimit & (1u << 2)) data[2] |= (1u << 1); else data[2] &= (uint8_t)~(1u << 1);
    if (raw_VCU_TorqueMinLimit & (1u << 3)) data[2] |= (1u << 2); else data[2] &= (uint8_t)~(1u << 2);
    if (raw_VCU_TorqueMinLimit & (1u << 4)) data[2] |= (1u << 3); else data[2] &= (uint8_t)~(1u << 3);
    if (raw_VCU_TorqueMinLimit & (1u << 5)) data[2] |= (1u << 4); else data[2] &= (uint8_t)~(1u << 4);
    if (raw_VCU_TorqueMinLimit & (1u << 6)) data[2] |= (1u << 5); else data[2] &= (uint8_t)~(1u << 5);
    if (raw_VCU_TorqueMinLimit & (1u << 7)) data[2] |= (1u << 6); else data[2] &= (uint8_t)~(1u << 6);
    if (raw_VCU_TorqueMinLimit & (1u << 8)) data[2] |= (1u << 7); else data[2] &= (uint8_t)~(1u << 7);
    if (raw_VCU_TorqueMinLimit & (1u << 9)) data[3] |= (1u << 0); else data[3] &= (uint8_t)~(1u << 0);

    /* VCU_TorqueMaxLimit: start=25, len=10, factor=0.1, offset=-51.2 */
    double phys_VCU_TorqueMaxLimit = (double)in->VCU_TorqueMaxLimit;
    if (phys_VCU_TorqueMaxLimit < -51.2) phys_VCU_TorqueMaxLimit = -51.2;
    if (phys_VCU_TorqueMaxLimit > 51.1) phys_VCU_TorqueMaxLimit = 51.1;
    double tmp_VCU_TorqueMaxLimit = (phys_VCU_TorqueMaxLimit - (-51.2)) / (0.1);
    int64_t raw_signed_VCU_TorqueMaxLimit = (tmp_VCU_TorqueMaxLimit >= 0) ? (int64_t)(tmp_VCU_TorqueMaxLimit + 0.5) : (int64_t)(tmp_VCU_TorqueMaxLimit - 0.5);
    if (raw_signed_VCU_TorqueMaxLimit < 0) raw_signed_VCU_TorqueMaxLimit = 0;
    if (raw_signed_VCU_TorqueMaxLimit > 1023) raw_signed_VCU_TorqueMaxLimit = 1023;
    uint32_t raw_VCU_TorqueMaxLimit = (uint32_t)raw_signed_VCU_TorqueMaxLimit;
    if (raw_VCU_TorqueMaxLimit & (1u << 0)) data[3] |= (1u << 1); else data[3] &= (uint8_t)~(1u << 1);
    if (raw_VCU_TorqueMaxLimit & (1u << 1)) data[3] |= (1u << 2); else data[3] &= (uint8_t)~(1u << 2);
    if (raw_VCU_TorqueMaxLimit & (1u << 2)) data[3] |= (1u << 3); else data[3] &= (uint8_t)~(1u << 3);
    if (raw_VCU_TorqueMaxLimit & (1u << 3)) data[3] |= (1u << 4); else data[3] &= (uint8_t)~(1u << 4);
    if (raw_VCU_TorqueMaxLimit & (1u << 4)) data[3] |= (1u << 5); else data[3] &= (uint8_t)~(1u << 5);
    if (raw_VCU_TorqueMaxLimit & (1u << 5)) data[3] |= (1u << 6); else data[3] &= (uint8_t)~(1u << 6);
    if (raw_VCU_TorqueMaxLimit & (1u << 6)) data[3] |= (1u << 7); else data[3] &= (uint8_t)~(1u << 7);
    if (raw_VCU_TorqueMaxLimit & (1u << 7)) data[4] |= (1u << 0); else data[4] &= (uint8_t)~(1u << 0);
    if (raw_VCU_TorqueMaxLimit & (1u << 8)) data[4] |= (1u << 1); else data[4] &= (uint8_t)~(1u << 1);
    if (raw_VCU_TorqueMaxLimit & (1u << 9)) data[4] |= (1u << 2); else data[4] &= (uint8_t)~(1u << 2);

    /* VCU_ActualSystemState: start=35, len=3, factor=1.0, offset=0.0 */
    double phys_VCU_ActualSystemState = (double)in->VCU_ActualSystemState;
    if (phys_VCU_ActualSystemState < 0.0) phys_VCU_ActualSystemState = 0.0;
    if (phys_VCU_ActualSystemState > 7.0) phys_VCU_ActualSystemState = 7.0;
    double tmp_VCU_ActualSystemState = (phys_VCU_ActualSystemState - (0.0)) / (1.0);
    int64_t raw_signed_VCU_ActualSystemState = (tmp_VCU_ActualSystemState >= 0) ? (int64_t)(tmp_VCU_ActualSystemState + 0.5) : (int64_t)(tmp_VCU_ActualSystemState - 0.5);
    if (raw_signed_VCU_ActualSystemState < 0) raw_signed_VCU_ActualSystemState = 0;
    if (raw_signed_VCU_ActualSystemState > 7) raw_signed_VCU_ActualSystemState = 7;
    uint32_t raw_VCU_ActualSystemState = (uint32_t)raw_signed_VCU_ActualSystemState;
    if (raw_VCU_ActualSystemState & (1u << 0)) data[4] |= (1u << 3); else data[4] &= (uint8_t)~(1u << 3);
    if (raw_VCU_ActualSystemState & (1u << 1)) data[4] |= (1u << 4); else data[4] &= (uint8_t)~(1u << 4);
    if (raw_VCU_ActualSystemState & (1u << 2)) data[4] |= (1u << 5); else data[4] &= (uint8_t)~(1u << 5);

    /* VCU_HillHoldRequest: start=38, len=1, factor=1.0, offset=0.0 */
    double phys_VCU_HillHoldRequest = (double)in->VCU_HillHoldRequest;
    if (phys_VCU_HillHoldRequest < 0.0) phys_VCU_HillHoldRequest = 0.0;
    if (phys_VCU_HillHoldRequest > 1.0) phys_VCU_HillHoldRequest = 1.0;
    double tmp_VCU_HillHoldRequest = (phys_VCU_HillHoldRequest - (0.0)) / (1.0);
    int64_t raw_signed_VCU_HillHoldRequest = (tmp_VCU_HillHoldRequest >= 0) ? (int64_t)(tmp_VCU_HillHoldRequest + 0.5) : (int64_t)(tmp_VCU_HillHoldRequest - 0.5);
    if (raw_signed_VCU_HillHoldRequest < 0) raw_signed_VCU_HillHoldRequest = 0;
    if (raw_signed_VCU_HillHoldRequest > 1) raw_signed_VCU_HillHoldRequest = 1;
    uint32_t raw_VCU_HillHoldRequest = (uint32_t)raw_signed_VCU_HillHoldRequest;
    if (raw_VCU_HillHoldRequest & (1u << 0)) data[4] |= (1u << 6); else data[4] &= (uint8_t)~(1u << 6);

    return 5; /* DLC */
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint8_t encode_VCU_Message2(uint8_t *data, const VCU_Message2_t *in)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : encode_VCU_Message2

Description     : Encodes the VCU Message2 for CAN transmission.

In Parameter    : data, in

Out Parameter   : data

Return          : Data Length Code (DLC)
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if (!data || !in) return 0;
    memset(data, 0, 8);

    /* VCU_VoltageMinLimit: start=0, len=10, factor=0.1, offset=0.0 */
    double phys_VCU_VoltageMinLimit = (double)in->VCU_VoltageMinLimit;
    if (phys_VCU_VoltageMinLimit < 0.0) phys_VCU_VoltageMinLimit = 0.0;
    if (phys_VCU_VoltageMinLimit > 80.0) phys_VCU_VoltageMinLimit = 80.0;
    double tmp_VCU_VoltageMinLimit = (phys_VCU_VoltageMinLimit - (0.0)) / (0.1);
    int64_t raw_signed_VCU_VoltageMinLimit = (tmp_VCU_VoltageMinLimit >= 0) ? (int64_t)(tmp_VCU_VoltageMinLimit + 0.5) : (int64_t)(tmp_VCU_VoltageMinLimit - 0.5);
    if (raw_signed_VCU_VoltageMinLimit < 0) raw_signed_VCU_VoltageMinLimit = 0;
    if (raw_signed_VCU_VoltageMinLimit > 1023) raw_signed_VCU_VoltageMinLimit = 1023;
    uint32_t raw_VCU_VoltageMinLimit = (uint32_t)raw_signed_VCU_VoltageMinLimit;
    if (raw_VCU_VoltageMinLimit & (1u << 0)) data[0] |= (1u << 0); else data[0] &= (uint8_t)~(1u << 0);
    if (raw_VCU_VoltageMinLimit & (1u << 1)) data[0] |= (1u << 1); else data[0] &= (uint8_t)~(1u << 1);
    if (raw_VCU_VoltageMinLimit & (1u << 2)) data[0] |= (1u << 2); else data[0] &= (uint8_t)~(1u << 2);
    if (raw_VCU_VoltageMinLimit & (1u << 3)) data[0] |= (1u << 3); else data[0] &= (uint8_t)~(1u << 3);
    if (raw_VCU_VoltageMinLimit & (1u << 4)) data[0] |= (1u << 4); else data[0] &= (uint8_t)~(1u << 4);
    if (raw_VCU_VoltageMinLimit & (1u << 5)) data[0] |= (1u << 5); else data[0] &= (uint8_t)~(1u << 5);
    if (raw_VCU_VoltageMinLimit & (1u << 6)) data[0] |= (1u << 6); else data[0] &= (uint8_t)~(1u << 6);
    if (raw_VCU_VoltageMinLimit & (1u << 7)) data[0] |= (1u << 7); else data[0] &= (uint8_t)~(1u << 7);
    if (raw_VCU_VoltageMinLimit & (1u << 8)) data[1] |= (1u << 0); else data[1] &= (uint8_t)~(1u << 0);
    if (raw_VCU_VoltageMinLimit & (1u << 9)) data[1] |= (1u << 1); else data[1] &= (uint8_t)~(1u << 1);

    /* VCU_VoltageMaxLimit: start=10, len=10, factor=0.1, offset=0.0 */
    double phys_VCU_VoltageMaxLimit = (double)in->VCU_VoltageMaxLimit;
    if (phys_VCU_VoltageMaxLimit < 0.0) phys_VCU_VoltageMaxLimit = 0.0;
    if (phys_VCU_VoltageMaxLimit > 80.0) phys_VCU_VoltageMaxLimit = 80.0;
    double tmp_VCU_VoltageMaxLimit = (phys_VCU_VoltageMaxLimit - (0.0)) / (0.1);
    int64_t raw_signed_VCU_VoltageMaxLimit = (tmp_VCU_VoltageMaxLimit >= 0) ? (int64_t)(tmp_VCU_VoltageMaxLimit + 0.5) : (int64_t)(tmp_VCU_VoltageMaxLimit - 0.5);
    if (raw_signed_VCU_VoltageMaxLimit < 0) raw_signed_VCU_VoltageMaxLimit = 0;
    if (raw_signed_VCU_VoltageMaxLimit > 1023) raw_signed_VCU_VoltageMaxLimit = 1023;
    uint32_t raw_VCU_VoltageMaxLimit = (uint32_t)raw_signed_VCU_VoltageMaxLimit;
    if (raw_VCU_VoltageMaxLimit & (1u << 0)) data[1] |= (1u << 2); else data[1] &= (uint8_t)~(1u << 2);
    if (raw_VCU_VoltageMaxLimit & (1u << 1)) data[1] |= (1u << 3); else data[1] &= (uint8_t)~(1u << 3);
    if (raw_VCU_VoltageMaxLimit & (1u << 2)) data[1] |= (1u << 4); else data[1] &= (uint8_t)~(1u << 4);
    if (raw_VCU_VoltageMaxLimit & (1u << 3)) data[1] |= (1u << 5); else data[1] &= (uint8_t)~(1u << 5);
    if (raw_VCU_VoltageMaxLimit & (1u << 4)) data[1] |= (1u << 6); else data[1] &= (uint8_t)~(1u << 6);
    if (raw_VCU_VoltageMaxLimit & (1u << 5)) data[1] |= (1u << 7); else data[1] &= (uint8_t)~(1u << 7);
    if (raw_VCU_VoltageMaxLimit & (1u << 6)) data[2] |= (1u << 0); else data[2] &= (uint8_t)~(1u << 0);
    if (raw_VCU_VoltageMaxLimit & (1u << 7)) data[2] |= (1u << 1); else data[2] &= (uint8_t)~(1u << 1);
    if (raw_VCU_VoltageMaxLimit & (1u << 8)) data[2] |= (1u << 2); else data[2] &= (uint8_t)~(1u << 2);
    if (raw_VCU_VoltageMaxLimit & (1u << 9)) data[2] |= (1u << 3); else data[2] &= (uint8_t)~(1u << 3);

    /* VCU_CurrentMinLimit: start=20, len=9, factor=1.0, offset=-256.0 */
    double phys_VCU_CurrentMinLimit = (double)in->VCU_CurrentMinLimit;
    if (phys_VCU_CurrentMinLimit < -256.0) phys_VCU_CurrentMinLimit = -256.0;
    if (phys_VCU_CurrentMinLimit > 255.0) phys_VCU_CurrentMinLimit = 255.0;
    double tmp_VCU_CurrentMinLimit = (phys_VCU_CurrentMinLimit - (-256.0)) / (1.0);
    int64_t raw_signed_VCU_CurrentMinLimit = (tmp_VCU_CurrentMinLimit >= 0) ? (int64_t)(tmp_VCU_CurrentMinLimit + 0.5) : (int64_t)(tmp_VCU_CurrentMinLimit - 0.5);
    if (raw_signed_VCU_CurrentMinLimit < 0) raw_signed_VCU_CurrentMinLimit = 0;
    if (raw_signed_VCU_CurrentMinLimit > 511) raw_signed_VCU_CurrentMinLimit = 511;
    uint32_t raw_VCU_CurrentMinLimit = (uint32_t)raw_signed_VCU_CurrentMinLimit;
    if (raw_VCU_CurrentMinLimit & (1u << 0)) data[2] |= (1u << 4); else data[2] &= (uint8_t)~(1u << 4);
    if (raw_VCU_CurrentMinLimit & (1u << 1)) data[2] |= (1u << 5); else data[2] &= (uint8_t)~(1u << 5);
    if (raw_VCU_CurrentMinLimit & (1u << 2)) data[2] |= (1u << 6); else data[2] &= (uint8_t)~(1u << 6);
    if (raw_VCU_CurrentMinLimit & (1u << 3)) data[2] |= (1u << 7); else data[2] &= (uint8_t)~(1u << 7);
    if (raw_VCU_CurrentMinLimit & (1u << 4)) data[3] |= (1u << 0); else data[3] &= (uint8_t)~(1u << 0);
    if (raw_VCU_CurrentMinLimit & (1u << 5)) data[3] |= (1u << 1); else data[3] &= (uint8_t)~(1u << 1);
    if (raw_VCU_CurrentMinLimit & (1u << 6)) data[3] |= (1u << 2); else data[3] &= (uint8_t)~(1u << 2);
    if (raw_VCU_CurrentMinLimit & (1u << 7)) data[3] |= (1u << 3); else data[3] &= (uint8_t)~(1u << 3);
    if (raw_VCU_CurrentMinLimit & (1u << 8)) data[3] |= (1u << 4); else data[3] &= (uint8_t)~(1u << 4);

    /* VCU_CurrentMaxLimit: start=29, len=9, factor=1.0, offset=-256.0 */
    double phys_VCU_CurrentMaxLimit = (double)in->VCU_CurrentMaxLimit;
    if (phys_VCU_CurrentMaxLimit < -256.0) phys_VCU_CurrentMaxLimit = -256.0;
    if (phys_VCU_CurrentMaxLimit > 255.0) phys_VCU_CurrentMaxLimit = 255.0;
    double tmp_VCU_CurrentMaxLimit = (phys_VCU_CurrentMaxLimit - (-256.0)) / (1.0);
    int64_t raw_signed_VCU_CurrentMaxLimit = (tmp_VCU_CurrentMaxLimit >= 0) ? (int64_t)(tmp_VCU_CurrentMaxLimit + 0.5) : (int64_t)(tmp_VCU_CurrentMaxLimit - 0.5);
    if (raw_signed_VCU_CurrentMaxLimit < 0) raw_signed_VCU_CurrentMaxLimit = 0;
    if (raw_signed_VCU_CurrentMaxLimit > 511) raw_signed_VCU_CurrentMaxLimit = 511;
    uint32_t raw_VCU_CurrentMaxLimit = (uint32_t)raw_signed_VCU_CurrentMaxLimit;
    if (raw_VCU_CurrentMaxLimit & (1u << 0)) data[3] |= (1u << 5); else data[3] &= (uint8_t)~(1u << 5);
    if (raw_VCU_CurrentMaxLimit & (1u << 1)) data[3] |= (1u << 6); else data[3] &= (uint8_t)~(1u << 6);
    if (raw_VCU_CurrentMaxLimit & (1u << 2)) data[3] |= (1u << 7); else data[3] &= (uint8_t)~(1u << 7);
    if (raw_VCU_CurrentMaxLimit & (1u << 3)) data[4] |= (1u << 0); else data[4] &= (uint8_t)~(1u << 0);
    if (raw_VCU_CurrentMaxLimit & (1u << 4)) data[4] |= (1u << 1); else data[4] &= (uint8_t)~(1u << 1);
    if (raw_VCU_CurrentMaxLimit & (1u << 5)) data[4] |= (1u << 2); else data[4] &= (uint8_t)~(1u << 2);
    if (raw_VCU_CurrentMaxLimit & (1u << 6)) data[4] |= (1u << 3); else data[4] &= (uint8_t)~(1u << 3);
    if (raw_VCU_CurrentMaxLimit & (1u << 7)) data[4] |= (1u << 4); else data[4] &= (uint8_t)~(1u << 4);
    if (raw_VCU_CurrentMaxLimit & (1u << 8)) data[4] |= (1u << 5); else data[4] &= (uint8_t)~(1u << 5);

    return 5; /* DLC */
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

