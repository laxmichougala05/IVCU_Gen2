/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Hardware  Driver

File Name   : IoHwDio_Int.h

Description : This is the IoHwDio private header.

Version     : 1.00
Date        : 28 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef IOHWDIO_INT_H_
#define IOHWDIO_INT_H_

/*------------------------------------------------------------- Import Module Include Section -------------------------------------------------------------*/
#include "IoHwDio_Ext.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/




uint8_t IoHwDio_DIG_RES1_DIN_U8          = 0U;

uint8_t IoHwDio_DIG_BRP1_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_IND_L_DIN_U8         = 0U;
uint8_t IoHwDio_DIG_IND_R_DIN_U8         = 0U;
uint8_t IoHwDio_DIG_HIBS_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_CHAR_WAK_DIN_U8      = 0U;
uint8_t IoHwDio_DIG_BRP2_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_PARS_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_DRV_SS_DIN_U8        = 0U;
uint8_t IoHwDio_DIG_REVS_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_HAZS_DIN_U8          = 0U;

uint8_t IoHwDio_DIG_TRS_DIN_U8           = 0U;
uint8_t IoHwDio_DIG_HHREQ_DIN_U8         = 0U;
uint8_t IoHwDio_DIG_PWM_CCS_CP_DIN_U8    = 0U;
uint8_t IoHwDio_DIG_PAN_SW_DIN_U8        = 0U;
uint8_t IoHwDio_DIG_CRS_SS_DIN_U8        = 0U;
uint8_t IoHwDio_DIG_DPRF_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_KILLS_DIN_U8         = 0U;


/*------------------------------------------------------*/
/*               Digital Outputs - Initialized to 0     */
/*------------------------------------------------------*/
uint8_t IoHwDio_HS1_IN1_DOUT_U8      = 0U;
uint8_t IoHwDio_HS1_IN2_DOUT_U8      = 0U;


uint8_t IoHwDio_HS2_EN1_2_DOUT_U8    = 0U;
uint8_t IoHwDio_HS2_EN3_DOUT_U8      = 0U;
uint8_t IoHwDio_HS2_EN4_DOUT_U8      = 0U;
int8_t IoHwDio_HS2_SEL0_DOUT_U8     = 0U;
uint8_t IoHwDio_HS2_SEL1_DOUT_U8     = 0U;

uint8_t IoHwDio_HS3_IN1_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_IN2_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_IN3_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_IN4_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_SEL_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_SEH_DOUT_U8      = 0U;

uint8_t IoHwDio_HS4_IN0_DOUT_U8     = 0U;
uint8_t IoHwDio_HS4_IN1_DOUT_U8     = 0U;
uint8_t IoHwDio_SPI_HS4_CS_DOUT_U8  = 0U;
uint8_t IoHwDio_SPI_CLK_DOUT_U8     = 0U;
uint8_t IoHwDio_SPI_MOSI_DOUT_U8    = 0U;
uint8_t IoHwDio_SPI_MISO_DOUT_U8    = 0U;

uint8_t IoHwDio_LS1_EN1_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN2_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN3_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN4_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN5_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN6_DOUT_U8     = 0U;
uint8_t IoHwDio_LS1_EN7_DOUT_U8     = 0U;








/*------------------------------------------------------------------------ Local Macros -------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Local Typedefs ------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
//uint16_t IoHwDio_ChaMappingConfig[eIoHwDio_DigitalSensors];

uint16_t IoHwDio_ChaMappingConfig[eIoHwDio_DigitalSensors] =
{
    DIO_CH41,

    DIO_CH61,  
    DIO_CH10,  
    DIO_CH22, 
    DIO_CH34,
    DIO_CH44, 
    DIO_CH9,
    DIO_CH29,
    DIO_CH253,
    DIO_CH55,
    DIO_CH236,

    DIO_CH50,
    DIO_CH52,
    DIO_CH51,
    DIO_CH53,
    DIO_CH247,
    DIO_CH230,
    DIO_CH227,

    
    
   
    DIO_CH62,  
    DIO_CH63, 

    DIO_CH25,  
    DIO_CH17,  
    DIO_CH16,   
    DIO_CH11,  
    DIO_CH33,  

    DIO_CH58,  
    DIO_CH57,   
    DIO_CH56,  
    DIO_CH35,  
    DIO_CH27,
    DIO_CH26,

    DIO_CH1,
    DIO_CH23,
    DIO_CH59,
    DIO_CH14,
    DIO_CH30,
    DIO_CH6,

    DIO_CH12,
    DIO_CH8,
    DIO_CH4,
    DIO_CH31,
    DIO_CH13,
    DIO_CH21,
    DIO_CH20

   

    

};

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */


/*------------------------------------------------------------------- Static Function Declarations --------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#endif /* IOHWDIO_INT_H_ */
