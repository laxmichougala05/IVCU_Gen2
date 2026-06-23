#include "Dem_cfg.h"

const Dem_EventConfigType Dem_EventConfig[DEM_MAX_EVENT_COUNT] =
{
    {
        .DtcCode = DTC_ADC_HIGH,
        .HealingCycles = 2
    },
    {
        .DtcCode = DTC_ADC_LOW,
        .HealingCycles = 2
    },
     {
        .DtcCode = DTC_THR_HIGH, 
        .HealingCycles = 2
    }
};