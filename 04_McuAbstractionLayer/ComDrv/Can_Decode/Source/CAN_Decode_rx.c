#include "CAN_Decode_rx.h"
uint64_t temp;
void decode_BMS_Message1(const uint8_t *data, BMS_Message1_t *out)
{
    

    // BMS_ActualVoltage (0|10) factor=0.1 offset=0
    temp = ((uint64_t)data[0]) | ((uint64_t)data[1] << 8);
    temp &= 0x3FF;
    out->BMS_ActualVoltage = temp * 0.1;

    // BMS_ActualCurrent (10|9) factor=1 offset=-256
    temp = ((uint64_t)data[1]) | ((uint64_t)data[2] << 8);
    temp >>= 2;
    temp &= 0x1FF;
    out->BMS_ActualCurrent = (temp == 0) ? 0 : (temp - 256);

    // BMS_StateOfChargeSOC (19|8) factor=0.5
    temp = ((uint64_t)data[2]) | ((uint64_t)data[3] << 8);
    temp >>= 3;
    temp &= 0xFF;
    out->BMS_StateOfChargeSOC = temp * 0.5;

    // BMS_ActualTemperature (27|8) SIGNED
    temp = ((uint64_t)data[3]) | ((uint64_t)data[4] << 8);
    temp >>= 3;
    temp &= 0xFF;
    if (temp & 0x80) temp |= ~0xFF;  // sign extend
    out->BMS_ActualTemperature = (int8_t)temp;

    // BMS_CurrentMinLimit (35|9) offset=-256
    temp = ((uint64_t)data[4]) | ((uint64_t)data[5] << 8);
    temp >>= 3;
    temp &= 0x1FF;
    out->BMS_CurrentMinLimit = (temp == 0) ? 0 : (temp - 256);

    // BMS_CurrentMaxLimit (44|9) offset=-256
    temp = ((uint64_t)data[5]) | ((uint64_t)data[6] << 8);
    temp >>= 4;
    temp &= 0x1FF;
    out->BMS_CurrentMaxLimit = (temp == 0) ? 0 : (temp - 256);

    // BMS_SystemState (53|1)
    out->BMS_SystemState = (data[6] >> 5) & 0x1;
}


// void decode_MCU_Message1(const uint8_t *data, MCU_Message1_t *out)
// {
//     uint64_t temp;

//     // MCU_ActualSystemState (0|3)
//     out->MCU_ActualSystemState = (data[0] >> 0) & 0x7;

//     // MCU_ActualTorque (3|10) factor=0.1 offset=-512
// uint16_t rawTorque = 0,i=0;

// for ( i = 0; i < 10; i++)
// {
//     int bitIndex = 3 + i;
//     int byteIndex = bitIndex / 8;
//     int bitPos = bitIndex % 8;

//     if (data[byteIndex] & (1 << bitPos))
//         rawTorque |= (1 << i);
// }

// out->MCU_ActualTorque = (rawTorque * 0.1f) - 512.0f;



//     // MCU_ActualOperationMode (13|3)
//     out->MCU_ActualOperationMode = (data[1] >> 5) & 0x7;

//     // MCU_ActualSpeed (16|12) factor=6 offset=-2048
//     temp = ((uint64_t)data[2]) | ((uint64_t)data[3] << 8);
//     temp &= 0xFFF;
//     out->MCU_ActualSpeed = (temp * 6.0f) - 2048.0f;

//     // MCU_ActualVoltage (28|10) factor=0.1
//     temp = ((int64_t)data[3]) | ((int64_t)data[4] << 8);
//     temp >>= 4;
//     temp &= 0x3FF;
//     out->MCU_ActualVoltage = temp * 0.1f;

//     // MCU_ActualCurrent (38|9) offset=-256
//     temp = ((uint64_t)data[4]) | ((uint64_t)data[5] << 8);
//     temp >>= 6;
//     temp &= 0x1FF;
//     int16_t signedRaw = (int16_t)temp;
//     out->MCU_ActualCurrent = signedRaw - 256;

//     // ✅ FIXED: MCU_DeratingState (47|3) spans byte 5 & 6
//     temp = ((uint64_t)data[5]) | ((uint64_t)data[6] << 8);
//     temp >>= 7;
//     temp &= 0x7;
//     out->MCU_DeratingState = (uint8_t)temp;
// }
void decode_MCU_Message1(const uint8_t *data, MCU_Message1_t *out)
{
    uint32_t raw,i=0;

    // -------------------------------
    // MCU_ActualSystemState (0|3)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 3; i++)
    {
        int bitIndex = 0 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_ActualSystemState = raw;

    // -------------------------------
    // MCU_ActualTorque (3|10)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 10; i++)
    {
        int bitIndex = 3 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }

    // 🔥 FIXED scaling (important)
    out->MCU_ActualTorque = ((int32_t)raw - 512) * 0.1f;

    // -------------------------------
    // MCU_ActualOperationMode (13|3)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 3; i++)
    {
        int bitIndex = 13 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_ActualOperationMode = raw;

    // -------------------------------
    // MCU_ActualSpeed (16|12)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 12; i++)
    {
        int bitIndex = 16 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_ActualSpeed = (raw * 6.0f) - 2048.0f;

    // -------------------------------
    // MCU_ActualVoltage (28|10)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 10; i++)
    {
        int bitIndex = 28 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_ActualVoltage = raw * 0.1f;

    // -------------------------------
    // MCU_ActualCurrent (38|9)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 9; i++)
    {
        int bitIndex = 38 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_ActualCurrent = (int32_t)raw - 256;

    // -------------------------------
    // MCU_DeratingState (47|3)
    // -------------------------------
    raw = 0;
    for ( i = 0; i < 3; i++)
    {
        int bitIndex = 47 + i;
        int byteIndex = bitIndex / 8;
        int bitPos = bitIndex % 8;

        if (data[byteIndex] & (1 << bitPos))
            raw |= (1 << i);
    }
    out->MCU_DeratingState = raw;
}
uint64_t checksum=0;
void sum(const uint8_t *data, MCU_Message1_t *out)
{
    checksum=0;
    uint16_t i=0;
    for(i=0;i<5;i++)
    {
        
        checksum = data[i] + checksum;
    }    
}