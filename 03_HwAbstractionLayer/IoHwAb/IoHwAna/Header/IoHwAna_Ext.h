/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : IO Hardware Analog Driver

File Name   : IoHwAna_Ext.h

Description : This is the IoHwAna public header.

Version     : 1.0

Date        : 8 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef IOHWANA_EXT_H_
#define IOHWANA_EXT_H_

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Adc_Ext.h" 
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* Analog Sensors List */
typedef enum
{
    eIoHwAna_AN_TPS1 = 0,     
    eIoHwAna_AN_TPS2,
    eIoHwAna_TEMP_PCBA,
    eIoHwAna_KL15_sense,
    eIoHwAna_KL30_sense1,
    eIoHwAna_KL30_sense2,
    eIoHwAna_HS2_SNS,
    eIoHwAna_HS3_CS,

    eIoHwAna_AN_SDST,
    eIoHwAna_CCS_CS,
    eIoHwAna_VBAT_EXT,

    eIoHwAna_NumAnaSensor

}eIoHwAnaSensorType;

#define IoHwAna_ADC_VREF (5.0F)
#define IoHwAna_ADC_MAX_COUNT (4095.0F)
 

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/
/* Initializes all Analog Inputs and ADC hardware */
void IoHwAna_Init(void);


/* Periodic processing to read ADC values */
void IoHwAna_Proc(void);

/* Gets the latest ADC value for a specific analog signal */
void IoHwAdc_GetValue(eIoHwAnaSensorType sensor, uint16_t *value);

#endif /* IOHWANA_H_EXT */