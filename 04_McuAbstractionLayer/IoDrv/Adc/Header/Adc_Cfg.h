/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Analog Digital Converter Driver

File Name   : Adc_Cfg.h

Description : This is the ADC configuration header.

Version     : 1.0

Date        : 8 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef ADC_CFG_H_
#define ADC_CFG_H_
/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Adc_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global Macros -------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Typedefs -----------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Configuration -------------------------------------------------------------*/
/* ADC Module and Channel Configuration */
static const Adc_ConfigStruct_t ADC_Config_S[ADC_MAX_MODULES] =
{
    {
        .module = ADCA,
        .numChannels = 8,
        .ch = 
        {
            [0] =   /*eIoHwAna_AN_TPS1*/
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN11
            },

            [1] =  /*eIoHwAna_AN_TPS2*/
            {
                .socNum  = ADC_SOC_NUMBER1,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN12
            },

            [2] =   /*eIoHwAna_AN_SDST*/
            {
                .socNum  = ADC_SOC_NUMBER2,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN1
            },

            [3] =   /*eIoHwAna_TEMP_PCBA*/
            {
                .socNum  = ADC_SOC_NUMBER3,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN7
            },

            [4] =   /*eIoHwAna_KL15_sense*/
            {
                .socNum  = ADC_SOC_NUMBER4,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN4
            },

            [5] =   /*eIoHwAna_HS1_IPROP*/
            {
                .socNum  = ADC_SOC_NUMBER5,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN5
            },

            [6] =   /*eIoHwAna_HS2_SNS*/
            {
                .socNum  = ADC_SOC_NUMBER6,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN8
            },

            [7] =   /*eIoHwAna_HS3_CS*/
            {
                .socNum  = ADC_SOC_NUMBER7,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN0
            }
        }
    },

    {
        .module = ADCB,
        .numChannels = 3,
        .ch =
        {
            [0] =   /*eIoHwAna_KL30_sense2*/
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN5
            },

            [1] =   /*eIoHwAna_VBAT_EXT*/
            {
                .socNum  = ADC_SOC_NUMBER1,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN12
            },
            [2] =   /*eIoHwAna_CCS_CS*/
            {
                .socNum  = ADC_SOC_NUMBER2,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN9
            }
        }
    },

    {
        .module = ADCC,
        .numChannels = 1,
        .ch =
        {
            [0] =   /*eIoHwAna_KL30_sense1*/
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN1
            }
        }
    }

};
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif /* ADC_CFG_H_ */