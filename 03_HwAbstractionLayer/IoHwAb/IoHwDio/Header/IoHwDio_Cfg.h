/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Digital Input Output Hardware Driver

File Name   : IoHwDio_Cfg.h

Description : This is the IohwDio Public header.

Version     : 1.00
Date        : 28 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef IOHWDIO_CFG_H_
#define IOHWDIO_CFG_H_

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Dio_Cfg.h" 
#include "IoHwDio_Int.h"
#include "HighSideDriver_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global Macros -------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/
typedef enum
{   /*inputs*/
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
    eIoHwDio_DIG_PASS_DIN,
    eIoHwDio_DIG_CHAR_S2_SW_DIN,

    eIoHwDio_DIG_FLT_DOUT,

    /* HS1 outputs */
    eIoHwDio_DIG_HBR1_DOUT,
    eIoHwDio_DIG_HBR2_DOUT,
    
    /* HS2 outputs */
    eIoHwDio_DIG_HI_BEAM_DOUT,
    eIoHwDio_DIG_LO_BEAM_DOUT,
    eIoHwDio_DIG_EN_MCU_DCDC_DOUT,
    eIoHwDio_HS2_SEL0_DOUT,
    eIoHwDio_HS2_SEL1_DOUT,

    /* HS3 outputs */
    eIoHwDio_DIG_PAR_L_DOUT,
    eIoHwDio_DIG_BR_L_DOUT,
    eIoHwDio_DIG_PRE_RLY_DOUT,
    eIoHwDio_DIG_DIS_RLY_DOUT,
    eIoHwDio_HS3_SEL_DOUT,
    eIoHwDio_HS3_SEH_DOUT,

    /* HS4 outputs */
    eIoHwDio_DIG_LHMS1_DOUT,
    eIoHwDio_DIG_LHMS2_DOUT,

    /* LS1 outputs */
    eIoHwDio_DIG_INS_HI_BEAM_DOUT,
    eIoHwDio_DIG_INS_L_IND_DOUT,
    eIoHwDio_DIG_INS_R_IND_DOUT,
    eIoHwDio_DIG_MAIN_RLY_DOUT,
    eIoHwDio_DIG_BUZZER_DOUT,
    eIoHwDio_DIG_SEAT_LOCK_DOUT,
    eIoHwDio_DIG_FAN_RLY_DOUT,

    eIoHwDio_DigitalSensors

}eIoHwDio_DigitalSensor;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/
typedef enum
{
    eIoHwDio_DIG_FL_INDL_DOUT = eIoHwDio_DigitalSensors,
    eIoHwDio_DIG_FR_INDL_DOUT,
    eIoHwDio_DIG_RL_INDL_DOUT,
    eIoHwDio_DIG_RR_INDL_DOUT,
    eIoHwDio_DIG_LIC_P_DOUT,
    eIoHwDio_DIG_TAIL_L_DOUT,
    eIoHwDio_DIG_BMS1_WAK_DOUT,
    eIoHwDio_DIG_BMS2_WAK_DOUT,
    
    eIoHwDio_Output
 
}eIoHwDio_DigitalSnr;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------- Global Variables Declaration --------------------------------------------------------------*/

/*------------------------------------------------------*/
/*               Digital inputs - Initialized to 0     */
/*------------------------------------------------------*/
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
uint8_t IoHwDio_DIG_PASS_DIN_U8          = 0U;
uint8_t IoHwDio_DIG_CHAR_S2_SW_DIN_U8    = 0U;

uint8_t IoHwDio_DIG_FLT_DOUT_U8        = 0U;




/*------------------------------------------------------*/
/*               Digital Outputs - Initialized to 0     */
/*------------------------------------------------------*/

uint8_t IoHwDio_DIG_HBR1_DOUT_U8      = 0U;
uint8_t IoHwDio_DIG_HBR2_DOUT_U8      = 0U;

uint8_t IoHwDio_DIG_HI_BEAM_DOUT_U8      = 0U;
uint8_t IoHwDio_DIG_LO_BEAM_DOUT_U8      = 0U;
uint8_t IoHwDio_DIG_EN_MCU_DCDC_DOUT_U8  = 0U;
int8_t IoHwDio_HS2_SEL0_DOUT_U8          = 0U;
uint8_t IoHwDio_HS2_SEL1_DOUT_U8         = 0U;

uint8_t IoHwDio_DIG_PAR_L_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_BR_L_DOUT_U8         = 0U;
uint8_t IoHwDio_DIG_PRE_RLY_DOUT_U8      = 0U;
uint8_t IoHwDio_DIG_DIS_RLY_DOUT_U8      = 0U;
uint8_t IoHwDio_HS3_SEL_DOUT_U8          = 0U;
uint8_t IoHwDio_HS3_SEH_DOUT_U8          = 0U;

uint8_t IoHwDio_DIG_LHMS1_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_LHMS2_DOUT_U8     = 0U;

uint8_t IoHwDio_SPI_HS4_CS_DOUT_U8  = 0U;
uint8_t IoHwDio_SPI_CLK_DOUT_U8     = 0U;
uint8_t IoHwDio_SPI_MOSI_DOUT_U8    = 0U;
uint8_t IoHwDio_SPI_MISO_DOUT_U8    = 0U;

uint8_t IoHwDio_DIG_INS_HI_BEAM_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_INS_L_IND_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_INS_R_IND_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_MAIN_RLY_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_BUZZER_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_SEAT_LOCK_DOUT_U8     = 0U;
uint8_t IoHwDio_DIG_FAN_RLY_DOUT_U8     = 0U;

uint8_t IoHwDio_DIG_FL_INDL_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_FR_INDL_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_RL_INDL_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_RR_INDL_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_LIC_P_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_TAIL_L_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_BMS1_WAK_DOUT_U8        = 0U;
uint8_t IoHwDio_DIG_BMS2_WAK_DOUT_U8        = 0U;





/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Configuration -------------------------------------------------------------*/

uint16_t IoHwDio_ChaMappingConfig[eIoHwDio_DigitalSensors] =
{
    /*inputs*/
    DIO_CH41,   /* [IoHwDio_DIG_RES1_DIN_U8] */
    DIO_CH61,   /* [IoHwDio_DIG_BRP1_DIN_U8] */
    DIO_CH10,   /* [IoHwDio_DIG_IND_L_DIN_U8] */
    DIO_CH22,   /* [IoHwDio_DIG_IND_R_DIN_U8] */
    DIO_CH34,   /* [IoHwDio_DIG_HIBS_DIN_U8] */
    DIO_CH44,   /* [IoHwDio_DIG_CHAR_WAK_DIN_U8] */
    DIO_CH9,    /* [IoHwDio_DIG_BRP2_DIN_U8] */
    DIO_CH29,   /* [IoHwDio_DIG_PARS_DIN_U8] */
    DIO_CH253,  /* [IoHwDio_DIG_DRV_SS_DIN_U8] */
    DIO_CH55,   /* [IoHwDio_DIG_REVS_DIN_U8] */
    DIO_CH236,  /* [IoHwDio_DIG_HAZS_DIN_U8] */

    DIO_CH50,   /* [IoHwDio_DIG_TRS_DIN_U8] */
    DIO_CH52,   /* [IoHwDio_DIG_HHREQ_DIN_U8] */
    DIO_CH51,   /* [IoHwDio_DIG_PWM_CCS_CP_DIN_U8] */
    DIO_CH53,   /* [IoHwDio_DIG_PAN_SW_DIN_U8] */
    DIO_CH247,  /* [IoHwDio_DIG_CRS_SS_DIN_U8] */
    DIO_CH230,  /* [IoHwDio_DIG_DPRF_DIN_U8] */
    DIO_CH227,  /* [IoHwDio_DIG_KILLS_DIN_U8] */

    DIO_CH239,
    DIO_CH251,

      /*HS FLT*/
    DIO_CH47,  /* [IoHwDio_DIG_FLT_DOUT_U8] */

   
    /*HS1 outputs*/
    DIO_CH62,   /* [IoHwDio_DIG_HBR1_DOUT_U8] */
    DIO_CH63,   /* [IoHwDio_DIG_HBR2_DOUT_U8] */

    /*HS2 outputs*/
    DIO_CH25,   /* [IoHwDio_DIG_HI_BEAM_DOUT_U8] */
    DIO_CH17,   /* [IoHwDio_DIG_LO_BEAM_DOUT_U8] */
    DIO_CH16,   /* [IoHwDio_EN_MCU_DCDC_DOUT_U8] */
    DIO_CH11,   /* [IoHwDio_HS2_SEL0_DOUT_U8] */
    DIO_CH33,   /* [IoHwDio_HS2_SEL1_DOUT_U8] */

    /*HS3 outputs*/
    DIO_CH58,   /* [IoHwDio_DIG_PAR_L_DOUT_U8] */
    DIO_CH57,   /* [IoHwDio_DIG_BR_L_DOUT_U8] */
    DIO_CH56,   /* [IoHwDio_DIG_PRE_RLY_DOUT_U8] */
    DIO_CH35,   /* [IoHwDio_DIG_DIS_RLY_DOUT_U8] */
    DIO_CH27,   /* [IoHwDio_HS3_SEL_DOUT_U8] */
    DIO_CH26,   /* [IoHwDio_HS3_SEH_DOUT_U8] */
    
    /*HS4 outputs*/
    DIO_CH1,    /* [IoHwDio_DIG_LHMS1_DOUT_U8] */
    DIO_CH23,   /* [IoHwDio_DIG_LHMS2_DOUT_U8] */

    /*LS1 outputs*/
    DIO_CH12,   /* [IoHwDio_DIG_INS_HI_BEAM_DOUT_U8] */
    DIO_CH8,    /* [IoHwDio_DIG_INS_L_IND_DOUT_U8] */
    DIO_CH4,    /* [IoHwDio_DIG_INS_R_IND_DOUT_U8] */
    DIO_CH31,   /* [IoHwDio_DIG_MAIN_RLY_DOUT_U8] */
    DIO_CH13,   /* [IoHwDio_DIG_BUZZER_DOUT_U8] */
    DIO_CH21,   /* [IoHwDio_DIG_SEAT_LOCK_U8] */
    DIO_CH20,   /* [IoHwDio_DIG_RLY_DOUT_U8] */

};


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

    IoHwDio_DIG_PASS_DIN_U8       = IoHwDio_Read(eIoHwDio_DIG_PASS_DIN);
    IoHwDio_DIG_CHAR_S2_SW_DIN_U8 = IoHwDio_Read(eIoHwDio_DIG_CHAR_S2_SW_DIN);

    IoHwDio_DIG_FLT_DOUT_U8       = IoHwDio_Read(eIoHwDio_DIG_FLT_DOUT);

    /* DOUT Signals */
      
    /*HS1 outputs*/
    IoHwDio_Write(eIoHwDio_DIG_HBR1_DOUT,           IoHwDio_DIG_HBR1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_HBR2_DOUT,           IoHwDio_DIG_HBR2_DOUT_U8);

    /*HS2 outputs*/
    IoHwDio_Write(eIoHwDio_DIG_HI_BEAM_DOUT,        IoHwDio_DIG_HI_BEAM_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_LO_BEAM_DOUT,        IoHwDio_DIG_LO_BEAM_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_EN_MCU_DCDC_DOUT,    IoHwDio_DIG_EN_MCU_DCDC_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_SEL0_DOUT,           IoHwDio_HS2_SEL0_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS2_SEL1_DOUT,           IoHwDio_HS2_SEL1_DOUT_U8);

    /*HS3 outputs*/
    IoHwDio_Write(eIoHwDio_DIG_PAR_L_DOUT,          IoHwDio_DIG_PAR_L_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_BR_L_DOUT,           IoHwDio_DIG_BR_L_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_PRE_RLY_DOUT,        IoHwDio_DIG_PRE_RLY_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_DIS_RLY_DOUT,        IoHwDio_DIG_DIS_RLY_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_SEL_DOUT,            IoHwDio_HS3_SEL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_HS3_SEH_DOUT,            IoHwDio_HS3_SEH_DOUT_U8);
    
    /*HS4 outputs*/
    IoHwDio_Write(eIoHwDio_DIG_LHMS1_DOUT,          IoHwDio_DIG_LHMS1_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_LHMS2_DOUT,          IoHwDio_DIG_LHMS2_DOUT_U8);
    

    

    /*high*/
    IoHwDio_Write(eIoHwDio_DIG_FL_INDL_DOUT,        IoHwDio_DIG_FL_INDL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_FR_INDL_DOUT,        IoHwDio_DIG_FR_INDL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_RL_INDL_DOUT,        IoHwDio_DIG_RL_INDL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_RR_INDL_DOUT,        IoHwDio_DIG_RR_INDL_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_LIC_P_DOUT,          IoHwDio_DIG_LIC_P_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_TAIL_L_DOUT,         IoHwDio_DIG_TAIL_L_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_BMS1_WAK_DOUT,       IoHwDio_DIG_BMS1_WAK_DOUT_U8);
    //IoHwDio_Write(eIoHwDio_DIG_BMS2_WAK_DOUT,       IoHwDio_DIG_BMS2_WAK_DOUT_U8);
    IoHwDio_Write(channelType, on_off);
   
    IoHwDio_Write(eIoHwDio_DIG_INS_HI_BEAM_DOUT,    IoHwDio_DIG_INS_HI_BEAM_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_INS_L_IND_DOUT,      IoHwDio_DIG_INS_L_IND_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_INS_R_IND_DOUT,      IoHwDio_DIG_INS_R_IND_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_MAIN_RLY_DOUT,       IoHwDio_DIG_MAIN_RLY_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_BUZZER_DOUT,         IoHwDio_DIG_BUZZER_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_SEAT_LOCK_DOUT,      IoHwDio_DIG_SEAT_LOCK_DOUT_U8);
    IoHwDio_Write(eIoHwDio_DIG_FAN_RLY_DOUT,        IoHwDio_DIG_FAN_RLY_DOUT_U8);
    
 }

#endif /* IOHWDIO_CFG_H_ */

