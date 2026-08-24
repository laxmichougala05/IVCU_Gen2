/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : IO Hardware Analog Driver

File Name   : IoHwAna_Cfg.h

Description : This is the IoHwAna configuration header.

Version     : 1.0

Date        : 8 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "IoHwAna_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global Macros -------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs ------------------------------------------------------------------*/
/* Analog Sensor Configuration List */
typedef enum
{
    eIoHwAna_AN_TPS1 = 0,  /*ADCIN11 (ADCA)*/
    eIoHwAna_AN_TPS2,      /*ADCIN12 (ADCA)*/
    eIoHwAna_AN_SDST,      /*ADCIN1  (ADCA)*/
    eIoHwAna_TEMP_PCBA,    /*ADCIN7  (ADCA)*/
    eIoHwAna_KL15_sense,   /*ADCIN4  (ADCA)*/
    eIoHwAna_HS1_IPROP,     /*ADCIN5  (ADCA)*/
    eIoHwAna_HS2_SNS,      /*ADCIN8  (ADCA)*/
    eIoHwAna_HS3_CS,       /*ADCIN0  (ADCA)*/

    eIoHwAna_KL30_sense2,  /*ADCIN5  (ADCB)*/
    eIoHwAna_VBAT_EXT,     /*ADCIN12  (ADCB)*/
    eIoHwAna_CCS_CS,       /*ADCIN9  (ADCB)*/

    eIoHwAna_KL30_sense1,  /*ADCIN1 (ADCc)*/

    eIoHwAna_NumAnaSensor

} eIoHwAnaSensorType;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------- Global Variables Declaration --------------------------------------------------------------*/
/* Data buffer to capture measured values */
uint16_t IoHwAna_Value_U16[eIoHwAna_NumAnaSensor];
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Configuration -------------------------------------------------------------*/
/* ADC Channel Mapping Configuration */
IoHwAna_AdcChannelConfigType ChaIndexSensorsConfig[eIoHwAna_NumAnaSensor] =
{
    {ADCA, 0U},  /*eIoHwAna_AN_TPS1*/
    {ADCA, 1U},  /*eIoHwAna_AN_TPS2*/
    {ADCA, 2U},  /*eIoHwAna_AN_SDST*/
    {ADCA, 3U},  /*eIoHwAna_TEMP_PCBA*/
    {ADCA, 4U},  /*eIoHwAna_KL15_sense*/
    {ADCA, 5U},  /*eIoHwAna_HS1_IPROP*/
    {ADCA, 6U},  /*eIoHwAna_HS2_SNS*/
    {ADCA, 7U},  /*eIoHwAna_HS3_CS*/

    {ADCB, 0U},  /*eIoHwAna_KL30_sense2*/
    {ADCB, 1U},  /*eIoHwAna_VBAT_EXT*/
    {ADCB, 2U},  /*eIoHwAna_CCS_CS*/


    {ADCC, 0U}   /*eIoHwAna_KL30_sense1*/

};
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------- Global Function Declaration --------------------------------------------------------*/
/* Gets the latest ADC value for a specific analog signal */
void IoHwAna_GetValue(eIoHwAnaSensorType sensor, uint16_t *value);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

