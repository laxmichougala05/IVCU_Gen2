 /*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Driver

File Name   : Dio.c

Description : This is the Dio source file.

Version     : 1.0

Date        : 27 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "Dio_Cfg.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
Dio_LevelType_U16 Dio_ReadChannel(Dio_ChannelType_U16 ChannelId)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dio_ReadChannel

Description     : This function reads the Dio_LevelType for the specified ChannelId

In Parameter    : Digital Channel Id

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : Digital Level Type (High / Low)
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{  
    return GPIO_readPin(ChannelId);
    
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Dio_WriteChannel(Dio_ChannelType_U16 ChannelId, Dio_LevelType_U16 Level)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Dio_WriteChannel

Description     : This function writes the Digital Level to the specified ChannelId

In Parameter    : Digital Channel Id, Digital Level (High / Low)

Out Parameter   : N/A
vvvvv
In-Out Parameter: N/A

Return          : N/A
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    if (Level == IoHwDio_HIGH)
    {
        GPIO_writePin(ChannelId, 1U);
    }
    else if(Level == IoHwDio_LOW)
    {
        GPIO_writePin(ChannelId, 0U);
    }
}
