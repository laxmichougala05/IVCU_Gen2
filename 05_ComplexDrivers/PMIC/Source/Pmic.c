#include "Pmic_Int.h"

// /*-----------------------------------------------------------------------------------------------------------------------------------------------------------


//  * PMIC Register Data
//  *
//  * Stores the latest PMIC configuration and status
//  * for use by the application layer.

// -----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// Pmic_RegisterMap gPmicRegisterMap;


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_UnlockConfigRegisters
 *
 * Description :
 *     Unlocks the PMIC Configuration and Control registers.
 *
 * Parameters :
 *     None
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Pmic_UnlockConfigRegisters(void)
{
    /* Unlock Configuration Registers */
    Spi_PmicDataTransfer(ePmic_Write,ePmic_CfgRegUnlockSeq,ePmic_CfgUnlockKey1);

    Spi_PmicDataTransfer(ePmic_Write,ePmic_CfgRegUnlockSeq,ePmic_CfgUnlockKey2);

    /* Unlock Control Registers */
    Spi_PmicDataTransfer(ePmic_Write,ePmic_CntRegUnlockSeq,ePmic_CntUnlockKey1);

    Spi_PmicDataTransfer(ePmic_Write,ePmic_CntRegUnlockSeq,ePmic_CntUnlockKey2);
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_LockConfigRegisters
 *
 * Description :
 *     Locks the PMIC Configuration and Control registers.
 *
 * Parameters :
 *     None
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Pmic_LockConfigRegisters(void)
{
    /* Lock Configuration Registers */
    Spi_PmicDataTransfer(ePmic_Write,ePmic_CfgRegUnlockSeq,ePmic_CfgLockKey);

    /* Lock Control Registers */
    Spi_PmicDataTransfer(ePmic_Write,ePmic_CntRegUnlockSeq,ePmic_CntLockKey);
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Spi_PmicDataTransfer
 *
 * Description :
 *     Performs a PMIC SPI Read/Write transaction.
 *
 * Parameters :
 *     AccessType      : Read/Write Command
 *     RegisterAddress : PMIC Register Address
 *     RegisterData    : Data to transmit
 *
 * Return :
 *     Received SPI Frame
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint32_t Spi_PmicDataTransfer(Pmic_AccessType AccessType,Pmic_RegisterAddressType RegisterAddress,uint8_t RegisterData)
{
    uint16_t AddressPhase;
    uint32_t TransmitFrame;
    uint32_t ReceiveFrame = 0U;

    /*----------------------------------------------------------
     * Build 16-bit Address Phase
     *---------------------------------------------------------*/
    AddressPhase =((uint16_t)RegisterAddress << 8U) |((uint16_t)0U << 5U) |((uint16_t)AccessType << 4U);

    /*----------------------------------------------------------
     * Build Complete 32-bit SPI Frame
     *---------------------------------------------------------*/
    TransmitFrame =((uint32_t)AddressPhase << 16U) |((uint32_t)RegisterData << 8U);

    /*----------------------------------------------------------
     * Transmit SPI Frame
     *---------------------------------------------------------*/
    transmit_slave1(TransmitFrame);
     
    
     
     //16 bit two frames


    //  /*----------------------------------------------------------
    //  * Build First 16-bit Frame (Address Phase)
    //  *---------------------------------------------------------*/
    // AddressFrame = ((uint16_t)RegisterAddress << 8U) |
    //                ((uint16_t)0U << 5U) |
    //                ((uint16_t)AccessType << 4U);

    // /*----------------------------------------------------------
    //  * Build Second 16-bit Frame (Data + CRC)
    //  * CRC = 0x00
    //  *---------------------------------------------------------*/
    // DataFrame = ((uint16_t)RegisterData << 8U);

    // /*----------------------------------------------------------
    //  * Transmit First Frame (Address)
    //  *---------------------------------------------------------*/
    // transmit_slave1(AddressFrame);

    // /*----------------------------------------------------------
    //  * Transmit Second Frame (Data + CRC)
    //  *---------------------------------------------------------*/
    // transmit_slave1(DataFrame);











    /*----------------------------------------------------------
     * Read Response
     *---------------------------------------------------------*/
    if (AccessType == ePmic_Read)
    {
        ReceiveFrame = Pmic_ReceiveSpiFrame();
    }

    return ReceiveFrame;
}





/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_ReceiveSpiFrame
 *
 * Description :
 *     Receives one SPI frame from the PMIC.
 *
 * Parameters :
 *     None
 *
 * Return :
 *     32-bit SPI Frame
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
uint32_t Pmic_ReceiveSpiFrame(void)
{
    uint32_t ReceivedData = 0U;
    

    if (spi_intflag == 1U)
    {
        ReceivedData = SPI_readDataBlockingFIFO(SPIB_BASE);

        spi_intflag = 0U;
    }

    return ReceivedData;
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_EnableWatchdog
 *
 * Description :
 *     Enables the PMIC Window Watchdog if it is currently disabled.
 *
 * Parameters :
 *     PmicRegisterMapPtr - Pointer to PMIC register data used by the application.
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Pmic_EnableWatchdog(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    Pmic_SpiFrameType       SpiFrame;
    Pmic_WatchdogConfigType WatchdogConfig;

    /* Read WD_CFG Register */
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_WdCfgReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /* Store register value */
    WatchdogConfig.Register = SpiFrame.Bits.Data;

    /* Enable Watchdog only if disabled */
    if (WatchdogConfig.Bits.WdEnable == ePmic_WatchdogDisabled)
    {
        WatchdogConfig.Bits.WdEnable = ePmic_WatchdogEnabled;

        /* Write WD_CFG Register */
        Spi_PmicDataTransfer(ePmic_Write,ePmic_WdCfgReg,(uint8_t)WatchdogConfig.Register);

        /* Update application register */
        PmicRegisterMapPtr->WdCfg = WatchdogConfig;
    }
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_DisableWatchdog
 *
 * Description :
 *     Disables the PMIC Window Watchdog if it is currently enabled.
 *
 * Parameters :
 *     PmicRegisterMapPtr - Pointer to PMIC Register Mirror.
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
void Pmic_DisableWatchdog(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    Pmic_SpiFrameType       SpiFrame;
    Pmic_WatchdogConfigType WatchdogConfig;

    /* Read WD_CFG Register */
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_WdCfgReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /* Store register value */
    WatchdogConfig.Register = SpiFrame.Bits.Data;

    /* Disable Watchdog only if enabled */
    if (WatchdogConfig.Bits.WdEnable == ePmic_WatchdogEnabled)
    {
        WatchdogConfig.Bits.WdEnable = ePmic_WatchdogDisabled;

        /* Write WD_CFG Register */
        Spi_PmicDataTransfer(ePmic_Write,ePmic_WdCfgReg,(uint8_t)WatchdogConfig.Register);

        /* Update application register */
        PmicRegisterMapPtr->WdCfg = WatchdogConfig;
    }
}

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_UpdateWatchdogConfig
 *
 * Description :
 *     Updates the complete Window Watchdog configuration.
 *
 * Parameters :
 *     WatchdogConfiguration - Complete WD_CFG register configuration.
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// void Pmic_UpdateWatchdogConfig(Pmic_RegisterMap *PmicRegisterMapPtr,Pmic_WatchdogConfigType WatchdogConfiguration)
// {
//     Pmic_SpiFrameType       SpiFrame;
//     Pmic_WatchdogConfigType WatchdogRegister;

//     /* Read WD_CFG Register */
//     SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_WdCfgReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

//     WatchdogRegister.Register = SpiFrame.Bits.Data;

//     /* Update WD_CFG fields */
//     WatchdogRegister.Bits.WdReturnLongWindow  = WatchdogConfiguration.Bits.WdReturnLongWindow;
//     WatchdogRegister.Bits.WdPowerHold         = WatchdogConfiguration.Bits.WdPowerHold;
//     WatchdogRegister.Bits.WdEnable            = WatchdogConfiguration.Bits.WdEnable;
//     WatchdogRegister.Bits.WdMode              = WatchdogConfiguration.Bits.WdMode;
//     WatchdogRegister.Bits.WdTimeConfiguration = WatchdogConfiguration.Bits.WdTimeConfiguration;

//     /* Write WD_CFG Register */
//     Spi_PmicDataTransfer(ePmic_Write,ePmic_WdCfgReg,(uint8_t)WatchdogRegister.Register);

//     /* Update application register */
//     PmicRegisterMapPtr->WdCfg = WatchdogRegister;
// }

// void Pmic_UpdateConfig(Pmic_ConfigType *Config)
// {
//     Pmic_SpiFrameType SpiFrame;

//     /* WD_CFG */
//     SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read, ePmic_WdCfgReg, PMIC_DUMMY_DATA_DOUT_U32);
//     SpiFrame.Bits.Data = (uint8_t)Config->WatchdogCfg.Register;
//     Spi_PmicDataTransfer(ePmic_Write, ePmic_WdCfgReg, SpiFrame.Bits.Data);

//     /* STATE_CTRL */
//     SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read, ePmic_StateCtrlReg, PMIC_DUMMY_DATA_DOUT_U32);
//     SpiFrame.Bits.Data = (uint8_t)Config->StateCtrl.Register;
//     Spi_PmicDataTransfer(ePmic_Write, ePmic_StateCtrlReg, SpiFrame.Bits.Data);

//     /* SAFETY_CFG */
//     SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read, ePmic_SafetyCfgReg, PMIC_DUMMY_DATA_DOUT_U32);
//     SpiFrame.Bits.Data = (uint8_t)Config->SafetyCfg.Register;
//     Spi_PmicDataTransfer(ePmic_Write, ePmic_SafetyCfgReg, SpiFrame.Bits.Data);
// }

/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

 * Function Name : Pmic_Proc
 *
 * Description :
 *     Reads the requested PMIC register and updates the corresponding
 *     entry in the application register map.
 *
 * Parameters :
 *     PmicRegisterMapPtr : Pointer to the application register map.
 *     RegisterAddress    : PMIC register address to be read.
 *
 * Return :
 *     None
-----------------------------------------------------------------------------------------------------------------------------------------------------------*/
// void Pmic_Proc(Pmic_RegisterMap *PmicRegisterMapPtr,Pmic_RegisterAddressType RegisterAddress)
// {
//     Pmic_SpiFrameType SpiFrame;

//     /* Check for NULL pointer */
//     if (PmicRegisterMapPtr == NULL)
//     {
//         return;
//     }

//     /* Read requested PMIC register */
//     SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,RegisterAddress,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

//     /* Update corresponding application register */
//     switch (RegisterAddress)
//     {
//         /* Window Watchdog Configuration Register */
//         case ePmic_WdCfgReg:
//             PmicRegisterMapPtr->WdCfg.Register = SpiFrame.Bits.Data;
//             break;

//         /* LDO1 Configuration Register */
//         case ePmic_Ldo1CfgReg:
//             PmicRegisterMapPtr->Ldo1Config.Register = SpiFrame.Bits.Data;
//             break;

//         /* LDO2 Configuration Register */
//         case ePmic_Ldo2CfgReg:
//             PmicRegisterMapPtr->Ldo2Config.Register = SpiFrame.Bits.Data;
//             break;

//         /* LDO3 Configuration Register */
//         case ePmic_Ldo3CfgReg:
//             PmicRegisterMapPtr->Ldo3Config.Register = SpiFrame.Bits.Data;
//             break;

//         /* LDO4 Configuration Register */
//         case ePmic_Ldo4CfgReg:
//             PmicRegisterMapPtr->Ldo4Config.Register = SpiFrame.Bits.Data;
//             break;

//         /* LDO Control Register */
//         case ePmic_LdoCtrlReg:
//             PmicRegisterMapPtr->LdoControl.Register = SpiFrame.Bits.Data;
//             break;

//         /* Safety Configuration Register */
//         case ePmic_SafetyCfgReg:
//             PmicRegisterMapPtr->SafetyConfig.Register = SpiFrame.Bits.Data;
//             break;

//         /* State Control Register */
//         case ePmic_StateCtrlReg:
//             PmicRegisterMapPtr->StateControl.Register = SpiFrame.Bits.Data;
//             break;

//         /* State Status Register */
//         case ePmic_StateStatReg:
//             PmicRegisterMapPtr->StateStatus.Register = SpiFrame.Bits.Data;
//             break;

//         /* Wake Configuration Register */
//         case ePmic_WakeCfgReg:
//             PmicRegisterMapPtr->WakeConfig.Register = SpiFrame.Bits.Data;
//             break;

//         /* Wake Status Register */
//         case ePmic_WakeStatReg:
//             PmicRegisterMapPtr->WakeStatus.Register = SpiFrame.Bits.Data;
//             break;

//         /* ESM Control Register */
//         case ePmic_EsmCtrlReg:
//             PmicRegisterMapPtr->EsmControl.Register = SpiFrame.Bits.Data;
//             break;

//         /* ESM Configuration Register 1 */
//         case ePmic_EsmCfg1Reg:
//             PmicRegisterMapPtr->EsmConfig1.Register = SpiFrame.Bits.Data;
//             break;

//         /* ESM Configuration Register 2 */
//         case ePmic_EsmCfg2Reg:
//             PmicRegisterMapPtr->EsmConfig2.Register = SpiFrame.Bits.Data;
//             break;

//         /* ESM Error Status Register */
//         case ePmic_EsmErrStatReg:
//             PmicRegisterMapPtr->EsmErrorStatus.Register = SpiFrame.Bits.Data;
//             break;

//         /* Unsupported register */
//         default:
//             break;
//     }
// }




void Pmic_UpdateStatus(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    Pmic_SpiFrameType SpiFrame;

    SpiFrame.Register = Spi_PmicDataTransfer(
                            ePmic_Read,
                            ePmic_StateStatReg,
                            (uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /* Update application register */
    PmicRegisterMapPtr->StateStatus.Register = SpiFrame.Bits.Data;
}
/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_ConfigLdo1
 *
 * Description    : Configures the LDO1 output voltage, current limit,
 *                  and ramp time by updating the LDO1_CFG register.
 *
 * Preconditions  :
 *      - PMIC configuration registers shall be unlocked.
 *      - SPI communication shall be initialized.
 *                                                                                                                                          
 * Parameters     :
 *      None.
 *
 * Return Value   :
 *      None.
 *
 * Register Used  :
 *      LDO1_CFG Register (Offset : 0x1E)
 *
 **********************************************************************************************************************/
void Pmic_ConfigLdo1(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    Pmic_SpiFrameType  SpiFrame;
    Pmic_LdoConfigType Ldo1Configuration;

    /* Read current LDO1 configuration */
    SpiFrame.Register = Spi_PmicDataTransfer(
                            ePmic_Read,
                            ePmic_Ldo1CfgReg,
                            (uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /* Store register value */
    Ldo1Configuration.Register = SpiFrame.Bits.Data;

    /* Configure LDO1 Ramp Time */
    Ldo1Configuration.Bits.RampTime = ePmicLdoRampShort;

    /* Configure LDO1 Current Limit */
    Ldo1Configuration.Bits.CurrentLimit = ePmicLdoCurrentLimit0;

    /* Configure LDO1 Output Voltage */
    Ldo1Configuration.Bits.VoltageLevel = ePmicLdoVoltage3V30;

    /* Write updated LDO1 configuration */
    Spi_PmicDataTransfer(
        ePmic_Write,
        ePmic_Ldo1CfgReg,
        (uint8_t)Ldo1Configuration.Register);

    /* Update application register */
    // PmicRegisterMapPtr->Ldo1Cfg = Ldo1Configuration;
}



/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_ConfigWakeup
 *
 * Description    : Configures the WAKE input behaviour by updating the
 *                  WAKE_CFG register.
 *
 * Preconditions  :
 *      - SPI peripheral shall be initialized.
 *      - PMIC Configuration Registers shall be unlocked.
 *
 * Parameters     :
 *      None.
 *
 * Return Value   :
 *      None.
 *
 * Register Used  :
 *      WAKE_CFG Register (Offset : 0x12)
 *
 **********************************************************************************************************************/
void Pmic_ConfigWakeup(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    Pmic_SpiFrameType   SpiFrame;
    Pmic_WakeConfigType WakeConfiguration;

    /* Read current WAKE configuration */
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_WakeCfgReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /* Store register value */
    WakeConfiguration.Register = SpiFrame.Bits.Data;

    /* Configure WAKE1 */
    WakeConfiguration.Bits.Wake1Deglitch = ePmicWakeDeglitch2ms;
    WakeConfiguration.Bits.Wake1Standby  = ePmicWakeHighLevel;

    /* Configure WAKE2 */
    WakeConfiguration.Bits.Wake2Deglitch = ePmicWakeDeglitch2ms;
    WakeConfiguration.Bits.Wake2Standby  = ePmicWakeHighLevel;

    /* Write updated WAKE configuration */
    Spi_PmicDataTransfer(
        ePmic_Write,
        ePmic_WakeCfgReg,
        (uint8_t)WakeConfiguration.Register);

    /* Update application register */
    // PmicRegisterMapPtr->WakeCfg = WakeConfiguration;
}



/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_Init
 *
 * Description    : Initializes the PMIC by unlocking protected registers,
 *                  configuring required peripherals, disabling the watchdog,
 *                  and locking the protected registers.
 *
 * Preconditions  :
 *      - SPI peripheral shall be initialized.
 *      - PMIC shall be powered.
 *
 * Parameters     :
 *      None.
 *
 * Return Value   :
 *      None.
 *
 **********************************************************************************************************************/
void Pmic_Init(Pmic_RegisterMap *PmicRegisterMapPtr)
{
    /* Unlock Configuration Registers */
    Pmic_UnlockConfigRegisters();

    /* Configure PMIC */
    Pmic_ConfigLdo1(PmicRegisterMapPtr);
    Pmic_ConfigWakeup(PmicRegisterMapPtr);
    Pmic_DisableWatchdog(PmicRegisterMapPtr);

    /* Lock Configuration Registers */
    Pmic_LockConfigRegisters();
    /*
     * Optional PMIC Services
     *
     
     * Pmic_RequestSafeState();
     * Pmic_RequestResetMcu();
     * Pmic_RequestStandby();
     * Pmic_RequestOff();
     */
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_RequestSafeState
 *
 * Description    : Requests the PMIC to transition from ACTIVE state to
 *                  SAFE state by updating the STATE_CTRL register.
 *
 * Register Used  :
 *      STATE_CTRL Register
 *
 **********************************************************************************************************************/
void Pmic_RequestSafeState(void)
{
    Pmic_SpiFrameType  SpiFrame;
    Pmic_StateCtrlType StateControl;

    /**************************************************************************************************
     * Read STATE_CTRL Register.
     *************************************************************************************************/
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_StateCtrlReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /**************************************************************************************************
     * Store Current Register Value.
     *************************************************************************************************/
    StateControl.Register = SpiFrame.Bits.Data;

    /**************************************************************************************************
     * Request ACTIVE → SAFE State Transition.
     *************************************************************************************************/
    StateControl.Bits.StateRequest = ePmicStateReqActiveToSafe;

    /**************************************************************************************************
     * Write Updated STATE_CTRL Register.
     *************************************************************************************************/
    Spi_PmicDataTransfer(ePmic_Write,ePmic_StateCtrlReg,(uint8_t)StateControl.Register);
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_RequestResetMcu
 *
 * Description    : Requests RESET_MCU state.
 *
 * Register Used  :
 *      STATE_CTRL Register
 *
 **********************************************************************************************************************/
void Pmic_RequestResetMcu(void)
{
    Pmic_SpiFrameType  SpiFrame;
    Pmic_StateCtrlType StateControl;

    /**************************************************************************************************
     * Read STATE_CTRL Register.
     *************************************************************************************************/
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_StateCtrlReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    StateControl.Register = SpiFrame.Bits.Data;

    /**************************************************************************************************
     * Request RESET_MCU State.
     *************************************************************************************************/
    StateControl.Bits.StateRequest = ePmicStateReqResetMcu;

    /**************************************************************************************************
     * Write Updated STATE_CTRL Register.
     *************************************************************************************************/
    Spi_PmicDataTransfer(ePmic_Write,ePmic_StateCtrlReg,(uint8_t)StateControl.Register);
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_RequestStandby
 *
 * Description    : Requests the PMIC to enter STANDBY state.
 *
 * Register Used  :
 *      STATE_CTRL Register
 *
 **********************************************************************************************************************/
void Pmic_RequestStandby(void)
{
    Pmic_SpiFrameType  SpiFrame;
    Pmic_StateCtrlType StateControl;

    /**************************************************************************************************
     * Read STATE_CTRL Register.
     *************************************************************************************************/
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_StateCtrlReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    StateControl.Register = SpiFrame.Bits.Data;

    /**************************************************************************************************
     * Request STANDBY State.
     *************************************************************************************************/
    StateControl.Bits.StateRequest = ePmicStateReqStandby;

    /**************************************************************************************************
     * Write Updated STATE_CTRL Register.
     *************************************************************************************************/
    Spi_PmicDataTransfer(ePmic_Write,ePmic_StateCtrlReg,(uint8_t)StateControl.Register);
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_RequestOff
 *
 * Description    : Requests the PMIC to enter OFF state.
 *
 * Register Used  :
 *      STATE_CTRL Register
 *  
 **********************************************************************************************************************/
void Pmic_RequestOff(void)
{
    Pmic_SpiFrameType  SpiFrame;
    Pmic_StateCtrlType StateControl;

    /**************************************************************************************************
     * Read STATE_CTRL Register.
     *************************************************************************************************/
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_StateCtrlReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    StateControl.Register = SpiFrame.Bits.Data;

    /**************************************************************************************************
     * Request OFF State.
     *************************************************************************************************/
    StateControl.Bits.StateRequest = ePmicStateReqOff;

    /**************************************************************************************************
     * Write Updated STATE_CTRL Register.
     *************************************************************************************************/
    Spi_PmicDataTransfer(ePmic_Write,ePmic_StateCtrlReg,(uint8_t)StateControl.Register);
}


/*-----------------------------------------------------------------------------------------------------------------------------------------------------------
*
 * Function Name  : Pmic_GetCurrentState
 *
 * Description    : Reads the STATE_STAT register and returns the current
 *                  PMIC operating state.
 *
 * Preconditions  :
 *      - SPI peripheral shall be initialized.
 *      - PMIC shall be powered and accessible.
 *
 * Parameters     :
 *      None.
 *
 * Return Value   :
 *      Pmic_StateType
 *          Current PMIC operating state.
 *
 * Register Used  :
 *      STATE_STAT Register (Offset : 0x17)
 *
 **********************************************************************************************************************/
Pmic_StateType Pmic_GetCurrentState(void)
{
    Pmic_SpiFrameType      SpiFrame;
    Pmic_StateStatusType   StateStatus;

    /**************************************************************************************************
     * Read the STATE_STAT register.
     *************************************************************************************************/
    SpiFrame.Register = Spi_PmicDataTransfer(ePmic_Read,ePmic_StateStatReg,(uint8_t)PMIC_DUMMY_DATA_DOUT_U32);

    /**************************************************************************************************
     * Store the received STATE_STAT register value.
     *************************************************************************************************/
    StateStatus.Register = SpiFrame.Bits.Data;

    /**************************************************************************************************
     * Return the current PMIC state.
     *************************************************************************************************/
    return StateStatus.Bits.State;
}


// uint32_t error1=0,delay1,flag1=1;
// void PMIC_Proc(void)
// {
//   GetUserSPI(&select1);
    
//    if( select1 == PMIC)
//     {
//         switch(var1)
//         {
//             case config:
//             CS_Slave2();                                   
//             var1 = transmit;
//             break;

//             case transmit:
             
//             if(flag1 == 1)
//             {
//                 transmit_slave2();
//                 flag1 =0;

//             }
            
//            if(delay1++ == 5)
//            {
//             delay1 = 0;
//             var1 = Ack;
//            }
                
//             break;

//              case Ack:
//             if(master_ack != 0x0033)
//             {
//                 error1++;
//             }
       
//             var1 = Wait;

//             break;
            
//             case Wait:
            
//             break;
        
         

//         }
//     }
    

//         else
//         {
//             var1  = config;
//         }
// }