#ifndef DEM_H
#define DEM_H

#include "Dem_Cfg.h"

void Dem_Init(void);

void Dem_StartOperationCycle(void);

void Dem_ReportErrorStatus(Dem_EventIdType EventId, Dem_EventStatusType status, uint16_t AdcValue);

void Dem_EndOperationCycle(void);

void Dem_ClearDTC(void);



#endif