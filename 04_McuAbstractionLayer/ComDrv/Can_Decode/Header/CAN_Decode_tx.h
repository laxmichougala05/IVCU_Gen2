#ifndef CAN_DECODE_TX_H
#define CAN_DECODE_TX_H

#include <stdint.h>
#include "driverlib.h"
#include "device.h"
#include "inc/stw_types.h"
#include "inc/stw_dataTypes.h"
#include <string.h>

#define CAN_ID_VCU_Message1 0x101
#define CAN_ID_VCU_Message2 0x102

typedef struct
{
    uint8_t VCU_ActualOperationMode; // [-]
    uint8_t VCU_IgnitionStatus; // [-]
    uint16_t VCU_TorqueRequest; // [Nm]
    uint16_t VCU_TorqueMinLimit; // [Nm]
    uint16_t VCU_TorqueMaxLimit; // [Nm]
    uint8_t VCU_ActualSystemState; // [-]
    uint8_t VCU_HillHoldRequest; // [-]
} VCU_Message1_t;

typedef struct
{
    uint16_t VCU_VoltageMinLimit; // [V]
    uint16_t VCU_VoltageMaxLimit; // [V]
    uint16_t VCU_CurrentMinLimit; // [A]
    uint16_t VCU_CurrentMaxLimit; // [A]
} VCU_Message2_t;

void decode_VCU_Message1(const uint8_t *data, VCU_Message1_t *out);
void decode_VCU_Message2(const uint8_t *data, VCU_Message2_t *out);
#endif
