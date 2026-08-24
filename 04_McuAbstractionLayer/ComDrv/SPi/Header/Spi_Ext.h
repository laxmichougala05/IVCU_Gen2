#ifndef SPI_EXT_H_
#define SPI_EXT_H_

#include "driverlib.h"
#include "device.h"
#include "spi.h"
#include <stdint.h>
#include <stdbool.h>

void SPI_Init(void);

void Spi_Write_HighSideDriver(uint16_t data);

uint16_t Spi_Read_HighSideDriver(uint16_t txData);

#endif
