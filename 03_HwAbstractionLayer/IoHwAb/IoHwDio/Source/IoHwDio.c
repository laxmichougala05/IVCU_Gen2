/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Analog  Input Output Hardware  Driver

File Name   : IoHwDio.c

Description : This is the IoHwDio source file.

Version     : 1.0

Date        : 28 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "IoHwDio_Cfg.h"
#include "HighSideDriver_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/ 


/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/




/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint8_t IoHwDio_Read(uint16_t ChannelId)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : IoHwDio_Read

Description     : Reads the current logical state (HIGH or LOW) of the specified digital input channel.

In Parameter    : ChannelId – Identifier for the digital channel to be read.

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Returns the digital level of the specified channel (0 = LOW, 1 = HIGH).

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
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
    else 
    {
        ChannelId = ChannelId - 43;
        HighSideDriver_Set_Output_Ctrl_Reg(ChannelId,value);
    }
    //HighSideDriver_Set_Output_Ctrl_Reg(channelType,on_off);

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/



