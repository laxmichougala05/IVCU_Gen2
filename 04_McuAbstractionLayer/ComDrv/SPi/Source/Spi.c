#include "Spi_Int.h"

static uint16_t Spi_receiveData[2] = {0};

void SPI_Init(void)
{
    /* SPIB PICO - MOSI */
    GPIO_setPinConfig(GPIO_30_SPIB_PICO);
    // GPIO_setPadConfig(30, GPIO_PIN_TYPE_STD);
    // GPIO_setQualificationMode(30, GPIO_QUAL_ASYNC);

    /* SPIB POCI - MISO */
    GPIO_setPinConfig(GPIO_6_SPIB_POCI);
    // GPIO_setPadConfig(17, GPIO_PIN_TYPE_STD);
    // GPIO_setQualificationMode(17, GPIO_QUAL_ASYNC);

    /* SPIB CLK */
    GPIO_setPinConfig(GPIO_14_SPIB_CLK);
    // GPIO_setPadConfig(9, GPIO_PIN_TYPE_STD);
    // GPIO_setQualificationMode(9, GPIO_QUAL_ASYNC);

    /* Software controlled CS */
    GPIO_setPinConfig(GPIO_59_GPIO59);
    GPIO_setDirectionMode(SPI_CS_GPIO, GPIO_DIR_MODE_OUT);
    GPIO_writePin(SPI_CS_GPIO, 1U);

    SPI_disableModule(SPIB_BASE);

    SPI_setConfig(SPIB_BASE,
                  DEVICE_LSPCLK_FREQ,
                  SPI_PROT_POL0PHA0,
                  SPI_MODE_CONTROLLER,
                  2000000,
                  16U);
    SPI_enableFIFO(SPIB_BASE);
    SPI_resetRxFIFO(SPIB_BASE);
    SPI_resetTxFIFO(SPIB_BASE);

    SPI_enableModule(SPIB_BASE);    
}

void Spi_Write_HighSideDriver(uint16_t data)
{
    SPI_CS_LOW();

    SPI_writeDataBlockingFIFO(SPIB_BASE, data);
    Spi_receiveData[0] = SPI_readDataBlockingFIFO(SPIB_BASE);
    
    SPI_CS_HIGH();
}

uint16_t Spi_Read_HighSideDriver(uint16_t txData)
{
    uint8_t i = 0;
    while(i<2)
    {
        SPI_CS_LOW();

        SPI_writeDataBlockingFIFO(SPIB_BASE, txData);
        Spi_receiveData[1] = SPI_readDataBlockingFIFO(SPIB_BASE);
        
        SPI_CS_HIGH();
        i++;
    }
    if(i == 2){i = 0;}
    return Spi_receiveData[1];
}

