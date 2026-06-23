/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2018 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: Can

File Name  : Can_Ext.h

Description: This is the Can Public header.

Version    : 1.0

Date       : 05 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_EXT_H_
#define CAN_EXT_H_

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "driverlib.h"
#include "device.h"
#include "inc/stw_types.h"
#include "inc/stw_dataTypes.h"
#include <string.h>
#include "CAN_Decode_rx.h"
#include "CAN_Decode_tx.h"
/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/

/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/
#define NUM_OF_MSG                      (2U)
// #define MCAN_STD_ID_FILTER_NUM          (0U)
#define MCAN_STD_ID_FILTER_NUM          (2U)
#define MCAN_EXT_ID_FILTER_NUM          (0U)
// #define MCAN_EXT_ID_FILTER_NUM          (4U)
#define MCAN_FIFO_0_NUM                 (0U)
#define MCAN_FIFO_0_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)
#define MCAN_FIFO_1_NUM                 (0U)
#define MCAN_FIFO_1_WATERMARK           (0U)
#define MCAN_FIFO_1_ELEM_SIZE           (MCAN_ELEM_SIZE_8BYTES)
#define MCAN_RX_BUFF_NUM                (2U)
#define MCAN_RX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)
#define MCAN_TX_BUFF_SIZE               (NUM_OF_MSG)
#define MCAN_TX_FQ_SIZE                 (0U)
#define MCAN_TX_BUFF_ELEM_SIZE          (MCAN_ELEM_SIZE_8BYTES)
#define MCAN_TX_EVENT_SIZE              (0U)


#define MCAN_STD_ID_FILT_START_ADDR     (0x0U)
#define MCAN_EXT_ID_FILT_START_ADDR     (MCAN_STD_ID_FILT_START_ADDR + ((MCAN_STD_ID_FILTER_NUM * MCANSS_STD_ID_FILTER_SIZE_WORDS * 4U)))
#define MCAN_FIFO_0_START_ADDR          (MCAN_EXT_ID_FILT_START_ADDR + ((MCAN_EXT_ID_FILTER_NUM * MCANSS_EXT_ID_FILTER_SIZE_WORDS * 4U)))
#define MCAN_FIFO_1_START_ADDR          (MCAN_FIFO_0_START_ADDR + (4 * 4U * MCAN_FIFO_0_NUM))
#define MCAN_RX_BUFF_START_ADDR         (MCAN_FIFO_1_START_ADDR + (4 * 4U * MCAN_FIFO_1_NUM))
#define MCAN_TX_BUFF_START_ADDR         (MCAN_RX_BUFF_START_ADDR + (4 * 4U * MCAN_RX_BUFF_NUM))
#define MCAN_TX_EVENT_START_ADDR        (MCAN_TX_BUFF_START_ADDR + 4 * 4U * (MCAN_TX_BUFF_SIZE + MCAN_TX_FQ_SIZE))


#define Bms_Msg                         (0U)
#define Mcu_Msg                         (1U)
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-----------------------------------------------------------------------  Enum ----------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------Global variable declaration-------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

typedef struct
{
MCAN_InitParams            initParams;
MCAN_MsgRAMConfigParams    msgRAMConfigParams;
MCAN_BitTimingParams       bitTimes;
}Can_ConfigType;
extern  BMS_Message1_t BmsMessage_s;
extern  MCU_Message1_t McuMessage_s;

/*------------------------------------------------------- Global Interface Functions Declaration ----------------------------------------------------------*/
// void can_Transmit(void);
void can_Init(void);
void Can_MessageDecode(void);
void Can_TxMessageDecode(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/



#endif