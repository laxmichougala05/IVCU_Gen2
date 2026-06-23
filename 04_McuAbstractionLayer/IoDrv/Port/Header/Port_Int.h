/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Port Input Output Configuration

File Name   : Port_Int.h

Description : This is the Port private header.

Version     : 1.0

Date        : 23 January 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef PORT_INT_H_
#define PORT_INT_H_

/*------------------------------------------------------------- Import Module Include Section -------------------------------------------------------------*/
#include "Port_Ext.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/
#define PORT_NUMBER_OF_PINS 44

/*------------------------------------------------------------------------ Local Macros -------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Local Typedefs ------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*---------------------------------------------------------Static Global Variable Definitions -------------------------------------------------------------*/


/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */







/* Array holding the configuration for each individual pin, including direction, pintype, output state settings  */
static const Port_PinConfigStruct_t Port_PinConfig_S[PORT_NUMBER_OF_PINS] =
{

    [0] =
    {
        /* eIoHwDio_DIG_RES1_DIN */
        .idx        = 41,
        .pinConfig  = GPIO_41_GPIO41,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [1] =
    {
        /* eIoHwDio_DIG_BRP1_DIN */
        .idx        = 61,
        .pinConfig  = GPIO_61_GPIO61,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [2] =
    {
        /* eIoHwDio_DIG_IND_L_DIN */
        .idx        = 10,
        .pinConfig  = GPIO_10_GPIO10,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [3] =
    {
        /* eIoHwDio_DIG_IND_R_DIN */
        .idx        = 22,
        .pinConfig  = GPIO_22_GPIO22,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [4] =
    {
        /* eIoHwDio_DIG_HIBS_DIN */
        .idx        = 34,
        .pinConfig  = GPIO_34_GPIO34,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [5] =
    {
        /* eIoHwDio_DIG_CHAR_WAK_DIN */
        .idx        = 44,
        .pinConfig  = GPIO_44_GPIO44,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [6] =
    {
        /* eIoHwDio_DIG_BRP2_DIN */
        .idx        = 9,
        .pinConfig  = GPIO_9_GPIO9,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [7] =
    {
        /* eIoHwDio_DIG_PARS_DIN */
        .idx        = 29,
        .pinConfig  = GPIO_29_GPIO29,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [8] =
    {
        /* eIoHwDio_DIG_DRV_SS_DIN */
        .idx        = 253,
        .pinConfig  = GPIO_253_GPIO253,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [9] =
    {
        /* eIoHwDio_DIG_REVS_DIN */
        .idx        = 55,
        .pinConfig  = GPIO_55_GPIO55,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [10] =
    {
        /* eIoHwDio_DIG_HAZS_DIN */
        .idx        = 236,
        .pinConfig  = GPIO_236_GPIO236,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [11] =
    {
        /* eIoHwDio_DIG_TRS_DIN */
        .idx        = 50,
        .pinConfig  = GPIO_50_GPIO50,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [12] =
    {
        /* eIoHwDio_DIG_HHREQ_DIN */
        .idx        = 52,
        .pinConfig  = GPIO_52_GPIO52,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [13] =
    {
        /* eIoHwDio_DIG_PWM_CCS_CP_DIN */
        .idx        = 51,
        .pinConfig  = GPIO_51_GPIO51,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [14] =
    {
        /* eIoHwDio_DIG_PAN_SW_DIN */
        .idx        = 53,
        .pinConfig  = GPIO_53_GPIO53,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_STD,
    },

    [15] =
    {
        /* eIoHwDio_DIG_CRS_SS_DIN */
        .idx        = 247,
        .pinConfig  = GPIO_247_GPIO247,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [16] =
    {
        /* eIoHwDio_DIG_DPRF_DIN */
        .idx        = 230,
        .pinConfig  = GPIO_230_GPIO230,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

    [17] =
    {
        /* eIoHwDio_DIG_KILLS_DIN */
        .idx        = 227,
        .pinConfig  = GPIO_227_GPIO227,
        .direction  = GPIO_DIR_MODE_IN,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },
    [18] =
    {   /* eIoHwDio_HS1_IN1_DOUT */
        .idx        = 62,
        .pinConfig  = GPIO_62_GPIO62,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_PULLUP,
    },

   

    [19] =
    {   /* eIoHwDio_HS1_IN2_DOUT */
        
        .idx        = 63,
        .pinConfig  = GPIO_63_GPIO63,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        
    },

    [20] =
    {   /* eIoHwDio_HS2_EN1_2_DOUT */
        
        .idx        = 25,
        .pinConfig  = GPIO_25_GPIO25,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [21] =
    {    /* eIoHwDio_HS2_EN3_DOUT */
        
        .idx        = 17,
        .pinConfig  = GPIO_17_GPIO17,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [22] =
    {    /* eIoHwDio_HS2_EN4_DOUT */
      
        .idx        = 16,
        .pinConfig  = GPIO_16_GPIO16,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [23] =
    {    /* eIoHwDio_HS2_SEL0_DOUT */
       
        .idx        = 11,
        .pinConfig  = GPIO_11_GPIO11,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [24] =
    {    /* eIoHwDio_HS2_SEL1_DOUT */
       
        .idx        = 33,
        .pinConfig  = GPIO_33_GPIO33,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [25] =
    {   /* eIoHwDio_HS3_IN1_DOUT */
       
        .idx        = 58,
        .pinConfig  = GPIO_58_GPIO58,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [26] =
    {    /* eIoHwDio_HS3_IN2_DOUT */
        
        .idx        = 57,
        .pinConfig  = GPIO_57_GPIO57,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [27] =
    {    /* eIoHwDio_HS3_IN3_DOUT */
       
        .idx        = 56,
        .pinConfig  = GPIO_56_GPIO56,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [28] =
    {    /* eIoHwDio_HS3_IN4_DOUT */
       
        .idx        = 35,
        .pinConfig  = GPIO_35_GPIO35,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [29] =
    {     /* eIoHwDio_HS3_SEL_DOUT */
    
        .idx        = 27,
        .pinConfig  = GPIO_27_GPIO27,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [30] =
    {   /* eIoHwDio_HS3_SEH_DOUT */
      
        .idx        = 26,
        .pinConfig  = GPIO_26_GPIO26,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },
    [31] =
    {   
        /* eIoHwDio_HS4_IN0_DOUT */
        .idx        = 1,
        .pinConfig  = GPIO_1_GPIO1,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [32] =
    {   
        /* eIoHwDio_HS4_IN1_DOUT */
        .idx        = 23,
        .pinConfig  = GPIO_23_GPIO23,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [33] =
    {   
        /* eIoHwDio_SPI_HS4_CS_DOUT */
        .idx        = 59,
        .pinConfig  = GPIO_59_GPIO59,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [34] =
    {   
        /* eIoHwDio_SPI_CLK_DOUT */
        .idx        = 14,
        .pinConfig  = GPIO_14_GPIO14,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [35] =
    {   
        /* eIoHwDio_SPI_MOSI_DOUT */
        .idx        = 30,
        .pinConfig  = GPIO_30_GPIO30,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [36] =
    {   
        /* eIoHwDio_SPI_MISO_DOUT */
        .idx        = 6,
        .pinConfig  = GPIO_6_GPIO6,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [37] =
    {   
        /* eIoHwDio_LS1_EN1_DOUT */
        .idx        = 12,
        .pinConfig  = GPIO_12_GPIO12,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [38] =
    {   
        /* eIoHwDio_LS1_EN2_DOUT */
        .idx        = 8,
        .pinConfig  = GPIO_8_GPIO8,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [39] =
    {   
        /* eIoHwDio_LS1_EN3_DOUT */
        .idx        = 4,
        .pinConfig  = GPIO_4_GPIO4,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [40] =
    {   
        /* eIoHwDio_LS1_EN4_DOUT */
        .idx        = 31,
        .pinConfig  = GPIO_31_GPIO31,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [41] =
    {   
        /* eIoHwDio_LS1_EN5_DOUT */
        .idx        = 13,
        .pinConfig  = GPIO_13_GPIO13,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [42] =
    {   
        /* eIoHwDio_LS1_EN6_DOUT */
        .idx        = 21,
        .pinConfig  = GPIO_21_GPIO21,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    },

    [43] =
    {   
        /* eIoHwDio_LS1_EN7_DOUT */
        .idx        = 20,
        .pinConfig  = GPIO_20_GPIO20,
        .direction  = GPIO_DIR_MODE_OUT,
        .pintype    = PIO_PIN_TYPE_STD,
        .state      = PIN_STATE_LOW
    }

    

};



#endif