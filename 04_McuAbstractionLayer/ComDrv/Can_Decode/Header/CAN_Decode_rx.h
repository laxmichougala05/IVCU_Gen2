#ifndef CAN_DECODE_H
#define CAN_DECODE_H
#include "driverlib.h"
#include "device.h"
#include "inc/stw_types.h"
#include "inc/stw_dataTypes.h"
#include <string.h>
#include <stdint.h>

#define CAN_ID_BMS_Message1 0x100
#define CAN_ID_MCU_Message1 0x103

typedef struct
{
    float   BMS_ActualVoltage;      // 0.1 scaling
    int16_t BMS_ActualCurrent;      // offset -256
    float   BMS_StateOfChargeSOC;   // 0.5 scaling
    int8_t  BMS_ActualTemperature;  // signed
    int16_t BMS_CurrentMinLimit;
    int16_t BMS_CurrentMaxLimit;
    uint8_t BMS_SystemState;
} BMS_Message1_t;


typedef struct
{
    uint8_t  MCU_ActualSystemState;
    uint16_t MCU_ActualTorque;       // raw
    uint8_t  MCU_ActualOperationMode;
    uint16_t MCU_ActualSpeed;        // raw
    uint16_t MCU_ActualVoltage;      // raw
    uint16_t MCU_ActualCurrent;
    uint8_t  MCU_DeratingState;
} MCU_Message1_t;


void decode_BMS_Message1(const uint8_t *data, BMS_Message1_t *out);
void decode_MCU_Message1(const uint8_t *data, MCU_Message1_t *out);
void sum(const uint8_t *data, MCU_Message1_t *out);

#endif