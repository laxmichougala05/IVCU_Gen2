/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2018 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: Can 

File Name  : Can_Int.h

Description: This is the Can Driver  private header.

Version    : 1.0

Date       : 05 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_INT_H_
#define CAN_INT_H_

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "Can_Ext.h"
/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/


/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------  Enum -------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------Global variable declaration-------------------------------------------------------------*/


/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------------  Internal Function Declaration -------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++ Configuration +++++++++++++++++++++++++++++++++++++++++ */
/* +++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++ */

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Global Variable Name : can_Config

Description          : Configuration structure for MCAN module.
                       It contains initialization parameters, message RAM configuration,
                       and bit timing settings required for CAN communication.

Details              :
- initParams         : Defines CAN FD mode and bit rate switching options.
- msgRAMConfigParams : Defines memory layout for TX/RX buffers and filters.
- bitTimes           : Defines nominal and data phase timing for CAN baud rate.

In Parameter         : None

Out Parameter        : None

Return               : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static const Can_ConfigType can_Config=
{
    .initParams=
    {
        .fdMode         = 0x0U,
        .brsEnable      = 0x0U,
    },
    .msgRAMConfigParams=
    {
        .flssa          = MCAN_STD_ID_FILT_START_ADDR,
        .lss            = MCAN_STD_ID_FILTER_NUM,

        .txStartAddr          = MCAN_TX_BUFF_START_ADDR,
        .txBufNum             = 4,
        .txBufMode            = 0U,
        .txBufElemSize        = MCAN_TX_BUFF_ELEM_SIZE,

        
        .rxBufStartAddr = MCAN_RX_BUFF_START_ADDR,
        .rxBufElemSize  = MCAN_RX_BUFF_ELEM_SIZE,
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

};
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Global Variable Name : Can_FiltEle

Description          : Configuration array for MCAN Extended ID filters.
                       Each element defines how incoming CAN messages are filtered
                       and mapped to corresponding RX buffers.

Details              :
- efec  : Filter element configuration (defines filter action).
- efid1 : First identifier (ID or start of range).
- efid2 : Second identifier / mask / RX buffer index mapping.

Note                 : EFID2 lower bits are used to map the received message
                       to a specific RX buffer index.

In Parameter         : None

Out Parameter        : None

Return               : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// const MCAN_ExtMsgIDFilterElement Can_FiltEle[NUM_OF_MSG]=
// {
//     [0]=
//     {
//         .efec   = 0x7U,
//         .efid1  = 0x100U,
//         .efid2  = 0x0U/*EFID2[28:6] → Filtering purpose (mask / range end / ID2) EFID2[5:0]  → RX Buffer index*/

//     },
//     [1] =
//     {
//         .efec   = 0x7U,
//         .efid1  = 0x103U,
//         .efid2  = 0x1U
//     },
//      [2] =
//     {
//         .efec   = 0x7U,
//         .efid1  = 0x102U,
//         .efid2  = 0x1U
//     },
//      [3] =
//     {
//         .efec   = 0x7U,
//         .efid1  = 0x101U,
//         .efid2  = 0x1U
//     },
// };
static const MCAN_StdMsgIDFilterElement Can_FiltEle[NUM_OF_MSG]=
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

    },
    
};

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#endif