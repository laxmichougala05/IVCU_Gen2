/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Analog  Input Output Hardware  Driver

File Name   : IoHwDio.c

Description : This is the IoHwDio source file.

Version     : 1.0

Date        : 28 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "IoHwDio_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/ 

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint8_t IoHwDio_Read(uint16_t ChannelId)
{
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : IoHwDio_Read

Description     : Reads the current logical state (HIGH or LOW) of the specified digital input channel.

In Parameter    : ChannelId – Identifier for the digital channel to be read.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Returns the digital level of the specified channel (0 = LOW, 1 = HIGH).

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
    return Dio_ReadChannel(IoHwDio_ChaMappingConfig[ChannelId]);
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void IoHwDio_Write(uint16_t ChannelId, uint8_t value)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : IoHwDio_Write

Description     : Writes a logical state (HIGH or LOW) to the specified digital output channel.

In Parameter    :
                  ChannelId – Identifier for the digital channel to be written.
                  value – Logical state to be set on the channel (0 = LOW, 1 = HIGH).

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : N/A

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if(ChannelId < eIoHwDio_DigitalSensors)
    {
       Dio_WriteChannel(IoHwDio_ChaMappingConfig[ChannelId], value);
    }
    // else
    // {
      

    //     HighSide_Write(ChannelId - eIoHwDio_DigitalSensors, value);
    // }
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void IoHwDio_Proc(void)
 {
    IoHwDio_DIG_RES1_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_RES1_DIN);

    IoHwDio_DIG_BRP1_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_BRP1_DIN);
    IoHwDio_DIG_IND_L_DIN_U8      = IoHwDio_Read(eIoHwDio_DIG_IND_L_DIN);
    IoHwDio_DIG_IND_R_DIN_U8      = IoHwDio_Read(eIoHwDio_DIG_IND_R_DIN);
    IoHwDio_DIG_HIBS_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_HIBS_DIN);
    IoHwDio_DIG_CHAR_WAK_DIN_U8   = IoHwDio_Read(eIoHwDio_DIG_CHAR_WAK_DIN);
    IoHwDio_DIG_BRP2_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_BRP2_DIN);
    IoHwDio_DIG_PARS_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_PARS_DIN);
    IoHwDio_DIG_DRV_SS_DIN_U8     = IoHwDio_Read(eIoHwDio_DIG_DRV_SS_DIN);
    IoHwDio_DIG_REVS_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_REVS_DIN);
    IoHwDio_DIG_HAZS_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_HAZS_DIN);

    IoHwDio_DIG_TRS_DIN_U8        = IoHwDio_Read(eIoHwDio_DIG_TRS_DIN);
    IoHwDio_DIG_HHREQ_DIN_U8      = IoHwDio_Read(eIoHwDio_DIG_HHREQ_DIN);
    IoHwDio_DIG_PWM_CCS_CP_DIN_U8 = IoHwDio_Read(eIoHwDio_DIG_PWM_CCS_CP_DIN);
    IoHwDio_DIG_PAN_SW_DIN_U8     = IoHwDio_Read(eIoHwDio_DIG_PAN_SW_DIN);
    IoHwDio_DIG_CRS_SS_DIN_U8     = IoHwDio_Read(eIoHwDio_DIG_CRS_SS_DIN);
    IoHwDio_DIG_DPRF_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_DPRF_DIN);
    IoHwDio_DIG_KILLS_DIN_U8      = IoHwDio_Read(eIoHwDio_DIG_KILLS_DIN);
    



    // /* DOUT Signals */

    IoHwDio_Write(eIoHwDio_HS1_IN1_DOUT,    IoHwDio_HS1_IN1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS1_IN2_DOUT,    IoHwDio_HS1_IN2_DOUT_U8);

    IoHwDio_Write(eIoHwDio_HS2_EN1_2_DOUT,  IoHwDio_HS2_EN1_2_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_EN3_DOUT,    IoHwDio_HS2_EN3_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_EN4_DOUT,    IoHwDio_HS2_EN4_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_SEL0_DOUT,   IoHwDio_HS2_SEL0_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_SEL1_DOUT,   IoHwDio_HS2_SEL1_DOUT_U8);

    IoHwDio_Write(eIoHwDio_HS3_IN1_DOUT,    IoHwDio_HS3_IN1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_IN2_DOUT,    IoHwDio_HS3_IN2_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_IN3_DOUT,    IoHwDio_HS3_IN3_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_IN4_DOUT,    IoHwDio_HS3_IN4_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_SEL_DOUT,    IoHwDio_HS3_SEL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_SEH_DOUT,    IoHwDio_HS3_SEL_DOUT_U8);

    IoHwDio_Write(eIoHwDio_HS4_IN0_DOUT,    IoHwDio_HS4_IN0_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS4_IN1_DOUT,    IoHwDio_HS4_IN1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_SPI_HS4_CS_DOUT, IoHwDio_SPI_HS4_CS_DOUT_U8);
    IoHwDio_Write(eIoHwDio_SPI_CLK_DOUT,    IoHwDio_SPI_CLK_DOUT_U8);
    IoHwDio_Write(eIoHwDio_SPI_MOSI_DOUT,   IoHwDio_SPI_MOSI_DOUT_U8);
    IoHwDio_Write(eIoHwDio_SPI_MISO_DOUT,   IoHwDio_SPI_MISO_DOUT_U8);

    IoHwDio_Write(eIoHwDio_LS1_EN1_DOUT,    IoHwDio_LS1_EN1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN2_DOUT,    IoHwDio_LS1_EN2_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN3_DOUT,    IoHwDio_LS1_EN3_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN4_DOUT,    IoHwDio_LS1_EN4_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN5_DOUT,    IoHwDio_LS1_EN5_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN6_DOUT,    IoHwDio_LS1_EN6_DOUT_U8);
    IoHwDio_Write(eIoHwDio_LS1_EN7_DOUT,    IoHwDio_LS1_EN7_DOUT_U8);

  
    
    
        




}
