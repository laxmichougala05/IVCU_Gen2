/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name: Enhanced Versatile Analog-to-Digital Converter Driver.

File Name  : Adc.c

Description: This is the ADC source file.

Version    : 1.0

Date       : 03/02/2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Standard Types Include ---------------------------------------------------------------*/
#include "Adc_Cfg.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------- Global Variables ---------------------------------------------------------------*/
uint16_t AdcResult_U16[ADC_MAX_MODULES];

/* Stores ADC-A conversion results */
uint16_t AdcAResult_U16[ADCA_CHANNELS];

/* Stores ADC-B conversion results*/
uint16_t AdcBResult_U16[ADCB_CHANNELS];

/* Stores ADC-C conversion results */
uint16_t AdcCResult_U16[ADCC_CHANNELS];

Adc_StatusType Adc_Status = ADC_IDLE;

uint16_t AdcACounter_U16 = 0;
uint16_t AdcCCounter_U16 = 0;
uint16_t AdcDcounter_U16 = 0;
uint16_t AdcEcounter_U16 = 0;

/* Pointer to ADC configuration table */
const Adc_ConfigStruct_t *Adc_Config_s = ADC_Config_S;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- ADC Initialization -------------------------------------------------------------*/

void Adc_Init(void)
{
   uint16_t i, j;
    EALLOW;
    /* Configure ADC input pins in analog mode */
    GPIO_setAnalogMode(244, GPIO_ANALOG_ENABLED);
    //GPIO_setAnalogMode(17, GPIO_ANALOG_ENABLED);

    /* Configure ADC modules */
    for(i = 0; i < ADC_MAX_MODULES; i++)
    {
        /* Enable Clock Based on Module */
        if(Adc_Config_s[i].module == ADCA_BASE)
            SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCA);
        else if(Adc_Config_s[i].module == ADCB_BASE)
            SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCB);
        else if(Adc_Config_s[i].module == ADCC_BASE)
            SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCC);
        else if(Adc_Config_s[i].module == ADCD_BASE)
            SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCD);
        else if(Adc_Config_s[i].module == ADCE_BASE)
            SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_ADCE);

        /* Configure ADC reference voltage */
        ADC_setVREF(Adc_Config_s[i].module, ADC_REFERENCE_INTERNAL, ADC_REFERENCE_3_3V);

        /* Configure ADC clock prescaler */
        ADC_setPrescaler(Adc_Config_s[i].module, ADC_CLK_DIV_4_0);

        /* Configure interrupt at end of conversion */
        ADC_setInterruptPulseMode(Adc_Config_s[i].module, ADC_PULSE_END_OF_CONV);
        
        /* Enable ADC converter */
        ADC_enableConverter(Adc_Config_s[i].module);
    }

    DEVICE_DELAY_US(1000);

    /* Configure SOC for each module */
    for(i = 0; i < ADC_MAX_MODULES; i++)
    {
        for(j = 0; j < Adc_Config_s[i].numChannels; j++)
        {
            ADC_setupSOC(Adc_Config_s[i].module,
                         Adc_Config_s[i].ch[j].socNum,
                         Adc_Config_s[i].ch[j].trigger,
                         Adc_Config_s[i].ch[j].channel,
                         80);
        }
        
        /* Interrupt linked to last SOC of that module */
        ADC_setInterruptSource(Adc_Config_s[i].module, ADC_INT_NUMBER1,
                                                       Adc_Config_s[i].ch[Adc_Config_s[i].numChannels - 1].socNum);

        /* Clear pending ADC interrupt flag */
        //ADC_clearInterruptStatus(Adc_Config_s[i].module, ADC_INT_NUMBER1);

        /* Enable ADC interrupts */ 
        ADC_enableInterrupt(Adc_Config_s[i].module, ADC_INT_NUMBER1);
    }

   /* Register ADC interrupt service routines */
    Interrupt_register(INT_ADCA1, &AdcA_ISR);
    Interrupt_register(INT_ADCB1, &AdcB_ISR);
    Interrupt_register(INT_ADCC1, &AdcC_ISR);
    
    /* Enable Interrupt */
    Interrupt_enable(INT_ADCA1);
    Interrupt_enable(INT_ADCB1);
    Interrupt_enable(INT_ADCC1);
   
    EDIS;
    Adc_Status = ADC_IDLE;
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Adc_StartConversion(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Adc_StartConversion

Description     : Starts ADC conversion for all configured ADC modules and channels.
                  This function triggers the configured SOCs (Start Of Conversion)
                  to initiate ADC sampling and conversion.

In Parameter    : N/A

Out Parameter   : N/A

In-Out Parameter: N/A

Return          : void
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    uint16_t i, j;

    for(i = 0; i < ADC_MAX_MODULES; i++)
    {
        for(j = 0; j < Adc_Config_s[i].numChannels; j++)
        {
              /* Trigger ADC SOC to start conversion for selected channel */
            ADC_forceSOC(Adc_Config_s[i].module, Adc_Config_s[i].ch[j].socNum);
        }
    }
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void AdcA_ISR(void)
{
    uint16_t i;

    for(i=0;i<ADC_Config_S[0].numChannels;i++)
    {
        AdcAResult_U16[i] = ADC_readResult(ADCARESULT_BASE, ADC_Config_S[0].ch[i].socNum);
    }
    AdcACounter_U16++;
    Adc_Status = ADC_COMPLETED;
    ADC_clearInterruptStatus(ADCA_BASE, ADC_INT_NUMBER1);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void AdcB_ISR(void)
{
    uint16_t i;

    for(i=0;i<ADC_Config_S[1].numChannels;i++)
    {
        AdcBResult_U16[i] = ADC_readResult(ADCBRESULT_BASE, ADC_Config_S[1].ch[i].socNum);
    }
    ADC_clearInterruptStatus(ADCB_BASE, ADC_INT_NUMBER1);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void AdcC_ISR(void)
{
    uint16_t i;
    AdcCResult_U16[0] =
    ADC_readResult(ADCCRESULT_BASE, ADC_SOC_NUMBER0);
    AdcCCounter_U16++;
    Adc_Status = ADC_COMPLETED;
    ADC_clearInterruptStatus(ADCC_BASE, ADC_INT_NUMBER1);
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

