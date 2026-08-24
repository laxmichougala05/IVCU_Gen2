/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Config.h

Description: This is the Can driver configuration header.

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_CONFIG_H
#define CAN_CONFIG_H

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "driverlib.h"
#include "Can_Int.h"
/*----------------------------------------------------------------------- CAN Module Index -----------------------------------------------------------------*/

#define CAN_MODULE_MCANA                 (0U)
#define CAN_MODULE_MCANB                 (1U)
#define CAN_MAX_MODULES                  (2U)
#define CAN_STD_ID_FILTER_MAX_NUM        (2U)

/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/

/*=========================================================
 * MCANA Configuration
 *=========================================================*/

/*---------------- MCANA RX Configuration ----------------*/

#define MCANA_STD_ID_FILTER_NUM          (2U)
#define MCANA_EXT_ID_FILTER_NUM          (0U)

#define MCANA_FIFO_0_NUM                 (0U)
#define MCANA_FIFO_0_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)

#define MCANA_FIFO_1_NUM                 (0U)
#define MCANA_FIFO_1_WATERMARK           (0U)
#define MCANA_FIFO_1_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)

#define MCANA_RX_BUFF_NUM                (2U)
#define MCANA_RX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)


/*---------------- MCANA TX Configuration ----------------*/

#define MCANA_TX_BUFF_SIZE               ( NUM_OF_TX_MSG_MCANA )
#define MCANA_TX_FQ_SIZE                 (0U)
#define MCANA_TX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)
#define MCANA_TX_EVENT_SIZE              (0U)


/*---------------- MCANA Message RAM Layout ----------------*/

#define MCANA_STD_ID_FILT_START_ADDR       (0x0U)
 
#define MCANA_EXT_ID_FILT_START_ADDR       (MCANA_STD_ID_FILT_START_ADDR + ((MCANA_STD_ID_FILTER_NUM * MCANSS_STD_ID_FILTER_SIZE_WORDS * 4U)))

#define MCANA_FIFO_0_START_ADDR            (MCANA_EXT_ID_FILT_START_ADDR + ((MCANA_EXT_ID_FILTER_NUM * MCANSS_EXT_ID_FILTER_SIZE_WORDS * 4U)))

#define MCANA_FIFO_1_START_ADDR            (MCANA_FIFO_0_START_ADDR + (4 * 4U * MCANA_FIFO_0_NUM))

#define MCANA_RX_BUFF_START_ADDR           (MCANA_FIFO_1_START_ADDR + (4 * 4U * MCANA_FIFO_1_NUM))

#define MCANA_TX_BUFF_START_ADDR           (MCANA_RX_BUFF_START_ADDR + (4 * 4U * MCANA_RX_BUFF_NUM))

#define MCANA_TX_EVENT_START_ADDR          (MCANA_TX_BUFF_START_ADDR + 4 * 4U * (MCANA_TX_BUFF_SIZE + MCANA_TX_FQ_SIZE))


/*--------------------- MCANA RX Message Buffer Indices -----------*/

#define MCANA_BMS_MSG                    (0U)
#define MCANA_MCU_MSG                    (1U)

 /*-------------------- MCANA TX Message Buffer Indices ------------*/

#define MCANA_VCU_MSG1                   (0U)
#define MCANA_VCU_MSG2                   (1U)


/*--------------------------------------*/
/*----- MCANB Configuration ------------*/
/*--------------------------------------*/
 
/*---------------- MCANB RX Configuration ----------------*/

#define MCANB_STD_ID_FILTER_NUM          (2U)
#define MCANB_EXT_ID_FILTER_NUM          (0U)

#define MCANB_FIFO_0_NUM                 (0U)
#define MCANB_FIFO_0_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)

#define MCANB_FIFO_1_NUM                 (0U)
#define MCANB_FIFO_1_WATERMARK           (0U)
#define MCANB_FIFO_1_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)

#define MCANB_RX_BUFF_NUM                (2U)
#define MCANB_RX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)


/*---------------- MCANB TX Configuration ----------------*/

#define MCANB_TX_BUFF_SIZE               (NUM_OF_TX_MSG_MCANB)
#define MCANB_TX_FQ_SIZE                 (0U)
#define MCANB_TX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)
#define MCANB_TX_EVENT_SIZE              (0U)


/*---------------- MCANB Message RAM Layout ----------------*/

#define MCANB_STD_ID_FILT_START_ADDR     (0x0U)

#define MCANB_EXT_ID_FILT_START_ADDR      (MCANB_STD_ID_FILT_START_ADDR +  ((MCANB_STD_ID_FILTER_NUM * MCANSS_STD_ID_FILTER_SIZE_WORDS * 4U)))

#define MCANB_FIFO_0_START_ADDR          (MCANB_EXT_ID_FILT_START_ADDR + ((MCANB_EXT_ID_FILTER_NUM * MCANSS_EXT_ID_FILTER_SIZE_WORDS * 4U)))

#define MCANB_FIFO_1_START_ADDR          (MCANB_FIFO_0_START_ADDR + (4 * 4U * MCANB_FIFO_0_NUM))

#define MCANB_RX_BUFF_START_ADDR         (MCANB_FIFO_1_START_ADDR + (4 * 4U * MCANB_FIFO_1_NUM))

#define MCANB_TX_BUFF_START_ADDR         (MCANB_RX_BUFF_START_ADDR + (4 * 4U * MCANB_RX_BUFF_NUM))

#define MCANB_TX_EVENT_START_ADDR        (MCANB_TX_BUFF_START_ADDR + 4 * 4U * (MCANB_TX_BUFF_SIZE + MCANB_TX_FQ_SIZE))







/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Global Variable Name : can_Config_U

Description          : Configuration array for MCAN module.
                       It contains initialization parameters, message RAM configuration,
                       and bit timing settings required for each CAN module

Details              :
- module             : Defines the MCAN module instance.
- clock              : Defines the MCAN clock source.
- rxPin              : Defines the GPIO pin configuration for CAN receive.
- txPin              : Defines the GPIO pin configuration for CAN transmit.
- initParams         : Defines CAN FD mode and bit rate switching options.
- msgRAMConfigParams : Defines memory layout for TX/RX buffers and filters.
- bitTimes           : Defines nominal and data phase timing for CAN baud rate.

In Parameter         : None

Out Parameter        : None

Return               : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static const Can_ConfigStruct_t Can_Config_U[CAN_MAX_MODULES] = 
{
    /* MCANA */

    [CAN_MODULE_MCANA] =                                      
    {
        .module = eMCANA,

        .clock = SYSCTL_MCANA,

        .rxPin = GPIO_242_MCANA_RX,
        .txPin = GPIO_224_MCANA_TX,

        // .rxPin = GPIO_5_MCANA_RX,
        // .txPin = GPIO_4_MCANA_TX,

        .initParams =
        {
            .fdMode         = 0x0U,
            .brsEnable      = 0x0U,
        },
   
        .msgRAMConfigParams=
        {
            .flssa          = MCANA_STD_ID_FILT_START_ADDR,
            .lss            = MCANA_STD_ID_FILTER_NUM,

            .txStartAddr          = MCANA_TX_BUFF_START_ADDR,
            .txBufNum             = 2,
            .txBufMode            = 0U,
            .txBufElemSize        = MCANA_TX_BUFF_ELEM_SIZE,

            
            .rxBufStartAddr = MCANA_RX_BUFF_START_ADDR,
            .rxBufElemSize  = MCANA_RX_BUFF_ELEM_SIZE,
        },
        .bitTimes=
        {
            .nomRatePrescalar   = 0xBU, // Nominal Baud Rate Pre-scaler
            .nomTimeSeg1        = 0x2U, // Nominal Time segment before SP
            .nomTimeSeg2        = 0x0U, // Nominal Time segment after SP
            .nomSynchJumpWidth  = 0x0U, // Nominal SJW
            .dataRatePrescalar  = 0x1U, // Data Baud Rate Pre-scaler
            .dataTimeSeg1       = 0xAU, // Data Time segment before SP
            .dataTimeSeg2       = 0x2U, // Data Time segment after SP
            .dataSynchJumpWidth = 0x2U, // Data SJW
        }
    },

    /* MCANB */

    [CAN_MODULE_MCANB] = 
    {
        .module = eMCANB,

        .clock = SYSCTL_MCANB,

        .rxPin = GPIO_3_MCANB_RX,
        .txPin = GPIO_2_MCANB_TX,

        .initParams=
        {
            .fdMode         = 0x0U,
            .brsEnable      = 0x0U,
        },
   
        .msgRAMConfigParams=
        {
            .flssa          = MCANB_STD_ID_FILT_START_ADDR,
            .lss            = MCANB_STD_ID_FILTER_NUM,

            .txStartAddr          = MCANB_TX_BUFF_START_ADDR,
            .txBufNum             = 2,
            .txBufMode            = 0U,
            .txBufElemSize        = MCANB_TX_BUFF_ELEM_SIZE,

            
            .rxBufStartAddr = MCANB_RX_BUFF_START_ADDR,
            .rxBufElemSize  = MCANB_RX_BUFF_ELEM_SIZE,
        },
        .bitTimes=
        {
            .nomRatePrescalar   = 0xBU, // Nominal Baud Rate Pre-scaler
            .nomTimeSeg1        = 0x2U, // Nominal Time segment before SP
            .nomTimeSeg2        = 0x0U,// Nominal Time segment after SP
            .nomSynchJumpWidth  = 0x0U, // Nominal SJW
            .dataRatePrescalar  = 0x1U, // Data Baud Rate Pre-scaler
            .dataTimeSeg1       = 0xAU, // Data Time segment before SP
            .dataTimeSeg2       = 0x2U, // Data Time segment after SP
            .dataSynchJumpWidth = 0x2U, // Data SJW
        }
    }

};
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Global Variable Name : Can_FiltEle_U

Description          :  Configuration array for MCAN Standard ID filters.

                       First dimension:
                       [CAN_MODULE_MCANA] -> MCANA filters
                       [CAN_MODULE_MCANB] -> MCANB filters

                       Second dimension:
                       Filter element index.

Details              :
- sfec  : Filter element configuration (defines filter action).
- sfid1 : First identifier (ID or start of range).
- sfid2 : Second identifier / mask / RX buffer index mapping.

Note                 : SFID2 lower bits are used to map the received message
                       to a specific RX buffer index.

In Parameter         : None

Out Parameter        : None

Return               : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static const MCAN_StdMsgIDFilterElement Can_FiltEle_U[CAN_MAX_MODULES][CAN_STD_ID_FILTER_MAX_NUM ]=
{
    /* MCANA */
    [CAN_MODULE_MCANA]=
    {
        [0] = 
        {
            .sfec   = 0x7U,
            .sfid1  = 0x100U,
            .sfid2  = 0x0U/*SFID2[28:6] → Filtering purpose (mask / range end / ID2) EFID2[5:0]  → RX Buffer index*/
        },
        [1] =
        {
            .sfec   = 0x7U,
            .sfid1  = 0x103U,
            .sfid2  = 0x1U/*SFID2[28:6] → Filtering purpose (mask / range end / ID2) EFID2[5:0]  → RX Buffer index*/

        }
    },

   /* MCANB */
    [CAN_MODULE_MCANB]=
    {
        [0] = 
        {
            .sfec   = 0x7U,
            .sfid1  = 0x7E8U,
            .sfid2  = 0x0U/*SFID2[28:6] → Filtering purpose (mask / range end / ID2) EFID2[5:0]  → RX Buffer index*/
        },
        [1] =
        {
            .sfec   = 0x7U,
            .sfid1  = 0x7E0U,
            .sfid2  = 0x1U/*SFID2[28:6] → Filtering purpose (mask / range end / ID2) EFID2[5:0]  → RX Buffer index*/

        }
    }
};

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif
