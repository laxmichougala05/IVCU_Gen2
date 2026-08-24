/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Analog  Input Output Hardware  Driver

File Name   : IoHwAna.c

Description : This is the IoHwAna source file.

Version     : 1.0

Date        : 8 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "IoHwAna_Cfg.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void IoHwAna_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : IoHwAna_Init

Description     : Initializes the analog input hardware driver.This function sets up the ADC result buffers for all configured ADC groups
                 and prepares the internal data structures for reading analog sensor values.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : N/A

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint16_t i;
    for (i = 0; i < eIoHwAna_NumAnaSensor; i++)
    {
        IoHwAna_Value_U16[i] = 0U;
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void IoHwAna_Proc(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Function Name   : IoHwAna_Proc

Description     : Periodically processes the analog input hardware driver.
                 This function checks the status of all configured ADC groups, triggers new conversions
                 if a group is idle or completed, and ensures continuous scanning of analog signals.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : N/A

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint16_t i;

   switch (Adc_Status)
    {
        case ADC_IDLE:
            /* ADC is idle, start a new conversion for all configured channels */
            Adc_StartConversion();
            break;

        case ADC_BUSY:
            /* ADC conversion is in progress, wait until it completes */
            break;

        case ADC_COMPLETED:
            /* Copy the latest ADC conversion results to the application buffer */
            for(i = 0; i < eIoHwAna_NumAnaSensor; i++)
            {
                /* Read the result from the corresponding ADC module */
                switch(ChaIndexSensorsConfig[i].module)
                {
                    case ADCA:
                        /* Copy ADCA channel result */
                        IoHwAna_Value_U16[i] = AdcAResult_U16[ChaIndexSensorsConfig[i].channelIndex];
                        break;

                    case ADCB:
                        /* Copy ADCB channel result */
                        IoHwAna_Value_U16[i] = AdcBResult_U16[ChaIndexSensorsConfig[i].channelIndex];
                        break;

                    case ADCC:
                        /* Copy ADCC channel result */
                        IoHwAna_Value_U16[i] = AdcCResult_U16[ChaIndexSensorsConfig[i].channelIndex];
                        break;

                    default:
                        /* Invalid ADC module configuration */
                        break;
                }
            }

            /* Set ADC status to idle to start the next software-triggered conversion */
            Adc_Status = ADC_IDLE;
            break;

        default:
            /* Invalid ADC driver state */
            break;
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void IoHwAna_GetValue(eIoHwAnaSensorType sensor, uint16_t *value)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : IoHwAna_GetValue

Description     : Retrieves the latest converted value of a specified analog signal.
                  The function accesses the internal ADC result buffer and returns the value corresponding
                  to the requested signal ID.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : N/A

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
     /* Return signal value from buffer (if valid) */
    if ((sensor < eIoHwAna_NumAnaSensor) && (value != NULL))
    {
        *value = IoHwAna_Value_U16[sensor];
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/













