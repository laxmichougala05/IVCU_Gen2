/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Hardware Driver

File Name   : IoHwDio_Ext.h

Description : This is the IohwDio Public header.

Version     : 1.00
Date        : 28 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef IOHWDIO_H_
#define IOHWDIO_H_

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Dio_Ext.h" 
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

#define IoHwDio_LOW   0U
#define IoHwDio_HIGH  1U

/*--------------------------------------------------------------------- Static Global Macros --------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */







typedef enum
{
     eIoHwDio_DIG_RES1_DIN,
	
	 eIoHwDio_DIG_BRP1_DIN,
	 eIoHwDio_DIG_IND_L_DIN,
	 eIoHwDio_DIG_IND_R_DIN,
	 eIoHwDio_DIG_HIBS_DIN,
	 eIoHwDio_DIG_CHAR_WAK_DIN,
	 eIoHwDio_DIG_BRP2_DIN,
	 eIoHwDio_DIG_PARS_DIN,
	 eIoHwDio_DIG_DRV_SS_DIN,
	 eIoHwDio_DIG_REVS_DIN,
	 eIoHwDio_DIG_HAZS_DIN,
	
	 eIoHwDio_DIG_TRS_DIN,
	 eIoHwDio_DIG_HHREQ_DIN,
	 eIoHwDio_DIG_PWM_CCS_CP_DIN,
	 eIoHwDio_DIG_PAN_SW_DIN,
	 eIoHwDio_DIG_CRS_SS_DIN,
	 eIoHwDio_DIG_DPRF_DIN,
	 eIoHwDio_DIG_KILLS_DIN,
    

    /* HS1 outputs */
    eIoHwDio_HS1_IN1_DOUT,
    eIoHwDio_HS1_IN2_DOUT,
   
    /* HS2 outputs */
    eIoHwDio_HS2_EN1_2_DOUT,
    eIoHwDio_HS2_EN3_DOUT,
    eIoHwDio_HS2_EN4_DOUT,
    eIoHwDio_HS2_SEL0_DOUT,
    eIoHwDio_HS2_SEL1_DOUT,

    /* HS3 outputs */
    eIoHwDio_HS3_IN1_DOUT,
    eIoHwDio_HS3_IN2_DOUT,
    eIoHwDio_HS3_IN3_DOUT,
    eIoHwDio_HS3_IN4_DOUT,
    eIoHwDio_HS3_SEL_DOUT,
    eIoHwDio_HS3_SEH_DOUT,

     /* HS4 outputs */
    eIoHwDio_HS4_IN0_DOUT,
    eIoHwDio_HS4_IN1_DOUT,


    /* SPI signals */
    eIoHwDio_SPI_HS4_CS_DOUT,
    eIoHwDio_SPI_CLK_DOUT,
    eIoHwDio_SPI_MOSI_DOUT,
    eIoHwDio_SPI_MISO_DOUT,


    /* LS1 outputs */
    eIoHwDio_LS1_EN1_DOUT,
    eIoHwDio_LS1_EN2_DOUT,
    eIoHwDio_LS1_EN3_DOUT,
    eIoHwDio_LS1_EN4_DOUT,
    eIoHwDio_LS1_EN5_DOUT,
    eIoHwDio_LS1_EN6_DOUT,
    eIoHwDio_LS1_EN7_DOUT,

    eIoHwDio_DigitalSensors

}eIoHwDio_DigitalSensor;

typedef enum
{
   
    eIoHwDio_HS4_OUT10 = eIoHwDio_DigitalSensors,
    eIoHwDio_HS4_OUT11,
    eIoHwDio_HS4_OUT12,
    eIoHwDio_HS4_OUT13,
    eIoHwDio_HS4_OUT14,
    eIoHwDio_HS4_OUT15,
    eIoHwDio_HS4_OUT16,
    eIoHwDio_HS4_OUT17,
    eIoHwDio_Output
 
}eIoHwDio_DigitalSnr;

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/
/* Read the value of a specified digital input channel */
uint8_t IoHwDio_Read(uint16_t ChannelId);
/* Write a value to a specified digital output channel */
void  IoHwDio_Write(uint16_t ChannelId, uint8_t value);

void IoHwDio_Proc(void);

#endif /* IOHWDIO_H_ */
