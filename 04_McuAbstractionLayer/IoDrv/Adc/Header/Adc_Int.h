/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: Enhanced Versatile Analog-to-Digital Converter Driver.

File Name  : Adc_Int.h

Description: This is the Ana public header.

Version    : 1.0

Date       : 03/02/2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef ADC_INT_H_
#define ADC_INT_H_

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Adc_Ext.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Configurable Global Macros -----------------------------------------------------------*/

static const Adc_ConfigStruct_t ADC_Config_S[ADC_MAX_MODULES] =
{
    {
        .module = ADCA,
        .numChannels = 8,
        .ch =
        {
            [0]=
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN11
            },

            [1]=
            {
                .socNum  = ADC_SOC_NUMBER1,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN12
            },

            [2]=
            {
                .socNum  = ADC_SOC_NUMBER2,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN7
            },

            [3]=
            {
                .socNum  = ADC_SOC_NUMBER3,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN4
            },

            [4]=
            {
                .socNum  = ADC_SOC_NUMBER4,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN8
            },

            [5]=
            {
                .socNum  = ADC_SOC_NUMBER5,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN0
            },

            [6]=
            {
                .socNum  = ADC_SOC_NUMBER6,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN1
            },

            [7]=
            {
                .socNum  = ADC_SOC_NUMBER7,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN3
            }
              
            
        }  
    },
    {
        .module = ADCB,
        .numChannels = 2,
        .ch =
        {
            [0]=
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_EPWM2_SOCA,
                .channel = ADC_CH_ADCIN5
            },
            [1]=
            {
                .socNum  = ADC_SOC_NUMBER1,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN12
            }
        }  
    },
    {
        .module = ADCC,
        .numChannels = 1,
        .ch =
        {
            [0]=
            {
                .socNum  = ADC_SOC_NUMBER0,
                .trigger = ADC_TRIGGER_SW_ONLY,
                .channel = ADC_CH_ADCIN1
            }
             
        }  
    }
    
   
};


#endif /* ADC_INT_H_ */