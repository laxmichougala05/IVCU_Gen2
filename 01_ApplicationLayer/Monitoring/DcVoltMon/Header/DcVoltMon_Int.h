/*-----------------------------------------------------------------------------------------------------------------------------------------------------------

Copyright (c) 2018 iSyriuS engineering Germany Pvt. Ltd. - All Rights Reserved.

Module Name: DC volt Monitoring Internal file

File Name  : DcVoltMon_Int.h

Description: This is the DcVoltMon private header.

Version    : 1.0

Date       : 29/10/2025

----------------------------------------------------------------------------------------------------------------------------------------------------------------*/

#ifndef _DCVOLT_MON_INT_H_
#define _DCVOLT_MON_INT_H_ 

/*------------------------------------------------------------- Import Module Include Section ------------------------------------------------------------------*/
#include "DcVoltMon_Ext.h"
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------- Global Macros ----------------------------------------------------------------------------------*/
#define DcVoltMon_TOT_NUM_OF_SENSORS    (8U )
#define DcVoltMon_SIZE_OF_BUFF          (10U)
#define DcVoltMon_VOLT_TOOHIGH_THD      (17U)  /* (in volt)  The range too high threshold for Voltage Sensors */
#define DcVoltMon_VOLT_TOOLOW_THD       (6U )  /* (in volt)   The range too low threshold for Voltage Sensors */
#define DcVoltMon_VOLT_PLAUSI_THD       (1.5F) /* (in volt ) The plausibilisation threshold between the internal voltage Sensors */
#define DcVoltMon_LDO_VOLT_TOOHIGH_THD  (6U )  /* (in volt)  The range too high threshold for Voltage Sensors */
#define DcVoltMon_LDO_VOLT_TOOLOW_THD   (4U)  /* (in volt)   */
#define DcVoltMon_FALUT_THD             (5U)
#define DcVoltMon_SIZEOFBUFF            (10U)
/*--------------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------- Local Typedefs ---------------------------------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------------*/

/* ------------------------------------------------------------ Global Definitions -------------------------------------------------------------------------------*/


/* float32 DcVoltMon_LdoVoltMeasPlausiThd_U32 = 1.5 ;  TBD (in volt ) The plausibilisation threshold between the internal voltage Sensors */

/* Buffer to store physical sensor value */
extern float32 DcVoltMon_Vbat1PhyValue_F32;
extern float32 DcVoltMon_Vbat2PhyValue_F32;
extern float32 DcVoltMon_LdoPhyValue_F32;

/* Fault buffer for THigh ,TLow  monitoring */
extern uint32 DcVoltMon_VbatTooHighBuff_A[DcVoltMon_SIZE_OF_BUFF];
extern uint32 DcVoltMon_VbatTooLowBuff_A[DcVoltMon_SIZE_OF_BUFF];
extern uint32 DcVoltMon_VbatPlausiBuff_A[DcVoltMon_SIZE_OF_BUFF];

extern uint32 DcVoltMon_LdoTooHighBuff_A[DcVoltMon_SIZE_OF_BUFF];
extern uint32 DcVoltMon_LdoTooLowBuff_A[DcVoltMon_SIZE_OF_BUFF];

/* Fault index buffer for THigh ,TLow  monitoring */
extern uint8 DcVoltMon_VbatTooHighIndex_U8;
extern uint8 DcVoltMon_VbatTooLowIndex_U8;
extern uint8 DcVoltMon_VbatPlausiIndex_U8;
extern uint8 DcVoltMon_LdoTooHighIndex_U8;
extern uint8 DcVoltMon_LdoTooLowIndex_U8 ;


/*---------------------------------------------------------------------------------------------------------------------------------------------------------------*/

/*------------------------------------------------------------------- Static Function Declarations --------------------------------------------------------*/

/*---------------------------------------------------------------------------------------------------------------------------------------------------------*/

#endif    /* _DCVOLT_MON_INT_H_ */




