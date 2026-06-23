/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2025 iSyriuS Engineering GmbH, Germany - All Rights Reserved.

Module Name : Can Module 

File Name   : Can.c

Description : This is the source file for the Can Driver Initialization.

Version     : 1.0

Date        : 05 February 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "Can_Int.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/
MCAN_RxBufElement rxMsg[NUM_OF_MSG], rxMsg1;
MCAN_TxBufElement txMsg[NUM_OF_MSG];
MCAN_RxNewDataStatus newData;
MCAN_RxFIFOStatus RxFS;
int32_t error = 0;
int32_t loopCnt = 0U;
uint32_t  flagtx=0;
uint32_t intrStatus=0;
uint16_t flag=0;
BMS_Message1_t BmsMessage_s;
MCU_Message1_t McuMessage_s;
VCU_Message1_t Vcu_msg1_s;
VCU_Message2_t Vcu_msg2_s;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Function Declarations -------------------------------------------------------------*/
static void Can_IntrConfig(void);
static void Can_Config(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------  ISR Function Declarations -------------------------------------------------------------*/
__interrupt void MCANIntr1ISR_Tx(void);
__interrupt void Can_RxISR(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void can_Frame(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : can_Frame

Description     : Prepares CAN TX frames with ID and data pattern.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Data index and length */
    uint32_t i=0,dataBytes=8;

    /* Loop through all messages */
    for(loopCnt=0;loopCnt<NUM_OF_MSG;loopCnt++)
        {
       
           
            txMsg[loopCnt].id =  ((257U + loopCnt) << 18U);
            txMsg[loopCnt].rtr      = 0U;
            txMsg[loopCnt].xtd      = 0U;
            txMsg[loopCnt].esi      = 0U;
            txMsg[loopCnt].dlc      = 8U;
            txMsg[loopCnt].brs      = 0U;
            txMsg[loopCnt].fdf      = 0U;
            txMsg[loopCnt].efc      = 1U;
            txMsg[loopCnt].mm       = 0xAAU;
            txMsg[loopCnt].data[0]  = 0x1;
            /* Fill remaining data with incremental values */
            for(i = 1; i < dataBytes; i++)
            {
                txMsg[loopCnt].data[i]  = txMsg[loopCnt].data[i-1] + 1;
            }    
        }

}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// /*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// void can_Transmit(uint16_t loopCnt,VCU_Message1_t *vcuMsg1)
// /*-----------------------------------------------------------------------------------------------------------------------------------------------------------
// Function Name   : can_Transmit

// Description     : Writes messages to MCAN message RAM and triggers transmission.

// In Parameter    : None

// Out Parameter   : None

// Return          : None
// -----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// {
//     /* Loop through all messages */
    
//         /* Write message to MCAN RAM */
//     //   memcpy(txMsg[loopCnt].data, vcuMsg1, sizeof(VCU_Message1_t));
//     MCAN_writeMsgRam(MCANA_DRIVER_BASE, MCAN_MEM_TYPE_BUF, loopCnt,&txMsg[loopCnt]);
//         /* Trigger transmission request */
//     MCAN_txBufAddReq(MCANA_DRIVER_BASE, loopCnt);    
    
    
// }

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void can_Transmit(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : can_Transmit

Description     : Writes messages to MCAN message RAM and triggers transmission.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Loop through all messages */
    for(loopCnt=0;loopCnt<NUM_OF_MSG;loopCnt++)
    {
        if(loopCnt == 0)
        {
            encode_VCU_Message1(&txMsg[loopCnt].data,&Vcu_msg1_s);
        
        }
        else
        {
            encode_VCU_Message2(&txMsg[loopCnt].data,&Vcu_msg2_s);
        }
        /* Write message to MCAN RAM */
        MCAN_writeMsgRam(MCANA_DRIVER_BASE, MCAN_MEM_TYPE_BUF, loopCnt,&txMsg[loopCnt]);
        /* Trigger transmission request */
        MCAN_txBufAddReq(MCANA_DRIVER_BASE, loopCnt);    
    }
    
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static void Can_Config(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Can_Config

Description     : Initializes MCAN module, configures bit timing, message RAM and acceptance filters.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Pointer to CAN configuration */
    const Can_ConfigType* Can_Config_s = &can_Config;

    /* Pointer to filter configuration */
    const MCAN_StdMsgIDFilterElement* Can_StdFiltConfig_s = Can_FiltEle;
    uint32_t i=0;

    /* Wait until MCAN message RAM initialization is complete */
    while(FALSE == MCAN_isMemInitDone(MCANA_DRIVER_BASE))
    {
    }

    /* Set MCAN to software initialization mode */
    MCAN_setOpMode(MCANA_DRIVER_BASE, MCAN_OPERATION_MODE_SW_INIT);

    /* Wait until MCAN enters initialization mode */
    while (MCAN_OPERATION_MODE_SW_INIT != MCAN_getOpMode(MCANA_DRIVER_BASE))
    {}
    /* Initialize MCAN module with configuration parameters */
    MCAN_init(MCANA_DRIVER_BASE, &Can_Config_s->initParams);

    /* Configure CAN bit timing (baud rate settings) */
    MCAN_setBitTime(MCANA_DRIVER_BASE, &Can_Config_s->bitTimes);

    /* Configure message RAM (TX buffers, RX buffers, FIFO, etc.) */
    MCAN_msgRAMConfig(MCANA_DRIVER_BASE, &Can_Config_s->msgRAMConfigParams);

    /* Configure acceptance filters for incoming messages */
    for(i=0; i <NUM_OF_MSG ;i++)
    {
        MCAN_addStdMsgIDFilter(MCANA_DRIVER_BASE, i, &Can_StdFiltConfig_s[i]);
        // MCAN_addExtMsgIDFilter(MCANA_DRIVER_BASE, i, &Can_ExtdFiltConfig_s[i]);
    }
    /* Set MCAN to normal operation mode */
    MCAN_setOpMode(MCANA_DRIVER_BASE, MCAN_OPERATION_MODE_NORMAL);

}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void can_Init(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : can_Init

Description     : Initializes MCAN module, GPIO pins, message buffers and interrupts.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    int i = 0;
    volatile uint32_t mode = 0U;
    uint32_t dataBytes = 8;

    /* Configure MCAN clock */
    SysCtl_setMCANClk(SYSCTL_MCANA, SYSCTL_MCANCLK_DIV_5);

    /* Configure MCAN interrupts */
    Can_IntrConfig();

    /* Configure CAN RX and TX pins */
    GPIO_setPinConfig(GPIO_5_MCANA_RX);
    GPIO_setPinConfig(GPIO_4_MCANA_TX);

     /* Initialize RX message buffers */
    for(loopCnt =0; loopCnt<NUM_OF_MSG;loopCnt++)
    {
        rxMsg[loopCnt].id = 0U;
        rxMsg[loopCnt].rtr = 0U;
        rxMsg[loopCnt].xtd = 1U;
        rxMsg[loopCnt].esi = 0U;
        rxMsg[loopCnt].rxts = 0U;
        rxMsg[loopCnt].dlc = 0U;
        rxMsg[loopCnt].brs = 0U;
        rxMsg[loopCnt].fdf = 0U;
        rxMsg[loopCnt].fidx = 0U;
        rxMsg[loopCnt].anmf = 0U;
        /* Clear data bytes */
        for(i = 0; i < dataBytes; i++)
        {
            rxMsg[loopCnt].data[i]  = 0;
        }

    }

    /* Prepare TX frames */
    can_Frame();

    /* Configure MCAN module */
    Can_Config();
    /* Enable all MCAN interrupts */
    MCAN_enableIntr(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, 1U);

    /* Select interrupt line 1 */
    MCAN_selectIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, MCAN_INTR_LINE_NUM_1);

    /* Enable interrupt line */
    MCAN_enableIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_LINE_NUM_1, 1U);

    // MCANIntrConfig_Tx();
    // MCAN_enableIntr(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, 1U);
    // MCAN_selectIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, MCAN_INTR_LINE_NUM_0);
    // MCAN_enableIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_LINE_NUM_0, 1U);
     
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
static void Can_IntrConfig(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Can_IntrConfig

Description     : Configures and enables MCAN interrupt and registers ISR.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    /* Register MCAN interrupt ISR to interrupt vector */
    Interrupt_register(INT_MCANA_1,&Can_RxISR);

    /* Enable MCAN interrupt */
    Interrupt_enable(INT_MCANA_1);

    /* Enable global interrupts */
    Interrupt_enableGlobal();

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void Can_RxISR(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : MCANIntr1ISR

Description     : Handles MCAN interrupt for message reception and transmission.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
   
    uint8_t i=0;
    /* Read interrupt status */
    intrStatus = MCAN_getIntrStatus(MCANA_DRIVER_BASE);

    /* Clear interrupt flags */
    MCAN_clearIntrStatus(MCANA_DRIVER_BASE, intrStatus);

   /* Clear interrupt line */
   MCAN_clearInterrupt(MCANA_DRIVER_BASE, 0x2);

   /* Check for RX interrupt */
   if((MCAN_IR_DRX_MASK & intrStatus) == MCAN_IR_DRX_MASK)
   {
        /* Get new data status */
        MCAN_getNewDataStatus(MCANA_DRIVER_BASE, &newData);
        for(i=0 ;i<2 ;i++ )
        {
            /* Check buffer for received message */
            if((newData.statusLow & (1UL << i)) != 0)
            {
                /* Read received message */
                MCAN_readMsgRam(MCANA_DRIVER_BASE, MCAN_MEM_TYPE_BUF, i,
                          0, &rxMsg[i]);
            }
        }
        /* Clear new data flags */
        MCAN_clearNewDataStatus(MCANA_DRIVER_BASE, &newData);
    }
    else
    {
        /* Increment error counter */
        error++;
    }
    
     /* Acknowledge interrupt group */
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

void Can_MessageDecode(void)
{
    decode_BMS_Message1(rxMsg[Bms_Msg].data ,&BmsMessage_s );
    decode_MCU_Message1(rxMsg[Mcu_Msg].data ,&McuMessage_s );
    sum(rxMsg[Mcu_Msg].data ,&McuMessage_s );
    

}
void Can_TxMessageDecode(void)
{
    // encode_VCU_Message1(&txMsg[0].data,&Vcu_msg1_s);
    // decode_VCU_Message2(txMsg[1].data,&Vcu_msg2_s);

}
