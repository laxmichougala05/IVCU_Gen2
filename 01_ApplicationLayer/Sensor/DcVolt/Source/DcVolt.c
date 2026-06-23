/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2018 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: DC voltage  

File Name  : DcVolt.c

Description: This is the DcVolt source file.

Version    : 1.0

Date       : 16/10/2025

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "DcVolt_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

uint16 DcVolt_VMcuRawAdcCount_U16 = 0U;
float32 DcVolt_VMcuRawAdcVolt_F32 = 0.0F;
float32 DcVolt_VMcuPhyDcVolt_F32 = 0.0F;
uint16 DcVolt_VBmsRawAdcCount_U16 = 0U;
float32 DcVolt_VBmsRawAdcVolt_F32 = 0.0F;
float32 DcVolt_VBmsPhyDcVolt_F32 = 0.0F;
uint16 DcVolt_LdoRawAdcCount_U16 = 0U;
float32 DcVolt_LdoRawAdcVolt_F32 = 0.0F;
float32 DcVolt_LdoPhyDcVolt_F32 = 0.0F;

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void DcVolt_Init(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVolt_Init

Description     : This function initializes the internal variables 

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* When system is in init output the init values */
    DcVolt_VMcuPhyDcVolt_F32 = 0.0F;
    DcVolt_VBmsPhyDcVolt_F32 = 0.0F;
    DcVolt_LdoPhyDcVolt_F32 = 0.0F;
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void DcVolt_Proc10ms(void)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVolt_Proc10ms

Description     : This function reads the valve pressure, Raw ADC value and converts into physical value.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{	
	/******************************************************* VBAT monitoring signal 1 *********************************************************************/
	
	/* Read the Raw value from IoHwAna */
//	IoHwAna_GetValue( eIoHwAna_VbatSense ,&DcVolt_VMcuRawAdcCount_U16);
	
	/* Convert Raw ADC count to ADC voltage */
	DcVolt_VMcuRawAdcVolt_F32 = (float32)(DcVolt_VMcuRawAdcCount_U16 * IoHwAna_ADC_VREF / IoHwAna_ADC_MAX_COUNT);
	
	/* Convert Raw value into physical */
	DcVolt_VMcuPhyDcVolt_F32 = (float32)(( DcVolt_VMcuRawAdcVolt_F32 - DcVolt_OFFSET ) * DcVolt_GAIN );
	
	/******************************************************* VBAT monitoring signal 2 *********************************************************************/
	
	/* Read the Raw value from IoHwAna */
//	IoHwAna_GetValue( eIoHwAna_VbatSense2 ,&DcVolt_VBmsRawAdcCount_U16);
	
	/* Convert Raw ADC count to ADC voltage */
	DcVolt_VBmsRawAdcVolt_F32 = (float32)(DcVolt_VBmsRawAdcCount_U16 * IoHwAna_ADC_VREF / IoHwAna_ADC_MAX_COUNT);
	
	/* Convert Raw value into physical */
	DcVolt_VBmsPhyDcVolt_F32 = (float32)(( DcVolt_VBmsRawAdcVolt_F32 - DcVolt_OFFSET ) * DcVolt_GAIN );/* TBD if offset and gain has different value for VMcu & VBms define new macro */ 
	
	/******************************************************* LDO sense 1 *********************************************************************************/
	
	/* Read the Raw value from IoHwAna */
//	IoHwAna_GetValue( eIoHwAna_LdoSense1 ,&DcVolt_LdoRawAdcCount_U16);
	
	/* Convert Raw ADC count to ADC voltage */
	DcVolt_LdoRawAdcVolt_F32 = (float32)(DcVolt_LdoRawAdcCount_U16 * IoHwAna_ADC_VREF / IoHwAna_ADC_MAX_COUNT);
	
	/* Convert Raw value into physical */
	DcVolt_LdoPhyDcVolt_F32 = (float32)(( DcVolt_LdoRawAdcVolt_F32 - DcVolt_LDO_OFFSET ) * DcVolt_LDO_GAIN );
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
float32 DcVolt_GetMcuPhyDcVolt(uint8 DcVolt_VbatSense1Id_u8)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVolt_GetMcuPhyDcVolt

Description     : This function returns the calculated physical value to the caller function

In Parameter    : DcVolt_VbatSense1Id_u8

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : float32 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
	/* Check the sensor Id matches */
	if(DcVolt_VbatSense1Id_u8 == eDcVoltSens_1)
	{
		/* Return physical value */
		return DcVolt_VMcuPhyDcVolt_F32;
	}
	else
	{
		/* Return error value */
		return -1.0F;
	}

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
float32 DcVolt_GetBmsPhyDcVolt(uint8 DcVolt_VbatSense2Id_u8)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVolt_GetBmsPhyDcVolt

Description     : This function returns the  calculated physical value to the caller function

In Parameter    : DcVolt_VbatSense2Id_u8

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : float32 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
	/* Check the sensor Id matches */
	if(DcVolt_VbatSense2Id_u8 == eDcVoltSens_2)
	{
		/* Return physical value */
		return DcVolt_VBmsPhyDcVolt_F32;
	}
	else
	{	
		/* Return error value */
		return -1.0F;
	}
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
float32 DcVolt_GetLdoPhyVolt(uint8 DcVolt_LdoId_u8)
/*---------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVolt_GetLdoPhyVolt

Description     : This function returns the  calculated physical value to the caller function

In Parameter    : DcVolt_LdoId_u8

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : float32 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
	/* Check the sensor Id matches */
	if(DcVolt_LdoId_u8 == eLDOSense)
	{
		/* Return physical value */
		return DcVolt_LdoPhyDcVolt_F32;
	}
	else
	{
		/* Return error value */
		return -1.0F;
	}
}
