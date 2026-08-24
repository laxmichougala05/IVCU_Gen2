#ifndef HIGHSIDEDRIVER_EXT_H_
#define HIGHSIDEDRIVER_EXT_H_

#include "driverlib.h"
#include "device.h"
#include <stdint.h>
#include <stdbool.h>

typedef enum
{
    HighSideDriver_CH_0 = 0U,
    HighSideDriver_CH_1,
    HighSideDriver_CH_2,
    HighSideDriver_CH_3,
    HighSideDriver_CH_4,
    HighSideDriver_CH_5,
    HighSideDriver_CH_6,
    HighSideDriver_CH_7
}eHighSideDriver_Channel;

typedef enum
{
    eHighSideDriver_ON = 1U,
    eHighSideDriver_OFF = 0U
}eHighSideDriver_OutputType;

extern eHighSideDriver_Channel channelType;
extern eHighSideDriver_OutputType on_off;

void HighSideDriver_Set_Output_Ctrl_Reg(eHighSideDriver_Channel channel,
                                        eHighSideDriver_OutputType OutputType);

#endif
