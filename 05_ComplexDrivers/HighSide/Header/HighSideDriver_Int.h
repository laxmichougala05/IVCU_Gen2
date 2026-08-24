#ifndef HIGHSIDEDRIVER_INT_H_
#define HIGHSIDEDRIVER_INT_H_

#include "HighSideDriver_Ext.h"

// #define Standard_Diagnosis_Register         (uint8_t)(0x3F)         // Standard Diagnosis Register
// #define Output_Control_Register             (uint8_t)(0x00)         // Output Control Register
// #define Bulb_Inrush_Register                (uint8_t)(0x01)         // Bulb Inrush Register
// #define IN0_Map_Register                    (uint8_t)(0x04)         // IN0 Map Register
// #define IN1_Map_Register                    (uint8_t)(0x05)         // IN1 Map Register
// #define Input_Status_Monitor_Register       (uint8_t)(0x06)         // Input Status Monitor Register
// #define Open_Load_Current_Control_Register  (uint8_t)(0x08)         // Open Load Current Control Register
// #define Output_Status_Monitor_Register      (uint8_t)(0x09)         // Output Status Monitor Register
// #define Open_Load_at_ON_Register            (uint8_t)(0x0A)         // Open Load at ON Register
// #define EN_OLON_Register                    (uint8_t)(0x0B)         // EN OLON Register
// #define Configuration_Register              (uint8_t)(0x0C)         // Configuration Register
// #define Output_Clear_Latch_Register         (uint8_t)(0x0D)         // Output Clear Latch Register
// #define Configuration2_Register             (uint8_t)(0x28)         // Configuration2 Register
// #define FPWM_Register                       (uint8_t)(0x0E)         // FPWM Register
// #define PWM0_Configuration_Register         (uint8_t)(0x10)         // PWM0 Configuration Register
// #define PWM1_Configuration_Register         (uint8_t)(0x14)         // PWM1 Configuration Register
// #define PWM_OUT_Register                    (uint8_t)(0x24)         // PWM_OUT Register
// #define MAP_PWM_Register                    (uint8_t)(0x25)         // MAP_PWM Register


typedef struct
{
    uint8_t ch0 : 1;
    uint8_t ch1 : 1;
    uint8_t ch2 : 1;
    uint8_t ch3 : 1;
    uint8_t ch4 : 1;
    uint8_t ch5 : 1;
    uint8_t ch6 : 1;
    uint8_t ch7 : 1;
}HighSideDriver_OutputCtrlReg_Bitfields;

typedef union
{
    uint8_t OutputCtrlReg_DataField;
    HighSideDriver_OutputCtrlReg_Bitfields dataField;
}HighSideDriver_OutputCtrlReg;


typedef enum
{
    eHighSideDriver_OUTPUT_CTRL_REG = 0X00,                 //default_Reg_Value = 0x00
    eHighSideDriver_STANDARD_DIAGNOSIS_REG = 0x3F,          //default_Reg_Value = 0x5800
    eHighSideDriver_BULD_INRUSH_REG = 0x01,                 //default_Reg_Value = 0x00
    eHighSideDriver_INPUT_STATUS_MONITOR_REG = 0x06,        //default_Reg_Value = 0x00
    eHighSideDriver_OUTPUT_LOAD_CURRENT_CTRL_REG = 0x08,    //default_Reg_Value = 0x00
    eHighSideDriver_OUTPUT_STATUS_MONITOR_REG = 0X09,       //default_Reg_Value = 0x00
    eHighSideDriver_OPEN_LOAD_ON_REG = 0X0A,                //default_Reg_Value = 0x00
    eHighSideDriver_EL_OLON_REG = 0X0B,                     //default_Reg_Value = 0x0F
    eHighSideDriver_CONFIGURATION_REG = 0X0C,               //default_Reg_Value = 0x00
    eHighSideDriver_OUTPUT_CLEAR_LATCH_REG = 0X0D,          //default_Reg_Value = 0x00
    eHighSideDriver_IN0_MAP_REG = 0x04,                     //default_Reg_Value = 0x04
    eHighSideDriver_IN1_MAP_REG = 0x05,                     //default_Reg_Value = 0x08
    eHighSideDriver_CONFIGURATION_2_REG = 0x28              //default_Reg_Value = 0x60
}eHighSideDriver_Registers;

typedef struct
{
    uint16_t HighSideDriver_Data : 8;
    uint16_t HighSideDriver_Reg : 6;
    uint16_t HighSideDriver_Cmd : 2;
}HighSideDriver_TxFrame;

typedef union
{
    uint16_t dataFrame;
    HighSideDriver_TxFrame TxFrame;
}HighSideDriver_FullFrame;

typedef enum
{
    eHighSideDriver_READ_CMD = 0X01,
    eHighSideDriver_WRITE_CMD = 0X02
}eHighSideDriver_Cmd;

typedef struct
{
    uint16_t channel_0_err : 1;
    uint16_t channel_1_err : 1;
    uint16_t channel_2_err : 1;
    uint16_t channel_3_err : 1;
    uint16_t channel_4_err : 1;
    uint16_t channel_5_err : 1;
    uint16_t channel_6_err : 1;
    uint16_t channel_7_err : 1;

    uint16_t channel_OLOFF_err : 1;
    uint16_t channel_OLON_err : 1;

    uint16_t transmission_err : 1;

    uint16_t highsidedriver_mode : 2;

    uint16_t vm_undervoltage : 3;
    
}HighSideDriver_Standard_Diagnosis_Bitfields;

typedef union
{
    uint16_t received_standard_diag_Data;
    HighSideDriver_Standard_Diagnosis_Bitfields SD_bitfields;
}HighSideDriver_Standard_Diagnosis_Reg;

typedef struct
{
    uint8_t channel_0_Osm : 1;
    uint8_t channel_1_Osm : 1;
    uint8_t channel_2_Osm : 1;
    uint8_t channel_3_Osm : 1;
    uint8_t channel_4_Osm : 1;
    uint8_t channel_5_Osm : 1;
    uint8_t channel_6_Osm : 1;
    uint8_t channel_7_Osm : 1;

}HighSideDriver_Output_Status_Monitor_Bitfields;

typedef union
{
    uint8_t Osm_Data;
    HighSideDriver_Output_Status_Monitor_Bitfields Osm_Bitfields;
}HighSideDriver_Output_Status_Monitor_Reg;

typedef struct
{
    uint8_t channel_0_OLON : 1;
    uint8_t channel_1_OLON : 1;
    uint8_t channel_2_OLON : 1;
    uint8_t channel_3_OLON : 1;
    uint8_t channel_4_OLON : 1;
    uint8_t channel_5_OLON : 1;
    uint8_t channel_6_OLON : 1;
    uint8_t channel_7_OLON : 1;

}HighSideDriver_OpenLoad_At_ON_Bitfields;

typedef union
{
    uint8_t OLON_Data;
    HighSideDriver_OpenLoad_At_ON_Bitfields OLON_Bitfields;
}HighSideDriver_OpenLoad_At_ON_Reg;

typedef struct
{
    uint16_t channel_0_OLOFF : 2;
    uint16_t channel_1_OLOFF : 2;
    uint16_t channel_2_OLOFF : 2;
    uint16_t channel_3_OLOFF : 2;
    uint16_t channel_4_OLOFF : 2;
    uint16_t channel_5_OLOFF : 2;
    uint16_t channel_6_OLOFF : 2;
    uint16_t channel_7_OLOFF : 2;
 
}HighSideDriver_OpenLoad_At_OFF_Bitfields;
 
typedef union
{
    uint16_t OLOFF_Data;
    HighSideDriver_OpenLoad_At_OFF_Bitfields OLOFF_Bitfields;
}HighSideDriver_OpenLoad_At_OFF_Reg;

void HighSideDriver_Init(void);

void HighSideDriver_TransmitData(eHighSideDriver_Cmd cmd,
                            eHighSideDriver_Registers reg,
                            uint8_t HighSideDriver_data);

uint16_t HighSideDriver_ReceiveData(eHighSideDriver_Cmd cmd,
                                eHighSideDriver_Registers reg);


void HighSideDriver_Access_Standard_Diag_Reg(void);

void HighSideDriver_Access_Osm_Reg(void);

void HighSideDriver_Access_OLON_Reg(void);

#endif
