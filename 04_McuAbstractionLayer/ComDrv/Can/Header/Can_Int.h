/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd. - All Rights Reserved.

Module Name: Can 

File Name  : Can_Int.h

Description: This is the Can Driver  private header.

Version    : 1.0

Date       : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
#ifndef CAN_INT_H_
#define CAN_INT_H_

/*----------------------------------------------------------------------- Import Module Include Section ----------------------------------------------------*/
#include "Can_Ext.h"

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global Macros --------------------------------------------------------------------*/
#define CAN_MAX_MODULES                 (2U)

/* TX AND TX messages of MCANA */
#define NUM_OF_TX_MSG_MCANA                 (3U)
#define NUM_OF_RX_MSG_MCANA                 (2U)

/* TX AND TX messages of MCANA */
#define NUM_OF_TX_MSG_MCANB                  (3U)
#define NUM_OF_RX_MSG_MCANB                  (2U)

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------------ Global typedefs --------------------------------------------------------------------*/

/* CAN module identifiers*/
typedef enum
{
    eMCANA = MCANA_DRIVER_BASE,
    eMCANB = MCANB_DRIVER_BASE
} Can_ModuleType;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------Global typedefs------------------------------------------------------------------------*/

/* CAN module configuration*/
typedef struct
{
    Can_ModuleType module;

    SysCtl_MCANInstance clock;

    uint32_t rxPin;
    uint32_t txPin;

    MCAN_InitParams            initParams;
    MCAN_MsgRAMConfigParams    msgRAMConfigParams;
    MCAN_BitTimingParams       bitTimes;

}Can_ConfigStruct_t;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*------------------------------------------------------------------Global variable declaration-------------------------------------------------------------*/

/* CAN receive message buffers */
MCAN_RxBufElement Can_RxMsgA_U[NUM_OF_RX_MSG_MCANA], Can_RxMsgB_U[NUM_OF_RX_MSG_MCANB];

/* CAN transmit message buffers */
MCAN_TxBufElement Can_TxMsg_U[NUM_OF_TX_MSG_MCANA];
static MCAN_TxBufElement Can_BootTxMsg_U;

/* CAN receive status*/
MCAN_RxNewDataStatus CanA_NewData_U;
MCAN_RxNewDataStatus CanB_NewData_U;
MCAN_RxFIFOStatus Can_RxFS_U;

/* CAN driver status */
int32_t Can_Error_S32; 
int32_t Can_LoopCnt_S32;

/* CAN interrupt flags*/
uint32_t  Can_Flagtx_U32;
uint32_t Can_IntrStatusA_U32;
uint32_t Can_IntrStatusB_U32;
uint16_t Can_Flag_U16;

/* Decoded CAN messages*/
BMS_Message1_t BmsMessage_s;
MCU_Message1_t McuMessage_s;

/* CAN transmit messages*/
VCU_Message1_t Vcu_msg1_s;
VCU_Message2_t Vcu_msg2_s;
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*--------------------------------------------------------------  ISR Function Declarations -------------------------------------------------------------*/


/* Handles MCANA receive*/
__interrupt void CanA_RxISR(void);
__interrupt void CanB_RxISR(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*-------------------------------------------------------------------  Internal Function Declaration -------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif


