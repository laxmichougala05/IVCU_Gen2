
#ifndef DEM_CFG_H
#define DEM_CFG_H

#include "driverlib.h"
#include "device.h"

#define DEM_MAX_EVENT_COUNT   3


#define DTC_ADC_HIGH           0x1001
#define DTC_ADC_LOW            0x1002
#define DTC_THR_HIGH           0x1103


// typedef enum
// {
//     DEM_EVENT_STATUS_PASSED = 0,
//     DEM_EVENT_STATUS_FAILED
// } Dem_EventStatusType;

typedef uint16_t Dem_EventStatusType;

#define DEM_EVENT_STATUS_PASSED  0
#define DEM_EVENT_STATUS_FAILED   1
typedef uint16_t Dem_DTCType;
typedef uint16_t Dem_EventIdType;

/* Runtime memory structure */

typedef struct
{
    Dem_DTCType dtc;
    Dem_EventStatusType status;
    uint16_t occurrenceCount;
    uint16_t agingCounter;
    uint16_t freezeFrame;
} Dem_EventMemoryType;


typedef struct
{
    uint32_t DtcCode;
    uint8_t HealingCycles;
} Dem_EventConfigType;

extern const Dem_EventConfigType Dem_EventConfig[DEM_MAX_EVENT_COUNT];

#endif









