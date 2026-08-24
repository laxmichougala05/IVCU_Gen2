#include "HighSideDriver_Int.h"
#include "Spi_Int.h"

static HighSideDriver_OutputCtrlReg OutputCtrlReg;
static HighSideDriver_FullFrame HighSideDriver_Tx_Rx_Frame[2];
HighSideDriver_Standard_Diagnosis_Reg Standard_Diag_Reg;
static HighSideDriver_Output_Status_Monitor_Reg Osm_Reg;
HighSideDriver_OpenLoad_At_ON_Reg OLON_Reg;
HighSideDriver_OpenLoad_At_OFF_Reg OLOFF_Reg;
eHighSideDriver_Channel channelType;
eHighSideDriver_OutputType on_off;
static uint8_t count = 0;
uint8_t flag, flag2;

void HighSideDriver_Init(void)
{
    OutputCtrlReg.OutputCtrlReg_DataField = 0x00;

    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                                eHighSideDriver_CONFIGURATION_2_REG,
                                0x60); 
    
    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                            eHighSideDriver_OUTPUT_CTRL_REG,
                            OutputCtrlReg.OutputCtrlReg_DataField);

    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                                eHighSideDriver_OUTPUT_LOAD_CURRENT_CTRL_REG,
                                0x00);
    
    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                                eHighSideDriver_EL_OLON_REG,
                                0x0F);

    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                                eHighSideDriver_CONFIGURATION_REG,
                                0x80);
}

void HighSideDriver_TransmitData(eHighSideDriver_Cmd cmd,
                            eHighSideDriver_Registers reg,
                            uint8_t HighSideDriver_data)
{
    HighSideDriver_Tx_Rx_Frame[0].TxFrame.HighSideDriver_Cmd = cmd;
    HighSideDriver_Tx_Rx_Frame[0].TxFrame.HighSideDriver_Reg = reg;
    HighSideDriver_Tx_Rx_Frame[0].TxFrame.HighSideDriver_Data = HighSideDriver_data;

    Spi_Write_HighSideDriver(HighSideDriver_Tx_Rx_Frame[0].dataFrame);
}

uint16_t HighSideDriver_ReceiveData(eHighSideDriver_Cmd cmd,
                                eHighSideDriver_Registers reg)
{
    uint16_t rxdata;

    HighSideDriver_Tx_Rx_Frame[1].TxFrame.HighSideDriver_Cmd = cmd;
    HighSideDriver_Tx_Rx_Frame[1].TxFrame.HighSideDriver_Reg = reg;
    HighSideDriver_Tx_Rx_Frame[1].TxFrame.HighSideDriver_Data = 0x02U;
    
    rxdata = Spi_Read_HighSideDriver(HighSideDriver_Tx_Rx_Frame[1].dataFrame);

    if(reg == eHighSideDriver_STANDARD_DIAGNOSIS_REG)
    {
        return rxdata;
    }
    else
    {
        return (rxdata & 0x00FF);
    }
}

void HighSideDriver_Set_Output_Ctrl_Reg(eHighSideDriver_Channel channel,
                                        eHighSideDriver_OutputType OutputType)
{
    switch(channel)
    {
        case HighSideDriver_CH_0:
            OutputCtrlReg.dataField.ch0 = OutputType;
            break;

        case HighSideDriver_CH_1:
            OutputCtrlReg.dataField.ch1 = OutputType;
            break;

        case HighSideDriver_CH_2:
            OutputCtrlReg.dataField.ch2 = OutputType;
            break;

        case HighSideDriver_CH_3:
            OutputCtrlReg.dataField.ch3 = OutputType;
            break;

        case HighSideDriver_CH_4:
            OutputCtrlReg.dataField.ch4 = OutputType;
            break;

        case HighSideDriver_CH_5:
            OutputCtrlReg.dataField.ch5 = OutputType;
            break;

        case HighSideDriver_CH_6:
            OutputCtrlReg.dataField.ch6 = OutputType;
            break;

        case HighSideDriver_CH_7:
            OutputCtrlReg.dataField.ch7 = OutputType;
            break;

        default:
            return;
    }
    HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                            eHighSideDriver_OUTPUT_CTRL_REG,
                            OutputCtrlReg.OutputCtrlReg_DataField);
}

void HighSideDriver_Access_Standard_Diag_Reg(void)
{
    uint16_t rx_standard_Diag_data;
    rx_standard_Diag_data = HighSideDriver_ReceiveData(eHighSideDriver_READ_CMD,
                                            eHighSideDriver_STANDARD_DIAGNOSIS_REG);

    Standard_Diag_Reg.received_standard_diag_Data = rx_standard_Diag_data;
}

void HighSideDriver_Access_Osm_Reg(void)
{
    uint8_t rx_Osm_Data;
    rx_Osm_Data = HighSideDriver_ReceiveData(eHighSideDriver_READ_CMD,
                                            eHighSideDriver_OUTPUT_STATUS_MONITOR_REG);
    Osm_Reg.Osm_Data = rx_Osm_Data;
}

void HighSideDriver_Access_OLON_Reg(void)
{
    uint8_t rx_OLON_Data;
    rx_OLON_Data = HighSideDriver_ReceiveData(eHighSideDriver_READ_CMD,
                                            eHighSideDriver_OPEN_LOAD_ON_REG);
    OLON_Reg.OLON_Data = rx_OLON_Data;
}

void HighSideDriver_Proc_10ms(void)
{
    static uint8_t count = 0;
    if(count == 0)
    {
        HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
                                    eHighSideDriver_EL_OLON_REG,
                                    0x0A);
    }
    if(count == 1)
    {
        HighSideDriver_Access_Standard_Diag_Reg();
        if(Standard_Diag_Reg.SD_bitfields.channel_OLON_err == 1)
        {
            HighSideDriver_Access_OLON_Reg();
        }
        if(Standard_Diag_Reg.SD_bitfields.channel_OLOFF_err == 1)
        {
            uint8_t OP_Ctrl_Data = HighSideDriver_ReceiveData(eHighSideDriver_READ_CMD,
                                                        eHighSideDriver_OUTPUT_CTRL_REG);
            uint8_t Osm_Data = HighSideDriver_ReceiveData(eHighSideDriver_READ_CMD,
                                                        eHighSideDriver_OUTPUT_STATUS_MONITOR_REG);
 
            uint8_t i;
            OLOFF_Reg.OLOFF_Data = 0U;
            for(i = 0U; i < 8U; i++)
            {
                uint16_t value;
 
                if(((OP_Ctrl_Data >> i) & 0x01U) == 0U)
                {
                    value = (Osm_Data >> i) & 0x01U;
                }
                else
                {
                    value = 2U;
                }
                OLOFF_Reg.OLOFF_Data |= (value << (i * 2U));
            }
        }
        count = 0;
    }
    count++;
}

// void HighSideDriver_Proc_10ms(void)
// {
//         HighSideDriver_Access_Standard_Diag_Reg();
//         if(flag == 1)
//         {
//             HighSideDriver_Set_Output_Ctrl_Reg(channelType, on_off);
 
//             HighSideDriver_TransmitData(eHighSideDriver_WRITE_CMD,
//                                     eHighSideDriver_EL_OLON_REG,
//                                     0x0A);
           
//             HighSideDriver_Access_Osm_Reg();
           
//             flag = 0;
//         }
//         if(flag2 == 1)
//         {
//             HighSideDriver_Access_OLON_Reg();
//             flag2=0;
//         }
 
// }