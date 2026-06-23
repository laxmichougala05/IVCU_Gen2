/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2018 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: DC volt  monitoring

File Name  : DcVoltMon.c

Description: This is the DcVolt monitoring source file.

Version    : 1.0

Date       : 29/10/2025

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/

#include "DcVoltMon_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* Buffer to store physical sensor value */
float32 DcVoltMon_Vbat1PhyValue_F32 = 0.0F;
float32 DcVoltMon_Vbat2PhyValue_F32 = 0.0F;
float32 DcVoltMon_LdoPhyValue_F32 = 0.0F;

/* Fault buffer for THigh ,TLow  monitoring */
uint32 DcVoltMon_VbatTooHighBuff_A[DcVoltMon_SIZE_OF_BUFF] = {0U};
uint32 DcVoltMon_VbatTooLowBuff_A[DcVoltMon_SIZE_OF_BUFF] = {0U};
uint32 DcVoltMon_VbatPlausiBuff_A[DcVoltMon_SIZE_OF_BUFF] = {0U};
uint32 DcVoltMon_LdoTooHighBuff_A[DcVoltMon_SIZE_OF_BUFF] = {0U};
uint32 DcVoltMon_LdoTooLowBuff_A[DcVoltMon_SIZE_OF_BUFF] = {0U};

/* Fault index buffer for THigh ,TLow  monitoring */
uint8 DcVoltMon_VbatTooHighIndex_U8 = 0U;
uint8 DcVoltMon_VbatTooLowIndex_U8 = 0U;
uint8 DcVoltMon_VbatPlausiIndex_U8 = 0U;
uint8 DcVoltMon_LdoTooHighIndex_U8 = 0U;
uint8 DcVoltMon_LdoTooLowIndex_U8 = 0U;


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void DcVoltMon_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVoltMon_Init

Description     : This function initializes the internal variables 

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
	
}

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void DcVoltMon_Proc10ms(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : DcVoltMon_Proc10ms

Description     : This function reads the physical value from sensors and monitors 

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void 
  			  
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{	
	/* Local variable declarations / definitions */
	boolean DcVoltMon_ThighStatus_b = FALSE;
	boolean DcVoltMon_TlowStatus_b = FALSE;
	boolean DcVoltMon_PlausiStatus_b = FALSE;
	
	/* Read the  DC volt physical value */
	DcVoltMon_Vbat1PhyValue_F32 = DcVolt_GetMcuPhyDcVolt(eDcVoltSens_1);
	DcVoltMon_Vbat2PhyValue_F32 = DcVolt_GetBmsPhyDcVolt(eDcVoltSens_2);
	
	/********************************************* Plausibilization monitoring for VBat sense ****************************************************************************/
		
	if(fabs( DcVoltMon_Vbat1PhyValue_F32 - DcVoltMon_Vbat2PhyValue_F32 ) > DcVoltMon_VOLT_PLAUSI_THD)
	{
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_VbatPlausiBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatPlausiIndex_U8,
		TRUE,&DcVoltMon_PlausiStatus_b, DcVoltMon_FALUT_THD);
	}
	else
	{
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_VbatPlausiBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatPlausiIndex_U8,
		FALSE,&DcVoltMon_PlausiStatus_b, DcVoltMon_FALUT_THD) ;
	}

	/*********************************************** Range Monitoring for VBat sense  **********************************************************************************/
	
	if((DcVoltMon_Vbat1PhyValue_F32 < DcVoltMon_VOLT_TOOLOW_THD) || (DcVoltMon_Vbat2PhyValue_F32 < DcVoltMon_VOLT_TOOLOW_THD))
	{
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_VbatTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooLowIndex_U8,
		TRUE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD);
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_VbatTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooHighIndex_U8,
		FALSE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD);
		
	} 
	else if((DcVoltMon_Vbat1PhyValue_F32 > DcVoltMon_VOLT_TOOHIGH_THD) || (DcVoltMon_Vbat2PhyValue_F32 > DcVoltMon_VOLT_TOOHIGH_THD))
	{	
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_VbatTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooLowIndex_U8,
		FALSE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD);
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_VbatTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooHighIndex_U8,
		TRUE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD);
	}
	else
	{
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_VbatTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooLowIndex_U8,
		FALSE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD) ;
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_VbatTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_VbatTooHighIndex_U8,
		FALSE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD) ;
	}
	
	/* Check  if Both tHigh tLow monitoring in the range for High valve pressure sensor */
	if(DcVoltMon_ThighStatus_b ) 
	{
		/* Report error */ 
	    GlobalHeader_ToHighErrorBit_U32 |= (1U << eDcVoltSens_1 );
	    GlobalHeader_ToHighErrorBit_U32 |= (1U << eDcVoltSens_2 );
	}
	if(DcVoltMon_TlowStatus_b )
	{
		/* Report error */
	    GlobalHeader_ToLowErrorBit_U32 |= (1U << eDcVoltSens_1 );
	    GlobalHeader_ToLowErrorBit_U32 |= (1U << eDcVoltSens_2 );
	}	
	if(DcVoltMon_PlausiStatus_b )
	{
		/* Report error */
	    GlobalHeader_PlausiErrorBit_U32 |= (1U << eDcVoltSens_1 );
	    GlobalHeader_PlausiErrorBit_U32 |= (1U << eDcVoltSens_2 );
	}
	
	/*********************************************** Range Monitoring for LDO   ******************************************************************************************/
	
	/* Read the  DC volt physical value */
	DcVoltMon_LdoPhyValue_F32 = DcVolt_GetLdoPhyVolt(eLDOSense);
	
	if(DcVoltMon_LdoPhyValue_F32 < DcVoltMon_LDO_VOLT_TOOLOW_THD)
	{
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_LdoTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooLowIndex_U8,
		TRUE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD);
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_LdoTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooHighIndex_U8,
		FALSE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD);
		
	} 
	else if(DcVoltMon_LdoPhyValue_F32 > DcVoltMon_LDO_VOLT_TOOHIGH_THD)
	{	
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_LdoTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooLowIndex_U8,
		FALSE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD);
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_LdoTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooHighIndex_U8,
		TRUE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD);
	}
	else
	{
		/* Evaluate fault qualification */
		MovingWindow1D(DcVoltMon_LdoTooLowBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooLowIndex_U8,
		FALSE,&DcVoltMon_TlowStatus_b, DcVoltMon_FALUT_THD) ;
		
		/* Evaluate fault qualification */
        MovingWindow1D(DcVoltMon_LdoTooHighBuff_A,DcVoltMon_SIZEOFBUFF, &DcVoltMon_LdoTooHighIndex_U8,
		FALSE,&DcVoltMon_ThighStatus_b, DcVoltMon_FALUT_THD) ;
	}	
	
	/* Check  if Both tHigh tLow monitoring in the range for High valve pressure sensor */
	if(DcVoltMon_ThighStatus_b ) 
	{
		/* Report error */ 
	    GlobalHeader_ToHighErrorBit_U32 |= (1U << eLDOSense );
	}
	if(DcVoltMon_TlowStatus_b )
	{
		/* Report error */
	    GlobalHeader_ToLowErrorBit_U32 |= (1U << eLDOSense );
	}	
}


   
	


