#include "CAN_Decode_tx.h"

uint16_t loopcount=0;

void encode_VCU_Message1(uint8_t *data, const VCU_Message1_t *in)
{
    int i=0;
    for( i=0;i<8;i++) data[i]=0;

    double tmp_VCU_ActualOperationMode = (in->VCU_ActualOperationMode - (0.0)) / 1.0;
    int32_t raw_signed_VCU_ActualOperationMode = (tmp_VCU_ActualOperationMode >= 0) ? (int32_t)(tmp_VCU_ActualOperationMode + 0.5) : (int32_t)(tmp_VCU_ActualOperationMode - 0.5);
    if (raw_signed_VCU_ActualOperationMode < 0) raw_signed_VCU_ActualOperationMode = 0;
    if (raw_signed_VCU_ActualOperationMode > 7) raw_signed_VCU_ActualOperationMode = 7;
    uint32_t raw_VCU_ActualOperationMode = raw_signed_VCU_ActualOperationMode;

    if (raw_VCU_ActualOperationMode & (1 << 0)) data[0] |= (1 << 0);
    if (raw_VCU_ActualOperationMode & (1 << 1)) data[0] |= (1 << 1);
    if (raw_VCU_ActualOperationMode & (1 << 2)) data[0] |= (1 << 2);

    double tmp_VCU_IgnitionStatus = (in->VCU_IgnitionStatus - (0.0)) / 1.0;
    int32_t raw_signed_VCU_IgnitionStatus = (tmp_VCU_IgnitionStatus >= 0) ? (int32_t)(tmp_VCU_IgnitionStatus + 0.5) : (int32_t)(tmp_VCU_IgnitionStatus - 0.5);
    if (raw_signed_VCU_IgnitionStatus < 0) raw_signed_VCU_IgnitionStatus = 0;
    if (raw_signed_VCU_IgnitionStatus > 3) raw_signed_VCU_IgnitionStatus = 3;
    uint32_t raw_VCU_IgnitionStatus = raw_signed_VCU_IgnitionStatus;

    if (raw_VCU_IgnitionStatus & (1 << 0)) data[0] |= (1 << 3);
    if (raw_VCU_IgnitionStatus & (1 << 1)) data[0] |= (1 << 4);

    // ✅ FIXED HERE (offset = 0)
    double tmp_VCU_TorqueRequest = (in->VCU_TorqueRequest - (0.0)) / 0.1;
    int32_t raw_signed_VCU_TorqueRequest = (tmp_VCU_TorqueRequest >= 0) ? (int32_t)(tmp_VCU_TorqueRequest + 0.5) : (int32_t)(tmp_VCU_TorqueRequest - 0.5);
    if (raw_signed_VCU_TorqueRequest < 0) raw_signed_VCU_TorqueRequest = 0;
    if (raw_signed_VCU_TorqueRequest > 1023) raw_signed_VCU_TorqueRequest = 1023;
    uint32_t raw_VCU_TorqueRequest = raw_signed_VCU_TorqueRequest;

    if (raw_VCU_TorqueRequest & (1 << 0)) data[0] |= (1 << 5);
    if (raw_VCU_TorqueRequest & (1 << 1)) data[0] |= (1 << 6);
    if (raw_VCU_TorqueRequest & (1 << 2)) data[0] |= (1 << 7);
    if (raw_VCU_TorqueRequest & (1 << 3)) data[1] |= (1 << 0);
    if (raw_VCU_TorqueRequest & (1 << 4)) data[1] |= (1 << 1);
    if (raw_VCU_TorqueRequest & (1 << 5)) data[1] |= (1 << 2);
    if (raw_VCU_TorqueRequest & (1 << 6)) data[1] |= (1 << 3);
    if (raw_VCU_TorqueRequest & (1 << 7)) data[1] |= (1 << 4);
    if (raw_VCU_TorqueRequest & (1 << 8)) data[1] |= (1 << 5);
    if (raw_VCU_TorqueRequest & (1 << 9)) data[1] |= (1 << 6);

    // ✅ FIXED HERE
    double tmp_VCU_TorqueMinLimit = (in->VCU_TorqueMinLimit - (0.0)) / 0.1;
    int32_t raw_signed_VCU_TorqueMinLimit = (tmp_VCU_TorqueMinLimit >= 0) ? (int32_t)(tmp_VCU_TorqueMinLimit + 0.5) : (int32_t)(tmp_VCU_TorqueMinLimit - 0.5);
    if (raw_signed_VCU_TorqueMinLimit < 0) raw_signed_VCU_TorqueMinLimit = 0;
    if (raw_signed_VCU_TorqueMinLimit > 1023) raw_signed_VCU_TorqueMinLimit = 1023;
    uint32_t raw_VCU_TorqueMinLimit = raw_signed_VCU_TorqueMinLimit;

    if (raw_VCU_TorqueMinLimit & (1 << 0)) data[1] |= (1 << 7);
    if (raw_VCU_TorqueMinLimit & (1 << 1)) data[2] |= (1 << 0);
    if (raw_VCU_TorqueMinLimit & (1 << 2)) data[2] |= (1 << 1);
    if (raw_VCU_TorqueMinLimit & (1 << 3)) data[2] |= (1 << 2);
    if (raw_VCU_TorqueMinLimit & (1 << 4)) data[2] |= (1 << 3);
    if (raw_VCU_TorqueMinLimit & (1 << 5)) data[2] |= (1 << 4);
    if (raw_VCU_TorqueMinLimit & (1 << 6)) data[2] |= (1 << 5);
    if (raw_VCU_TorqueMinLimit & (1 << 7)) data[2] |= (1 << 6);
    if (raw_VCU_TorqueMinLimit & (1 << 8)) data[2] |= (1 << 7);
    if (raw_VCU_TorqueMinLimit & (1 << 9)) data[3] |= (1 << 0);

    // ✅ FIXED HERE
    double tmp_VCU_TorqueMaxLimit = (in->VCU_TorqueMaxLimit - (0.0)) / 0.1;
    int32_t raw_signed_VCU_TorqueMaxLimit = (tmp_VCU_TorqueMaxLimit >= 0) ? (int32_t)(tmp_VCU_TorqueMaxLimit + 0.5) : (int32_t)(tmp_VCU_TorqueMaxLimit - 0.5);
    if (raw_signed_VCU_TorqueMaxLimit < 0) raw_signed_VCU_TorqueMaxLimit = 0;
    if (raw_signed_VCU_TorqueMaxLimit > 1023) raw_signed_VCU_TorqueMaxLimit = 1023;
    uint32_t raw_VCU_TorqueMaxLimit = raw_signed_VCU_TorqueMaxLimit;

    if (raw_VCU_TorqueMaxLimit & (1 << 0)) data[3] |= (1 << 1);
    if (raw_VCU_TorqueMaxLimit & (1 << 1)) data[3] |= (1 << 2);
    if (raw_VCU_TorqueMaxLimit & (1 << 2)) data[3] |= (1 << 3);
    if (raw_VCU_TorqueMaxLimit & (1 << 3)) data[3] |= (1 << 4);
    if (raw_VCU_TorqueMaxLimit & (1 << 4)) data[3] |= (1 << 5);
    if (raw_VCU_TorqueMaxLimit & (1 << 5)) data[3] |= (1 << 6);
    if (raw_VCU_TorqueMaxLimit & (1 << 6)) data[3] |= (1 << 7);
    if (raw_VCU_TorqueMaxLimit & (1 << 7)) data[4] |= (1 << 0);
    if (raw_VCU_TorqueMaxLimit & (1 << 8)) data[4] |= (1 << 1);
    if (raw_VCU_TorqueMaxLimit & (1 << 9)) data[4] |= (1 << 2);

    double tmp_VCU_ActualSystemState = (in->VCU_ActualSystemState - (0.0)) / 1.0;
    int32_t raw_signed_VCU_ActualSystemState = (tmp_VCU_ActualSystemState >= 0) ? (int32_t)(tmp_VCU_ActualSystemState + 0.5) : (int32_t)(tmp_VCU_ActualSystemState - 0.5);
    if (raw_signed_VCU_ActualSystemState < 0) raw_signed_VCU_ActualSystemState = 0;
    if (raw_signed_VCU_ActualSystemState > 7) raw_signed_VCU_ActualSystemState = 7;
    uint32_t raw_VCU_ActualSystemState = raw_signed_VCU_ActualSystemState;

    if (raw_VCU_ActualSystemState & (1 << 0)) data[4] |= (1 << 3);
    if (raw_VCU_ActualSystemState & (1 << 1)) data[4] |= (1 << 4);
    if (raw_VCU_ActualSystemState & (1 << 2)) data[4] |= (1 << 5);

    double tmp_VCU_HillHoldRequest = (in->VCU_HillHoldRequest - (0.0)) / 1.0;
    int32_t raw_signed_VCU_HillHoldRequest = (tmp_VCU_HillHoldRequest >= 0) ? (int32_t)(tmp_VCU_HillHoldRequest + 0.5) : (int32_t)(tmp_VCU_HillHoldRequest - 0.5);
    if (raw_signed_VCU_HillHoldRequest < 0) raw_signed_VCU_HillHoldRequest = 0;
    if (raw_signed_VCU_HillHoldRequest > 1) raw_signed_VCU_HillHoldRequest = 1;
    uint32_t raw_VCU_HillHoldRequest = raw_signed_VCU_HillHoldRequest;

    if (raw_VCU_HillHoldRequest & (1 << 0)) data[4] |= (1 << 6);
}
void encode_VCU_Message2(uint8_t *data, const VCU_Message2_t *in)
{
    int i=0;
    for( i=0;i<8;i++) data[i]=0;

    double tmp_VCU_VoltageMinLimit = (in->VCU_VoltageMinLimit - (0.0)) / 0.1;
    int32_t raw_signed_VCU_VoltageMinLimit = (tmp_VCU_VoltageMinLimit >= 0) ? (int32_t)(tmp_VCU_VoltageMinLimit + 0.5) : (int32_t)(tmp_VCU_VoltageMinLimit - 0.5);
    if (raw_signed_VCU_VoltageMinLimit < 0) raw_signed_VCU_VoltageMinLimit = 0;
    if (raw_signed_VCU_VoltageMinLimit > 1023) raw_signed_VCU_VoltageMinLimit = 1023;
    uint32_t raw_VCU_VoltageMinLimit = raw_signed_VCU_VoltageMinLimit;

    if (raw_VCU_VoltageMinLimit & (1 << 0))
        data[0] |= (1 << 0);

    if (raw_VCU_VoltageMinLimit & (1 << 1))
        data[0] |= (1 << 1);

    if (raw_VCU_VoltageMinLimit & (1 << 2))
        data[0] |= (1 << 2);

    if (raw_VCU_VoltageMinLimit & (1 << 3))
        data[0] |= (1 << 3);

    if (raw_VCU_VoltageMinLimit & (1 << 4))
        data[0] |= (1 << 4);

    if (raw_VCU_VoltageMinLimit & (1 << 5))
        data[0] |= (1 << 5);

    if (raw_VCU_VoltageMinLimit & (1 << 6))
        data[0] |= (1 << 6);

    if (raw_VCU_VoltageMinLimit & (1 << 7))
        data[0] |= (1 << 7);

    if (raw_VCU_VoltageMinLimit & (1 << 8))
        data[1] |= (1 << 0);

    if (raw_VCU_VoltageMinLimit & (1 << 9))
        data[1] |= (1 << 1);

    double tmp_VCU_VoltageMaxLimit = (in->VCU_VoltageMaxLimit - (0.0)) / 0.1;
    int32_t raw_signed_VCU_VoltageMaxLimit = (tmp_VCU_VoltageMaxLimit >= 0) ? (int32_t)(tmp_VCU_VoltageMaxLimit + 0.5) : (int32_t)(tmp_VCU_VoltageMaxLimit - 0.5);
    if (raw_signed_VCU_VoltageMaxLimit < 0) raw_signed_VCU_VoltageMaxLimit = 0;
    if (raw_signed_VCU_VoltageMaxLimit > 1023) raw_signed_VCU_VoltageMaxLimit = 1023;
    uint32_t raw_VCU_VoltageMaxLimit = raw_signed_VCU_VoltageMaxLimit;

    if (raw_VCU_VoltageMaxLimit & (1 << 0))
        data[1] |= (1 << 2);

    if (raw_VCU_VoltageMaxLimit & (1 << 1))
        data[1] |= (1 << 3);

    if (raw_VCU_VoltageMaxLimit & (1 << 2))
        data[1] |= (1 << 4);

    if (raw_VCU_VoltageMaxLimit & (1 << 3))
        data[1] |= (1 << 5);

    if (raw_VCU_VoltageMaxLimit & (1 << 4))
        data[1] |= (1 << 6);

    if (raw_VCU_VoltageMaxLimit & (1 << 5))
        data[1] |= (1 << 7);

    if (raw_VCU_VoltageMaxLimit & (1 << 6))
        data[2] |= (1 << 0);

    if (raw_VCU_VoltageMaxLimit & (1 << 7))
        data[2] |= (1 << 1);

    if (raw_VCU_VoltageMaxLimit & (1 << 8))
        data[2] |= (1 << 2);

    if (raw_VCU_VoltageMaxLimit & (1 << 9))
        data[2] |= (1 << 3);

    double tmp_VCU_CurrentMinLimit = (in->VCU_CurrentMinLimit - (-256.0)) / 1.0;
    int32_t raw_signed_VCU_CurrentMinLimit = (tmp_VCU_CurrentMinLimit >= 0) ? (int32_t)(tmp_VCU_CurrentMinLimit + 0.5) : (int32_t)(tmp_VCU_CurrentMinLimit - 0.5);
    if (raw_signed_VCU_CurrentMinLimit < 0) raw_signed_VCU_CurrentMinLimit = 0;
    if (raw_signed_VCU_CurrentMinLimit > 511) raw_signed_VCU_CurrentMinLimit = 511;
    uint32_t raw_VCU_CurrentMinLimit = raw_signed_VCU_CurrentMinLimit;

    if (raw_VCU_CurrentMinLimit & (1 << 0))
        data[2] |= (1 << 4);

    if (raw_VCU_CurrentMinLimit & (1 << 1))
        data[2] |= (1 << 5);

    if (raw_VCU_CurrentMinLimit & (1 << 2))
        data[2] |= (1 << 6);

    if (raw_VCU_CurrentMinLimit & (1 << 3))
        data[2] |= (1 << 7);

    if (raw_VCU_CurrentMinLimit & (1 << 4))
        data[3] |= (1 << 0);

    if (raw_VCU_CurrentMinLimit & (1 << 5))
        data[3] |= (1 << 1);

    if (raw_VCU_CurrentMinLimit & (1 << 6))
        data[3] |= (1 << 2);

    if (raw_VCU_CurrentMinLimit & (1 << 7))
        data[3] |= (1 << 3);

    if (raw_VCU_CurrentMinLimit & (1 << 8))
        data[3] |= (1 << 4);

    double tmp_VCU_CurrentMaxLimit = (in->VCU_CurrentMaxLimit - (-256.0)) / 1.0;
    int32_t raw_signed_VCU_CurrentMaxLimit = (tmp_VCU_CurrentMaxLimit >= 0) ? (int32_t)(tmp_VCU_CurrentMaxLimit + 0.5) : (int32_t)(tmp_VCU_CurrentMaxLimit - 0.5);
    if (raw_signed_VCU_CurrentMaxLimit < 0) raw_signed_VCU_CurrentMaxLimit = 0;
    if (raw_signed_VCU_CurrentMaxLimit > 511) raw_signed_VCU_CurrentMaxLimit = 511;
    uint32_t raw_VCU_CurrentMaxLimit = raw_signed_VCU_CurrentMaxLimit;

    if (raw_VCU_CurrentMaxLimit & (1 << 0))
        data[3] |= (1 << 5);

    if (raw_VCU_CurrentMaxLimit & (1 << 1))
        data[3] |= (1 << 6);

    if (raw_VCU_CurrentMaxLimit & (1 << 2))
        data[3] |= (1 << 7);

    if (raw_VCU_CurrentMaxLimit & (1 << 3))
        data[4] |= (1 << 0);

    if (raw_VCU_CurrentMaxLimit & (1 << 4))
        data[4] |= (1 << 1);

    if (raw_VCU_CurrentMaxLimit & (1 << 5))
        data[4] |= (1 << 2);

    if (raw_VCU_CurrentMaxLimit & (1 << 6))
        data[4] |= (1 << 3);

    if (raw_VCU_CurrentMaxLimit & (1 << 7))
        data[4] |= (1 << 4);

    if (raw_VCU_CurrentMaxLimit & (1 << 8))
        data[4] |= (1 << 5);

}

