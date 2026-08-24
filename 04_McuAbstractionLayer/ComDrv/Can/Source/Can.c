/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2026 iSyriuS Engineering Pvt. Ltd.  - All Rights Reserved.

Module Name : Can Module 

File Name   : Can.c

Description : This is the source file for the Can Driver Initialization.

Version     : 1.0

Date        : 18 June 2026

-----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------- Include Section -----------------------------------------------------------------*/
#include "Can_Int.h"
#include "Can_Config.h"
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------ Global Variable Definitions ----------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Global Variable Definitions -------------------------------------------------------*/
 uint8_t interrupt_canB;
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*-------------------------------------------------------------- Static Function Declarations -------------------------------------------------------------*/
static void Can_IntrConfig(void);
static void Can_Config(void);
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*--------------------------------------------------------------  ISR Function Declarations -------------------------------------------------------------*/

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
    uint32_t i=0,dataBytes_u32=8;

    /* Loop through all messages */
    for(Can_LoopCnt_S32=0;Can_LoopCnt_S32<NUM_OF_TX_MSG_MCANA;Can_LoopCnt_S32++)
        {
       
           
            Can_TxMsg_U[Can_LoopCnt_S32].id =  ((257U + Can_LoopCnt_S32) << 18U);
            Can_TxMsg_U[Can_LoopCnt_S32].rtr      = 0U;
            Can_TxMsg_U[Can_LoopCnt_S32].xtd      = 0U;
            Can_TxMsg_U[Can_LoopCnt_S32].esi      = 0U;
            Can_TxMsg_U[Can_LoopCnt_S32].dlc      = 8U;
            Can_TxMsg_U[Can_LoopCnt_S32].brs      = 0U;
            Can_TxMsg_U[Can_LoopCnt_S32].fdf      = 0U;
            Can_TxMsg_U[Can_LoopCnt_S32].efc      = 1U;
            Can_TxMsg_U[Can_LoopCnt_S32].mm       = 0xAAU;
            Can_TxMsg_U[Can_LoopCnt_S32].data[0]  = 0x1;
            /* Fill remaining data with incremental values */
            for(i = 1; i < dataBytes_u32; i++)
            {
                Can_TxMsg_U[Can_LoopCnt_S32].data[i]  = Can_TxMsg_U[Can_LoopCnt_S32].data[i-1] + 1;
            }    
        }

}


/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

void can_Transmit(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : can_Transmit

Description     : Writes VCU messages to MCANA message RAM and triggers transmission.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    for(Can_LoopCnt_S32 = 0U; Can_LoopCnt_S32 < NUM_OF_TX_MSG_MCANA;  Can_LoopCnt_S32++)
    {
        if(Can_LoopCnt_S32 == MCANA_VCU_MSG1)
        {
            encode_VCU_Message1(&Can_TxMsg_U[Can_LoopCnt_S32].data, &Vcu_msg1_s);
        }
        else
        {
            encode_VCU_Message2(&Can_TxMsg_U[Can_LoopCnt_S32].data,&Vcu_msg2_s);
        }


        /* Write message to MCANA message RAM */
        MCAN_writeMsgRam( Can_Config_U[CAN_MODULE_MCANA].module, MCAN_MEM_TYPE_BUF, Can_LoopCnt_S32, &Can_TxMsg_U[Can_LoopCnt_S32]);


        /* Trigger MCANA transmission request */
        MCAN_txBufAddReq(Can_Config_U[CAN_MODULE_MCANA].module, Can_LoopCnt_S32);   
    }
    if(interrupt_canB == 1U)
    {
        /* Prepare bootloader response message */
        Can_BootTxMsg_U.id  = (0x7E8U);
        Can_BootTxMsg_U.rtr = 0U;
        Can_BootTxMsg_U.xtd = 0U;
        Can_BootTxMsg_U.esi = 0U;
        Can_BootTxMsg_U.dlc = 8U;
        Can_BootTxMsg_U.brs = 0U;
        Can_BootTxMsg_U.fdf = 0U;

        /* 8-byte test response */
        Can_BootTxMsg_U.data[0] = 0xAAU;
        Can_BootTxMsg_U.data[1] = 0xBBU;
        Can_BootTxMsg_U.data[2] = 0xCCU;
        Can_BootTxMsg_U.data[3] = 0xDDU;
        Can_BootTxMsg_U.data[4] = 0x11U;
        Can_BootTxMsg_U.data[5] = 0x22U;
        Can_BootTxMsg_U.data[6] = 0x33U;
        Can_BootTxMsg_U.data[7] = 0x44U;

        /* Write bootloader response to MCANB */
        MCAN_writeMsgRam(Can_Config_U[CAN_MODULE_MCANB].module,MCAN_MEM_TYPE_BUF,0U,&Can_BootTxMsg_U);

        /* Trigger MCANB transmission */
        MCAN_txBufAddReq(Can_Config_U[CAN_MODULE_MCANB].module,0U);

        /* Clear request */
        interrupt_canB = 0U;
    }
}

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
    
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

    /* Pointer to filter configuration */
    // const MCAN_StdMsgIDFilterElement* Can_StdFiltConfig_u = Can_FiltEle_U;
    uint32_t i=0;
    uint8_t module_u8 = 0;
    uint32_t canA_filterCount_u32 = MCANA_STD_ID_FILTER_NUM;
    uint32_t canB_filterCount_u32 = MCANB_STD_ID_FILTER_NUM;
    
    for(module_u8 = 0; module_u8 < CAN_MAX_MODULES; module_u8++)
    {

        /* Wait until MCAN message RAM initialization is complete */
        while(FALSE == MCAN_isMemInitDone(Can_Config_U[module_u8].module))
        {
        }

        /* Set MCAN to software initialization mode */
        MCAN_setOpMode(Can_Config_U[module_u8].module, MCAN_OPERATION_MODE_SW_INIT);
        /* Wait until MCAN enters initialization mode */
        while (MCAN_OPERATION_MODE_SW_INIT != MCAN_getOpMode(Can_Config_U[module_u8].module))
        {}
        /* Initialize MCAN module with configuration parameters */
        MCAN_init(Can_Config_U[module_u8].module, &Can_Config_U[module_u8].initParams);

        /* Configure CAN bit timing (baud rate settings) */
        MCAN_setBitTime(Can_Config_U[module_u8].module, &Can_Config_U[module_u8].bitTimes);

        /* Configure message RAM (TX buffers, RX buffers, FIFO, etc.) */
        MCAN_msgRAMConfig(Can_Config_U[module_u8].module, &Can_Config_U[module_u8].msgRAMConfigParams);

        /* Configure acceptance filters for incoming messages */
       if(module_u8 == CAN_MODULE_MCANA)
        {
            for(i = 0U; i < canA_filterCount_u32; i++)
            {
                MCAN_addStdMsgIDFilter( Can_Config_U[module_u8].module, i, &Can_FiltEle_U[module_u8][i]);
            }
        }
        else if(module_u8 == CAN_MODULE_MCANB)
        {
            for(i = 0U; i < canB_filterCount_u32; i++)
            {
                MCAN_addStdMsgIDFilter(Can_Config_U[module_u8].module, i,  &Can_FiltEle_U[module_u8][i]);
            }
        }

        /* Set MCAN to normal operation mode */
        MCAN_setOpMode(Can_Config_U[module_u8].module, MCAN_OPERATION_MODE_NORMAL);
    }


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
    uint32_t  i = 0;
    uint32_t dataBytes_u32 = 8;
    uint8_t module_u8 = 0;

    for(module_u8 = 0;  module_u8 < CAN_MAX_MODULES;  module_u8++)
    {
        /* Configure MCAN clock */
        SysCtl_setMCANClk(Can_Config_U[module_u8].clock, SYSCTL_MCANCLK_DIV_5);
    }

    /* Configure MCAN interrupts */
    Can_IntrConfig();

    for(module_u8 = 0;  module_u8 < CAN_MAX_MODULES;  module_u8++)
    {
        /* Configure CAN RX and TX pins */
        GPIO_setPinConfig(Can_Config_U[module_u8].rxPin);
        GPIO_setPinConfig(Can_Config_U[module_u8].txPin);
        
    }

     /* Initialize RXA message buffers */
    for(Can_LoopCnt_S32 =0; Can_LoopCnt_S32 < NUM_OF_RX_MSG_MCANA;Can_LoopCnt_S32++)
    {
        Can_RxMsgA_U[Can_LoopCnt_S32].id = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].rtr = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].xtd = 1U;
        Can_RxMsgA_U[Can_LoopCnt_S32].esi = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].rxts = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].dlc = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].brs = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].fdf = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].fidx = 0U;
        Can_RxMsgA_U[Can_LoopCnt_S32].anmf = 0U;
        /* Clear data bytes */
        for(i = 0; i < dataBytes_u32; i++)
        {
            Can_RxMsgA_U[Can_LoopCnt_S32].data[i]  = 0;
        }

    }

     /* Initialize RXB message buffers */
    for(Can_LoopCnt_S32 =0; Can_LoopCnt_S32<NUM_OF_RX_MSG_MCANB;Can_LoopCnt_S32++)
    {
        Can_RxMsgB_U[Can_LoopCnt_S32].id = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].rtr = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].xtd = 1U;
        Can_RxMsgB_U[Can_LoopCnt_S32].esi = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].rxts = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].dlc = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].brs = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].fdf = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].fidx = 0U;
        Can_RxMsgB_U[Can_LoopCnt_S32].anmf = 0U;
        /* Clear data bytes */
        for(i = 0; i < dataBytes_u32; i++)
        {
            Can_RxMsgB_U[Can_LoopCnt_S32].data[i]  = 0;
        }

    } 

    /* Prepare TX frames */
    can_Frame();

    /* Configure MCAN module */
    Can_Config();

    for(module_u8 = 0;  module_u8 < CAN_MAX_MODULES;  module_u8++)
    {
        /* Enable all MCAN interrupts */
        MCAN_enableIntr(Can_Config_U[module_u8].module, MCAN_INTR_MASK_ALL, 1U);

        /* Select interrupt line 1 */
        MCAN_selectIntrLine(Can_Config_U[module_u8].module, MCAN_INTR_MASK_ALL, MCAN_INTR_LINE_NUM_1);

        /* Enable interrupt line */
        MCAN_enableIntrLine(Can_Config_U[module_u8].module, MCAN_INTR_LINE_NUM_1, 1U);
    }
    //    MCAN_enableIntr(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, 1U);

    //  MCAN_selectIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_MASK_ALL, MCAN_INTR_LINE_NUM_1);
    // MCAN_enableIntrLine(MCANA_DRIVER_BASE, MCAN_INTR_LINE_NUM_1, 1U);
     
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
    Interrupt_register(INT_MCANA_1,&CanA_RxISR);
    Interrupt_register(INT_MCANB_1,&CanB_RxISR);

    /* Enable MCAN interrupt */
    Interrupt_enable(INT_MCANA_1);
    Interrupt_enable(INT_MCANB_1);

    /* Enable global interrupts */
    Interrupt_enableGlobal();

}
/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void CanA_RxISR(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : CanA_RxISR

Description     : Handles MCAN interrupt for message reception and transmission.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
  
    uint8_t i=0;
    /* Read interrupt status */
   Can_IntrStatusA_U32 = MCAN_getIntrStatus(MCANA_DRIVER_BASE);


    /* Clear interrupt flags */
    MCAN_clearIntrStatus(MCANA_DRIVER_BASE,Can_IntrStatusA_U32);

    /* Clear interrupt line */
     MCAN_clearInterrupt(MCANA_DRIVER_BASE, 0x2);

   /* Check for RX interrupt */
   if((MCAN_IR_DRX_MASK &Can_IntrStatusA_U32) == MCAN_IR_DRX_MASK)
   {
        /* Get new data status */
        MCAN_getNewDataStatus(MCANA_DRIVER_BASE, &CanA_NewData_U);
        
        
        for(i=0 ;i < NUM_OF_RX_MSG_MCANA ;i++ )
        {
            /* Check buffer for received message */
            if((CanA_NewData_U.statusLow & (1UL << i)) != 0)
            {
                /* Read received message */
                MCAN_readMsgRam(MCANA_DRIVER_BASE, MCAN_MEM_TYPE_BUF, i,
                          0, &Can_RxMsgA_U[i]);
                        
            }
        }

         /* Clear new data flags */
         MCAN_clearNewDataStatus(MCANA_DRIVER_BASE, &CanA_NewData_U);
        
    }
    else
    {
        /* Increment error counter */
        Can_Error_S32 ++;
    }
    
     /* Acknowledge interrupt group */
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
__interrupt void CanB_RxISR(void)
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : CanB_RxISR

Description     : Handles MCAN interrupt for message reception and transmission.

In Parameter    : None

Out Parameter   : None

Return          : None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    interrupt_canB =  1;
    uint8_t i=0;
    /* Read interrupt status */
   Can_IntrStatusB_U32 = MCAN_getIntrStatus(MCANB_DRIVER_BASE);

    /* Clear interrupt flags */
    MCAN_clearIntrStatus(MCANB_DRIVER_BASE,Can_IntrStatusB_U32);

    /* Clear interrupt line */
    MCAN_clearInterrupt(MCANB_DRIVER_BASE, 0x2);

   /* Check for RX interrupt */
   if((MCAN_IR_DRX_MASK &Can_IntrStatusB_U32) == MCAN_IR_DRX_MASK)
   {
        /* Get new data status */
        MCAN_getNewDataStatus(MCANB_DRIVER_BASE, &CanB_NewData_U);
        for(i=0 ;i<NUM_OF_RX_MSG_MCANB ;i++ )
        {
            /* Check buffer for received message */
            if((CanB_NewData_U.statusLow & (1UL << i)) != 0)
            {
                /* Read received message */
                MCAN_readMsgRam(MCANB_DRIVER_BASE, MCAN_MEM_TYPE_BUF, i,
                          0, &Can_RxMsgB_U[i]);
            }
        }
        /* Clear new data flags */
        MCAN_clearNewDataStatus(MCANB_DRIVER_BASE, &CanB_NewData_U);

        
    }
    else
    {
        /* Increment error counter */
        Can_Error_S32 ++;
    }
    
     /* Acknowledge interrupt group */
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP9);
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/


// void Can_MessageDecode(void)
// {
    
//     //sum(rxMsg_U[Mcu_Msg].data ,&McuMessage_s );
// }

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Can_BmsMessageDecode(void)
/*----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Can_BmsMessageDecode

Description     : Decodes the received BMS message

In Parameter    : None

Out Parameter   : None

Return          : None
----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    decode_BMS_Message1(Can_RxMsgA_U[MCANA_BMS_MSG].data ,&BmsMessage_s);
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Can_McuMessageDecode(void)
/*----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Can_McuMessageDecode

Description     : Decodes the received MCU message

In Parameter    : None

Out Parameter   : None

Return          : None
----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    decode_MCU_Message1(Can_RxMsgA_U[MCANA_MCU_MSG].data ,&McuMessage_s );
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Can_TxMessageDecode(void)
/*----------------------------------------------------------------------------------------------------------------------------------------------------------
Function Name   : Can_McuMessageDecode

Description     : Decodes the received MCU message

In Parameter    : None

Out Parameter   : None

Return          : None
----------------------------------------------------------------------------------------------------------------------------------------------------------*/
{
    encode_VCU_Message1(&Can_TxMsg_U[MCANA_VCU_MSG1].data,&Vcu_msg1_s);
    encode_VCU_Message2(&Can_TxMsg_U[MCANA_VCU_MSG2].data,&Vcu_msg2_s);
}
/*----------------------------------------------------------------------------------------------------------------------------------------------------------*/
