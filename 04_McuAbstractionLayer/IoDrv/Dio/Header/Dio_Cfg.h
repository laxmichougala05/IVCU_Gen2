  /*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Driver

File Name   : Dio_Cfg.h

Description : This is the Dio public header.

Version     : 1.0

Date        : 27 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef DIO_CFG_H_
#define DIO_CFG_H_

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Dio_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Configurable Global Macros -----------------------------------------------------------*/
/* ==================================================
 * DIN Channel Mapping
 * ================================================== */
 
 /*inputs*/
#define DIO_CH41   41    /* eIoHwDio_DIG_RES1_DIN */

#define DIO_CH61   61    /* eIoHwDio_DIG_BRP1_DIN */
#define DIO_CH10   10    /* eIoHwDio_DIG_IND_L_DIN */
#define DIO_CH22   22    /* eIoHwDio_DIG_IND_R_DIN */
#define DIO_CH34   34    /* eIoHwDio_DIG_HIBS_DIN */
#define DIO_CH44   44    /* eIoHwDio_DIG_CHAR_WAK_DIN */
#define DIO_CH9     9    /* eIoHwDio_DIG_BRP2_DIN */
#define DIO_CH29   29    /* eIoHwDio_DIG_PARS_DIN */
#define DIO_CH253 253    /* eIoHwDio_DIG_DRV_SS_DIN */
#define DIO_CH55   55    /* eIoHwDio_DIG_REVS_DIN */
#define DIO_CH236 236    /* eIoHwDio_DIG_HAZS_DIN */

#define DIO_CH50   50    /* eIoHwDio_DIG_TRS_DIN */
#define DIO_CH52   52    /* eIoHwDio_DIG_HHREQ_DIN */
#define DIO_CH51   51    /* eIoHwDio_DIG_PWM_CCS_CP_DIN */
#define DIO_CH53   53    /* eIoHwDio_DIG_PAN_SW_DIN */
#define DIO_CH247 247    /* eIoHwDio_DIG_CRS_SS_DIN */
#define DIO_CH230 230    /* eIoHwDio_DIG_DPRF_DIN */
#define DIO_CH227 227    /* eIoHwDio_DIG_KILLS_DIN */

#define DIO_CH239      239 
#define DIO_CH251      251 
#define DIO_CH47   47   /* eIoHwDio_DIG_CH47_DOUT */


/* ================================================= 
  * DOUT Channel Mapping
  * ================================================ */
/* HS1 outputs */
#define DIO_CH62   62   /* eIoHwDio_HS1_EN1_DOUT */
#define DIO_CH63   63   /* eIoHwDio_HS1_SEL_DOUT */

/* HS2 outputs */
#define DIO_CH25   25   /* eIoHwDio_HS2_EN1_2_DOUT */
#define DIO_CH17   17   /* eIoHwDio_HS2_EN3_DOUT */
#define DIO_CH16   16   /* eIoHwDio_HS2_EN4_DOUT */
#define DIO_CH11   11   /* eIoHwDio_HS2_SEL0_DOUT */
#define DIO_CH33   33    /* eIoHwDio_HS2_SEL1_DOUT */

/* HS3 outputs */
#define DIO_CH58   58  /* eIoHwDio_HS3_IN1_DOUT */
#define DIO_CH57   57   /* eIoHwDio_HS3_IN2_DOUT */
#define DIO_CH56   56   /* eIoHwDio_HS3_IN3_DOUT */
#define DIO_CH35   35   /* eIoHwDio_HS3_IN4_DOUT */
#define DIO_CH27   27   /* eIoHwDio_HS3_SEL_DOUT */
#define DIO_CH26   26   /* eIoHwDio_HS3_SEH_DOUT */



/* HS4 outputs */
#define DIO_CH1      1   /* eIoHwDio_HS4_IN0_DOUT */
#define DIO_CH23     23  /* eIoHwDio_HS4_IN1_DOUT */

/* SPI signals */
#define DIO_CH59     59  /* eIoHwDio_SPI_HS4_CS_DOUT */
#define DIO_CH14     14   /* eIoHwDio_SPI_CLK_DOUT */
#define DIO_CH30     30   /* eIoHwDio_SPI_MOSI_DOUT */
#define DIO_CH6      6    /* eIoHwDio_SPI_MISO_DOUT */

/* LS1 outputs */
#define DIO_CH12     12   /* eIoHwDio_LS1_EN1_DOUT */
#define DIO_CH8      8    /* eIoHwDio_LS1_EN2_DOUT */
#define DIO_CH4      4    /* eIoHwDio_LS1_EN3_DOUT */
#define DIO_CH31     31   /* eIoHwDio_LS1_EN4_DOUT */
#define DIO_CH13     13   /* eIoHwDio_LS1_EN5_DOUT */
#define DIO_CH21     21   /* eIoHwDio_LS1_EN6_DOUT */
#define DIO_CH20     20   /* eIoHwDio_LS1_EN7_DOUT */



#define DIO_CH54     54    /* eIoHwDio_CAN1_nSTB */
#define DIO_CH228    228   /* eIoHwDio_CAN1_EN */
#define DIO_CH226    226   /* eIoHwDio_CAN1_nFLT */
#define DIO_CH224    224   /* eIoHwDio_CAN1_TX */
#define DIO_CH242    242   /* eIoHwDio_CAN1_RX */
#define DIO_CH2      2     /* eIoHwDio_CAN2_TX */
#define DIO_CH3      3     /* eIoHwDio_CAN2_RX */

/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------- Global Variables Declaration --------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#endif /* DIO_CFG_H_ */