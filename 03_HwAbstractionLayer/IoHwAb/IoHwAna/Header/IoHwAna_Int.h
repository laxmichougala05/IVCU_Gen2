/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Analog Input Output Hardware Driver

File Name   : IoHwAna_Int.h

Description : This is the IoHwAna private header.

Version     : 1.00
Date        : 8 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#ifndef IOHWANA_INT_H_
#define IOHWANA_INT_H_

/*------------------------------------------------------------- Import Module Include Section -------------------------------------------------------------*/
#include "IoHwAna_Ext.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

//extern uint16_t AdcResult_U16[ADC_MAX_MODULES][ADC_CHANNELS_PER_MOD];
extern uint16_t AdcAResult_U16[ADCA_CHANNELS];
extern uint16_t AdcBResult_U16[ADCB_CHANNELS];
extern uint16_t AdcCResult_U16[ADCC_CHANNELS]; 
extern Adc_StatusType Adc_Status;

typedef struct
{
    ADC_Modules module;
    uint16_t channel;

} IoHwAna_AdcChannelConfigType;


IoHwAna_AdcChannelConfigType ChaIndexSensorsConfig[eIoHwAna_NumAnaSensor] =
{

    {ADCA, 0U},
    {ADCA, 1U},
    {ADCA, 2U},
    {ADCA, 3U},
    {ADCA, 4U},
    {ADCA, 5U},
    {ADCA, 6U},
    {ADCA, 7U},

    {ADCB, 0U},
    {ADCB, 1U},

    {ADCC, 0U}

};


// uint16_t ChaIndexSensorsConfig_U16[eIoHwAna_NumAnaSensors] =
// {
//     0U,
//     1U,
//     2U,
//     3U,
//     4U,
//     5U,
//     6U,
//     7U,
//     8U,
//     9U,
//     10U,
//     11U
   
    
// };

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/*------------------------------------------------------------------- Static Function Declarations --------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif /* IOHWANA_INT_H_ */



