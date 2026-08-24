#ifndef SPI_INT_H_
#define SPI_INT_H_

/*--------------------------------------------------------------------------------------------------------------------
 * Header Files
 *-------------------------------------------------------------------------------------------------------------------*/
#include "Spi_Ext.h"

#define SPI_CS_GPIO             59U

#define SPI_CS_HIGH()           GPIO_writePin(SPI_CS_GPIO, 1)
#define SPI_CS_LOW()            GPIO_writePin(SPI_CS_GPIO, 0)

/* Initialize SPI peripheral */


#endif
