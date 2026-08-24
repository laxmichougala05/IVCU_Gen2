#ifndef PMIC_INT_H
#define PMIC_INT_H

#include <stdint.h>
#include "Pmic_Ext.h"

/**********************************************************************************************************************
 * Dummy Data
 *
 * Description :
 *     Dummy data transmitted during SPI read operations when only the
 *     register contents are required from the PMIC.
 *********************************************************************************************************************/
#define PMIC_DUMMY_DATA_DOUT_U32    (0U)


extern volatile uint32_t spi_intflag;

/**********************************************************************************************************************
 * SPI Access Type
 *
 * Description :
 *     Selects the SPI transaction type.
 *
 *     ePmic_Write : Write one byte to the selected PMIC register.
 *     ePmic_Read  : Read one byte from the selected PMIC register.
 *********************************************************************************************************************/
typedef enum
{
    ePmic_Write = 0U,      /* SPI Write Operation */
    ePmic_Read  = 1U       /* SPI Read Operation  */

} Pmic_AccessType;

/**********************************************************************************************************************
 * CFG Register Unlock Keys
 *
 * Description :
 *     These two keys shall be written sequentially to the
 *     CFG_REG_UNLOCK_SEQ register before modifying any
 *     configuration registers protected by the CFG lock.
 *********************************************************************************************************************/
typedef enum
{
    ePmic_CfgUnlockKey1 = 0x98U,      /* First Configuration Unlock Key  */
    ePmic_CfgUnlockKey2 = 0xB8U       /* Second Configuration Unlock Key */

} Pmic_CfgUnlockKeyType;

/**********************************************************************************************************************
 * CFG Register Lock Key
 *
 * Description :
 *     Writing this value locks all protected configuration
 *     registers again.
 *********************************************************************************************************************/
typedef enum
{
    ePmic_CfgLockKey = 0x00U          /* Configuration Register Lock Key */

} Pmic_CfgLockKeyType;

/**********************************************************************************************************************
 * CNT Register Unlock Keys
 *
 * Description :
 *     These keys unlock the control registers protected by
 *     the CNT register lock mechanism.
 *********************************************************************************************************************/
typedef enum
{
    ePmic_CntUnlockKey1 = 0x13U,      /* First Control Unlock Key  */
    ePmic_CntUnlockKey2 = 0x7DU       /* Second Control Unlock Key */

} Pmic_CntUnlockKeyType;

/**********************************************************************************************************************
 * CNT Register Lock Key
 *
 * Description :
 *     Locks the control registers after configuration is completed.
 *********************************************************************************************************************/
typedef enum
{
    ePmic_CntLockKey = 0x00U          /* Control Register Lock Key */

} Pmic_CntLockKeyType;

/**********************************************************************************************************************
 * PMIC Register Address Definitions
 *
 * Description :
 *     Register offsets used for SPI communication with the PMIC.
 *********************************************************************************************************************/
typedef enum
{
    /******************************************************************
     * Register Unlock Sequence
     ******************************************************************/
    ePmic_CfgRegUnlockSeq = 0x03U,    /* Configuration Register Unlock Sequence */
    ePmic_CntRegUnlockSeq = 0x04U,    /* Control Register Unlock Sequence */

    /******************************************************************
     * Window Watchdog Registers
     ******************************************************************/
    ePmic_WdCfgReg = 0x3CU,           /* Watchdog Configuration Register */

    /******************************************************************
     * LDO Registers
     ******************************************************************/
    ePmic_Ldo1CfgReg = 0x1EU,         /* LDO1 Configuration Register */
    ePmic_Ldo2CfgReg = 0x1FU,         /* LDO2 Configuration Register */
    ePmic_Ldo3CfgReg = 0x20U,         /* LDO3 Configuration Register */
    ePmic_Ldo4CfgReg = 0x21U,         /* LDO4 Configuration Register */
    ePmic_LdoCtrlReg = 0x26U,         /* LDO Control Register */

    /******************************************************************
     * ESM (Error Signal Monitor)
     ******************************************************************/
    ePmic_EsmCtrlReg    = 0x47U,      /* ESM Control Register */
    ePmic_EsmCfg1Reg    = 0x48U,      /* ESM Configuration Register 1 */
    ePmic_EsmCfg2Reg    = 0x49U,      /* ESM Configuration Register 2 */
    ePmic_EsmErrStatReg = 0x51U,      /* ESM Error Status Register */

    /******************************************************************
     * Safety Configuration
     ******************************************************************/
    ePmic_SafetyCfgReg = 0x07U,       /* Safety Configuration Register */

    /******************************************************************
     * PMIC State Registers
     ******************************************************************/
    ePmic_StateCtrlReg = 0x16U,       /* State Control Register */
    ePmic_StateStatReg = 0x17U,       /* State Status Register */

    /******************************************************************
     * Wake-Up Registers
     ******************************************************************/
    ePmic_WakeCfgReg  = 0x12U,        /* Wake Configuration Register */
    ePmic_WakeStatReg = 0x13U         /* Wake Status Register */

} Pmic_RegisterAddressType;

// typedef enum
// {
//     PMIC_STATE_OFF       = 0,
//     PMIC_STATE_STANDBY   = 1,
//     PMIC_STATE_ACTIVE    = 2,
//     PMIC_STATE_DIAGNOSTIC= 3,
//     PMIC_STATE_SAFE      = 4,
//     PMIC_STATE_RESET     = 5

// }PMIC_DeviceStateType;


/**********************************************************************************************************************
 * Watchdog Return to Long Window
 *
 * Description :
 *     Controls whether the watchdog returns to the long window after
 *     a successful watchdog service.
 *
 * Register :
 *     WD_CFG Register
 * Field :
 *     WD_RETURN_LONGWIN (Bit 0)
 *********************************************************************************************************************/
typedef enum
{
    ePmic_WatchdogNormalOperation   = 0U,   /* Normal watchdog operation */
    ePmic_WatchdogReturnLongWindow  = 1U    /* Return to long window after successful trigger */

} Pmic_ReturnLongWindowType;

/**********************************************************************************************************************
 * Watchdog Time Base Configuration
 *
 * Description :
 *     Selects the watchdog timing base used for watchdog windows.
 *
 * Register :
 *     WD_CFG Register
 * Field :
 *     WD_TIME_CFG (Bits 7:6)
 *********************************************************************************************************************/
typedef enum
{
    ePmic_WatchdogTimeBase01375us = 0U,     /* 0.1375 ms */
    ePmic_WatchdogTimeBase0275us  = 1U,     /* 0.2750 ms */
    ePmic_WatchdogTimeBase055us   = 2U,     /* 0.5500 ms */
    ePmic_WatchdogTimeBase11us    = 3U      /* 1.1000 ms */

} Pmic_WatchdogTimeCfgType;

/**********************************************************************************************************************
 * Watchdog Mode Configuration
 *
 * Description :
 *     Selects the watchdog operating mode.
 *
 * Register :
 *     WD_CFG Register
 * Field :
 *     WD_MODE (Bits 5:4)
 *********************************************************************************************************************/
typedef enum
{
    ePmic_WatchdogTriggerMode          = 0U,    /* Trigger Mode */
    ePmic_WatchdogSoftwareTriggerMode  = 1U,    /* Software Trigger Mode */
    ePmic_WatchdogQuestionAnswerMode   = 2U,    /* Question and Answer Mode */
    ePmic_WatchdogQASingleAnswerMode   = 3U     /* Single Answer Question & Answer Mode */

} Pmic_WatchdogModeType;

/**********************************************************************************************************************
 * Watchdog Enable Configuration
 *
 * Description :
 *     Enables or disables the Window Watchdog.
 *
 * Register :
 *     WD_CFG Register
 * Field :
 *     WD_EN (Bit 3)
 *********************************************************************************************************************/
typedef enum
{
    ePmic_WatchdogDisabled = 0U,      /* Watchdog Disabled */
    ePmic_WatchdogEnabled  = 1U       /* Watchdog Enabled */

} Pmic_WatchdogEnableType;

/**********************************************************************************************************************
 * Watchdog Power Hold Configuration
 *
 * Description :
 *     Controls whether the watchdog remains active during power hold.
 *
 * Register :
 *     WD_CFG Register
 * Field :
 *     WD_PWRHOLD (Bit 2)
 *********************************************************************************************************************/
typedef enum
{
    ePmic_WatchdogPowerHoldDisabled = 0U,   /* Power Hold Disabled */
    ePmic_WatchdogPowerHoldEnabled  = 1U    /* Power Hold Enabled */

} Pmic_WatchdogPowerHoldType;

/**********************************************************************************************************************
 * Watchdog Configuration Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the WD_CFG register.
 *********************************************************************************************************************/
typedef struct
{
    Pmic_ReturnLongWindowType      WdReturnLongWindow      : 1;    /* Bit 0 : Return to Long Window */
    uint32_t                       Reserved0               : 1;    /* Bit 1 : Reserved */
    Pmic_WatchdogPowerHoldType     WdPowerHold             : 1;    /* Bit 2 : Power Hold */
    Pmic_WatchdogEnableType        WdEnable                : 1;    /* Bit 3 : Watchdog Enable */
    Pmic_WatchdogModeType          WdMode                  : 2;    /* Bits 5:4 : Watchdog Mode */
    Pmic_WatchdogTimeCfgType       WdTimeConfiguration     : 2;    /* Bits 7:6 : Time Base */

} Pmic_WatchdogConfigBitsType;

/**********************************************************************************************************************
 * Watchdog Configuration Register
 *
 * Description :
 *     Union representation of the WD_CFG register.
 *     Allows complete register access or individual bit access.
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;                         /* Complete Register Access */

    Pmic_WatchdogConfigBitsType Bits;          /* Bit-field Access */

} Pmic_WatchdogConfigType;


/***********************************************************************************************************************
 * STATE_REQ Field Definitions (STATE_CTRL Register Bits [2:0])
 *
 * Description :
 *     These values are written to the STATE_REQ field of the STATE_CTRL
 *     register to request a PMIC state transition.
 **********************************************************************************************************************/
typedef enum
{
    ePmicStateReqNoChange       = 0x0U,   /* No State Change Request                    */
    ePmicStateReqSafeToActive   = 0x1U,   /* SAFE State --> ACTIVE State                */
    ePmicStateReqActiveToSafe   = 0x2U,   /* ACTIVE State --> SAFE State                */
    ePmicStateReqResetMcu       = 0x3U,   /* ACTIVE/SAFE State --> RESET_MCU State      */
    ePmicStateReqStandby        = 0x4U,   /* Request STANDBY (or OFF depending on STBY_EN) */
    ePmicStateReqOff            = 0x5U    /* Request OFF State                          */

} Pmic_StateRequestType;


/***********************************************************************************************************************
 * STATE_CTRL Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the STATE_CTRL register.
 **********************************************************************************************************************/
typedef struct
{
    Pmic_StateRequestType StateRequest : 3;    /* Bits [2:0] : State Request */
    uint32_t              Reserved    : 5;     /* Bits [7:3] : Reserved      */

} Pmic_StateCtrlBitsType;


/***********************************************************************************************************************
 * STATE_CTRL Register
 *
 * Description :
 *     Union representation of the STATE_CTRL register.
 *     Provides complete register access and individual bit access.
 **********************************************************************************************************************/
typedef union
{
    uint32_t Register;                     /* Complete Register Access */

    Pmic_StateCtrlBitsType Bits;           /* Bit-field Access */

} Pmic_StateCtrlType;


/***********************************************************************************************************************
 * STATE Field Definitions (STATE_STAT Register Bits [3:0])
 *
 * Description :
 *     Indicates the current operating state of the PMIC.
 **********************************************************************************************************************/
typedef enum
{
    ePmicStateOff0          = 0x0U,    /* OFF State                     */
    ePmicStateInit1         = 0x1U,    /* INIT Phase 1                  */
    ePmicStateInit2         = 0x2U,    /* INIT Phase 2                  */
    ePmicStateInit3         = 0x3U,    /* INIT Phase 3                  */
    ePmicStateInit4         = 0x4U,    /* INIT Phase 4                  */
    ePmicStatePowerUpSeq    = 0x5U,    /* Power-Up Sequence             */
    ePmicStateResetMcu      = 0x6U,    /* RESET_MCU State               */
    ePmicStateAutoBist      = 0x7U,    /* AUTO_BIST State               */
    ePmicStateActive        = 0x8U,    /* ACTIVE State                  */
    ePmicStateSafe          = 0x9U,    /* SAFE State                    */
    ePmicStateRuntimeBist   = 0xAU,    /* Run-Time BIST                 */
    ePmicStateOtpProgram    = 0xBU,    /* OTP Programming               */
    ePmicStatePowerDownSeq  = 0xCU,    /* Power-Down Sequence           */
    ePmicStateStandby       = 0xDU,    /* STANDBY State                 */
    ePmicStateOff1          = 0xEU     /* OFF State                     */

} Pmic_StateType;


/***********************************************************************************************************************
 * RESET_MCU Request Flag
 *
 * Description :
 *     Indicates whether RESET_MCU was requested using the STATE_REQ field.
 **********************************************************************************************************************/
typedef enum
{
    ePmicResetMcuNotRequested = 0U,     /* RESET_MCU not requested */
    ePmicResetMcuRequested    = 1U      /* RESET_MCU requested     */

} Pmic_ResetMcuRequestFlagType;


/***********************************************************************************************************************
 * Power-Down Delay Active Status
 *
 * Description :
 *     Indicates whether the PMIC power-down delay timer is currently active.
 **********************************************************************************************************************/
typedef enum
{
    ePmicPowerDownDelayInactive = 0U,    /* Normal Operation           */
    ePmicPowerDownDelayActive   = 1U     /* Power-Down Delay Active    */

} Pmic_PowerDownDelayActiveType;


/***********************************************************************************************************************
 * STATE_STAT Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the STATE_STAT register.
 **********************************************************************************************************************/
typedef struct
{
    Pmic_StateType                  State             : 4;   /* Bits [3:0] : Current PMIC State              */
    Pmic_PowerDownDelayActiveType   PowerDownDelay    : 1;   /* Bit 4      : Power-Down Delay Active         */
    Pmic_ResetMcuRequestFlagType    ResetMcuRequest   : 1;   /* Bit 5      : RESET_MCU Request Flag (R/W1C)  */
    uint32_t                        ResetMcuCounter   : 2;   /* Bits [7:6] : RESET_MCU Counter               */

} Pmic_StateStatusBitsType;


/***********************************************************************************************************************
 * STATE_STAT Register
 *
 * Description :
 *     Union representation of the STATE_STAT register.
 *     Allows access to the entire register or individual bit-fields.
 **********************************************************************************************************************/
typedef union
{
    uint32_t Register;                     /* Complete Register Access */

    Pmic_StateStatusBitsType Bits;         /* Bit-field Access */

} Pmic_StateStatusType;




// /*==================================================================================================
//  * PLDO1 Status Register Bitfields
//  *==================================================================================================*/
// typedef struct
// {
//     uint32 PLDO2_MODE            :1;
//     uint32 PLDO2_ILIM_LVL_CFG    :2;
//     uint32 PLDO2_LVL_CFG         :5;
//     uint32 RESERVED              :24;

// } Pmic_PLDO1StatusBitsType;

// /*==================================================================================================
//  * PLDO1 Status Register Union
//  *==================================================================================================*/
// typedef union
// {
//     uint32 U;
//     sint32 I;
//     Pmic_PLDO1StatusBitsType B;

// } Pmic_PLDO1Status;


// /*==================================================================================================
//  * PLDO2 Status Register Bitfields
//  *==================================================================================================*/
// typedef struct
// {
//     uint32 PLDO2_MODE                 :1;
//     uint32 PLDO2_ILIM_LVL_CFG         :2;
//     uint32 PLDO2_LVL_CFG              :5;
//     uint32 RESERVED                   :24;

// } Pmic_PLDO2ConfigBitsType;

// typedef union
// {
//     uint32 U;
//     sint32 I;
//     Pmic_PLDO2ConfigBitsType B;

// } Pmic_PLDO2Config;
/**********************************************************************************************************************
 * LDO1 Control Configuration
 *
 * Description :
 *     Selects the operating mode of LDO1.
 *
 * Register :
 *     LDO_CTRL Register
 * Field :
 *     LDO1_CTRL (Bits 1:0)
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdo1Disabled                  = 0U,    /* LDO1 Disabled */
    ePmicLdo1OperatingMode             = 1U,    /* Enabled in Operating Mode */
    ePmicLdo1OperatingStandbyMode      = 2U,    /* Enabled in Operating & Standby Modes */
    ePmicLdo1VoltageMonitorMode        = 3U     /* Voltage Monitor Mode */

} Pmic_Ldo1ControlType;


/**********************************************************************************************************************
 * LDO2 Control Configuration
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdo2Disabled                  = 0U,
    ePmicLdo2OperatingMode             = 1U,
    ePmicLdo2OperatingStandbyMode      = 2U,
    ePmicLdo2VoltageMonitorMode        = 3U

} Pmic_Ldo2ControlType;


/**********************************************************************************************************************
 * LDO3 Control Configuration
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdo3Disabled                  = 0U,
    ePmicLdo3OperatingMode             = 1U,
    ePmicLdo3OperatingStandbyMode      = 2U,
    ePmicLdo3VoltageMonitorMode        = 3U

} Pmic_Ldo3ControlType;


/**********************************************************************************************************************
 * LDO4 Control Configuration
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdo4Disabled                  = 0U,
    ePmicLdo4OperatingMode             = 1U,
    ePmicLdo4OperatingStandbyMode      = 2U,
    ePmicLdo4VoltageMonitorMode        = 3U

} Pmic_Ldo4ControlType;


/**********************************************************************************************************************
 * LDO Control Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the LDO_CTRL register.
 *********************************************************************************************************************/
typedef struct
{
    Pmic_Ldo1ControlType Ldo1Control : 2;      /* Bits [1:0] */
    Pmic_Ldo2ControlType Ldo2Control : 2;      /* Bits [3:2] */
    Pmic_Ldo3ControlType Ldo3Control : 2;      /* Bits [5:4] */
    Pmic_Ldo4ControlType Ldo4Control : 2;      /* Bits [7:6] */

} Pmic_LdoControlBitsType;


/**********************************************************************************************************************
 * LDO Control Register
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;                          /* Complete Register Access */

    Pmic_LdoControlBitsType Bits;               /* Bit-field Access */

} Pmic_LdoControlType;


/**********************************************************************************************************************
 * LDO Ramp Time Configuration
 *
 * Description :
 *     Ramp time configuration is common for all LDOs.
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdoRampShort = 0U,      /* Short Ramp Time */
    ePmicLdoRampLong  = 1U       /* Long Ramp Time */

} Pmic_LdoRampTimeType;


/**********************************************************************************************************************
 * LDO Current Limit Configuration
 *
 * Description :
 *     Current limit selection is identical for all LDO regulators.
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdoCurrentLimit0 = 0U,
    ePmicLdoCurrentLimit1 = 1U,
    ePmicLdoCurrentLimit2 = 2U,
    ePmicLdoCurrentLimit3 = 3U

} Pmic_LdoCurrentLimitType;


/**********************************************************************************************************************
 * LDO Output Voltage Configuration
 *
 * Description :
 *     Output voltage selection for LDO1/LDO2/LDO3/LDO4.
 *********************************************************************************************************************/
typedef enum
{
    ePmicLdoVoltage1V0          = 0x00U,
    ePmicLdoVoltage1V05         = 0x01U,
    ePmicLdoVoltage1V10         = 0x02U,
    ePmicLdoVoltage1V15         = 0x03U,
    ePmicLdoVoltage1V20         = 0x04U,
    ePmicLdoVoltage1V25         = 0x05U,
    ePmicLdoVoltage1V30         = 0x06U,
    ePmicLdoVoltage1V35         = 0x07U,
    ePmicLdoVoltage1V40         = 0x08U,
    ePmicLdoVoltage1V45         = 0x09U,
    ePmicLdoVoltage1V50         = 0x0AU,
    ePmicLdoVoltage1V55         = 0x0BU,
    ePmicLdoVoltage1V60         = 0x0CU,
    ePmicLdoVoltage1V65         = 0x0DU,
    ePmicLdoVoltage1V70         = 0x0EU,
    ePmicLdoVoltage1V75         = 0x0FU,
    ePmicLdoVoltage1V80         = 0x10U,
    ePmicLdoVoltage2V50         = 0x11U,
    ePmicLdoVoltage3V00         = 0x12U,
    ePmicLdoVoltage3V30         = 0x13U,
    ePmicLdoVoltage5V00         = 0x14U,
    ePmicLdoBypass5V8Clamp      = 0x15U

} Pmic_LdoVoltageType;


/**********************************************************************************************************************
 * LDO Configuration Register Bit Definitions
 *
 * Description :
 *     Common register format used by LDO1/LDO2/LDO3/LDO4.
 *********************************************************************************************************************/
typedef struct
{
    Pmic_LdoVoltageType         VoltageLevel  : 5;   /* Bits [4:0] */
    Pmic_LdoCurrentLimitType    CurrentLimit  : 2;   /* Bits [6:5] */
    Pmic_LdoRampTimeType        RampTime      : 1;   /* Bit 7 */

} Pmic_LdoConfigBitsType;


/**********************************************************************************************************************
 * LDO Configuration Register
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;                     /* Complete Register Access */

    Pmic_LdoConfigBitsType Bits;           /* Bit-field Access */

} Pmic_LdoConfigType;


/**********************************************************************************************************************
 * SAFETY_CFG Register : CFG_REG_CRC_INT_CFG
 *
 * Description :
 *     Selects the PMIC state entered when a Configuration Register
 *     CRC error is detected.
 *
 * Register :
 *     SAFETY_CFG
 * Field :
 *     CFG_REG_CRC_INT_CFG (Bit 6)
 *********************************************************************************************************************/
typedef enum
{
    ePmicCfgRegCrcToSafeState = 0U,      /* Enter SAFE State */
    ePmicCfgRegCrcToOffState  = 1U       /* Enter OFF State  */

} Pmic_CfgRegCrcIntCfgType;


/**********************************************************************************************************************
 * SAFETY_CFG Register : AUTO_BIST_EN
 *
 * Description :
 *     Enables or disables Automatic Built-In Self-Test.
 *
 * Register :
 *     SAFETY_CFG
 * Field :
 *     AUTO_BIST_EN (Bit 5)
 *********************************************************************************************************************/
typedef enum
{
    ePmicAutoBistDisabled = 0U,          /* Automatic BIST Disabled */
    ePmicAutoBistEnabled  = 1U           /* Automatic BIST Enabled */

} Pmic_AutoBistEnableType;


/**********************************************************************************************************************
 * SAFETY_CFG Register : Power Down Threshold
 *
 * Description :
 *     Selects the power-down threshold level.
 *
 * Register :
 *     SAFETY_CFG
 * Field :
 *     PWD_TH (Bits 4:0)
 *********************************************************************************************************************/
typedef enum
{
    ePmicPowerDownThreshold0  = 0U,
    ePmicPowerDownThreshold1  = 1U,
    ePmicPowerDownThreshold2  = 2U,
    ePmicPowerDownThreshold3  = 3U,
    ePmicPowerDownThreshold4  = 4U,
    ePmicPowerDownThreshold5  = 5U,
    ePmicPowerDownThreshold6  = 6U,
    ePmicPowerDownThreshold7  = 7U,
    ePmicPowerDownThreshold8  = 8U,
    ePmicPowerDownThreshold9  = 9U,
    ePmicPowerDownThreshold10 = 10U,
    ePmicPowerDownThreshold11 = 11U,
    ePmicPowerDownThreshold12 = 12U,
    ePmicPowerDownThreshold13 = 13U,
    ePmicPowerDownThreshold14 = 14U,
    ePmicPowerDownThreshold15 = 15U,
    ePmicPowerDownThreshold16 = 16U,
    ePmicPowerDownThreshold17 = 17U,
    ePmicPowerDownThreshold18 = 18U,
    ePmicPowerDownThreshold19 = 19U,
    ePmicPowerDownThreshold20 = 20U,
    ePmicPowerDownThreshold21 = 21U,
    ePmicPowerDownThreshold22 = 22U,
    ePmicPowerDownThreshold23 = 23U,
    ePmicPowerDownThreshold24 = 24U,
    ePmicPowerDownThreshold25 = 25U,
    ePmicPowerDownThreshold26 = 26U,
    ePmicPowerDownThreshold27 = 27U,
    ePmicPowerDownThreshold28 = 28U,
    ePmicPowerDownThreshold29 = 29U,
    ePmicPowerDownThreshold30 = 30U,
    ePmicPowerDownThreshold31 = 31U

} Pmic_PowerDownThresholdType;


/**********************************************************************************************************************
 * SAFETY_CFG Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the SAFETY_CFG register.
 *********************************************************************************************************************/
typedef struct
{
    Pmic_PowerDownThresholdType  PowerDownThreshold : 5;   /* Bits [4:0] Power Down Threshold */
    Pmic_AutoBistEnableType      AutoBistEnable     : 1;   /* Bit 5 Auto BIST Enable */
    Pmic_CfgRegCrcIntCfgType     CfgRegCrcAction    : 1;   /* Bit 6 CRC Error Action */
    uint32_t                     Reserved           : 1;   /* Bit 7 Reserved */

} Pmic_SafetyConfigBitsType;


/**********************************************************************************************************************
 * SAFETY_CFG Register
 *
 * Description :
 *     Complete register access and bit-field access.
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;

    Pmic_SafetyConfigBitsType Bits;

} Pmic_SafetyConfigType;


/**********************************************************************************************************************
 * WAKE Pin Deglitch Configuration
 *
 * Description :
 *     Selects the deglitch filter applied to WAKE1 and WAKE2 inputs.
 *********************************************************************************************************************/
typedef enum
{
    ePmicWakeDeglitch2ms  = 0U,      /* 2 ms Deglitch Time */
    ePmicWakeDeglitch16ms = 1U       /* 16 ms Deglitch Time */

} Pmic_WakeDeglitchType;


/**********************************************************************************************************************
 * WAKE Standby Configuration
 *
 * Description :
 *     Selects the wake-up detection method while in Standby mode.
 *********************************************************************************************************************/
typedef enum
{
    ePmicWakeHighLevel       = 0U,   /* High Level Detection */
    ePmicWakeRisingEdgeHigh  = 1U    /* Rising Edge + High Level */

} Pmic_WakeStandbyType;


/**********************************************************************************************************************
 * WAKE_CFG Register Bit Definitions
 *********************************************************************************************************************/
typedef struct
{
    Pmic_WakeDeglitchType Wake1Deglitch : 1;   /* Bit 0 */
    Pmic_WakeDeglitchType Wake2Deglitch : 1;   /* Bit 1 */
    uint32_t              Reserved0     : 2;   /* Bits [3:2] */
    Pmic_WakeStandbyType  Wake1Standby  : 1;   /* Bit 4 */
    Pmic_WakeStandbyType  Wake2Standby  : 1;   /* Bit 5 */
    uint32_t              Reserved1     : 2;   /* Bits [7:6] */

} Pmic_WakeConfigBitsType;


/**********************************************************************************************************************
 * WAKE_CFG Register
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;

    Pmic_WakeConfigBitsType Bits;

} Pmic_WakeConfigType;


/**********************************************************************************************************************
 * WAKE Source Status
 *
 * Description :
 *     Indicates the source that caused the PMIC wake-up event.
 *
 * Register :
 *     WAKE_STAT Register
 * Field :
 *     WAKE_SOURCE (Bits [7:4])
 *********************************************************************************************************************/
typedef enum
{
    ePmicWakeSourceNone             = 0U,   /* No Wake Source */
    ePmicWakeSourceWake1            = 1U,   /* WAKE1 Pin */
    ePmicWakeSourceWake2            = 2U,   /* WAKE2 Pin */
    ePmicWakeSourceReserved3        = 3U,   /* Reserved */
    ePmicWakeSourceReserved4        = 4U,   /* Reserved */
    ePmicWakeSourceMultiPmicPwrl    = 5U,   /* Multi-PMIC PWRL */
    ePmicWakeSourceTimerPwrl        = 6U,   /* Timer PWRL */
    ePmicWakeSourceWake1Wake2Pwrl   = 7U,   /* WAKE1/WAKE2/PWRL */
    ePmicWakeSourceStandbyError     = 8U,   /* Standby Error */
    ePmicWakeSourceRotationCounter  = 9U    /* Rotation Counter */

} Pmic_WakeSourceType;


/**********************************************************************************************************************
 * WAKE Pin Level Status
 *
 * Description :
 *     Indicates the logic level present on the WAKE input pins.
 *
 * Register :
 *     WAKE_STAT Register
 * Fields :
 *     WAKE1_LVL_DGL
 *     WAKE2_LVL_DGL
 *********************************************************************************************************************/
typedef enum
{
    ePmicWakePinLow  = 0U,      /* WAKE Pin is LOW */
    ePmicWakePinHigh = 1U       /* WAKE Pin is HIGH */

} Pmic_WakePinLevelType;


/**********************************************************************************************************************
 * WAKE_STAT Register Bit Definitions
 *
 * Description :
 *     Bit-field representation of the WAKE_STAT register.
 *********************************************************************************************************************/
typedef struct
{
    Pmic_WakePinLevelType  Wake1Level      : 1;   /* Bit 0 : WAKE1 Level */
    Pmic_WakePinLevelType  Wake2Level      : 1;   /* Bit 1 : WAKE2 Level */
    uint32_t               Reserved0       : 2;   /* Bits [3:2] Reserved */
    Pmic_WakeSourceType    WakeSource      : 4;   /* Bits [7:4] Wake Source */

} Pmic_WakeStatusBitsType;


/**********************************************************************************************************************
 * WAKE_STAT Register
 *
 * Description :
 *     Provides complete register access and bit-field access.
 *********************************************************************************************************************/
typedef union
{
    uint32_t Register;                     /* Complete Register */

    Pmic_WakeStatusBitsType Bits;          /* Bit-field Access */

} Pmic_WakeStatusType;


/**********************************************************************************************************************
 * PMIC Register Mirror
 *
 * Description :
 *     Software mirror of PMIC registers.
 *     The application updates this structure after every successful
 *     SPI read/write transaction.
 *********************************************************************************************************************/
typedef volatile struct
{
   /*---------------------------------------------
     * Window Watchdog Registers
     *--------------------------------------------*/
    Pmic_WatchdogConfigType WdCfg;        /* WD_CFG Register */

    /*---------------------------------------------
     * LDO Configuration Registers
     *--------------------------------------------*/
    Pmic_LdoConfigType      Ldo1Config;
    Pmic_LdoConfigType      Ldo2Config;
    Pmic_LdoConfigType      Ldo3Config;
    Pmic_LdoConfigType      Ldo4Config;
          
    /*---------------------------------------------
     * LDO Control Register
     *--------------------------------------------*/
    Pmic_LdoControlType     LdoControl;

    /*---------------------------------------------
     * Safety Configuration
     *--------------------------------------------*/
    Pmic_SafetyConfigType   SafetyConfig;

    /*---------------------------------------------
     * State Registers
     *--------------------------------------------*/
    Pmic_StateCtrlType      StateControl;
    Pmic_StateStatusType    StateStatus;

    /*---------------------------------------------
     * Wake Registers
     *--------------------------------------------*/
    Pmic_WakeConfigType     WakeConfig;
    Pmic_WakeStatusType     WakeStatus;

    /* ESM Registers */
    // Pmic_EsmControlType     EsmControl;
    // Pmic_EsmConfig1Type     EsmConfig1;
    // Pmic_EsmConfig2Type     EsmConfig2;
    // Pmic_EsmErrorStatusType EsmErrorStatus;

} Pmic_RegisterMap;


/**********************************************************************************************************************
 * SPI Frame Bit Definitions
 *
 * Description :
 *     32-bit SPI Frame Format
 *
 *      ---------------------------------------------------------
 *      | CRC | DATA | RSV | CMD | PAGE | ADDRESS |
 *      ---------------------------------------------------------
 *       31:24 23:16 15:12 11   10:8    7:0
 *********************************************************************************************************************/
typedef struct
{
    uint32_t Address    : 8;      /* Register Address */
    uint32_t Page       : 3;      /* Register Page */
    uint32_t Command    : 1;      /* 0 = Read, 1 = Write */
    uint32_t Reserved   : 4;      /* Reserved */
    uint32_t Data       : 8;      /* Register Data */
    uint32_t Crc        : 8;      /* CRC */

} Pmic_SpiFrameBitsType;


/**********************************************************************************************************************
 * SPI Frame
 *
 * Description :
 *     Union representation of the complete SPI frame.
 *********************************************************************************************************************/
typedef union
{
    uint32_t               Register;      /* Complete 32-bit SPI Frame */

    int32_t                SignedValue;   /* Signed Access */

    Pmic_SpiFrameBitsType  Bits;          /* Bit-field Access */

} Pmic_SpiFrameType;


/**********************************************************************************************************************
 * End of File
 *********************************************************************************************************************/
#endif /* PMICNEW_INT_H */

