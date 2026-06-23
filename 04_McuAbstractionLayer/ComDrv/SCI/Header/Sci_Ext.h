#ifndef SCI_EXT_H_
#define SCI_EXT_H_

#include "driverlib.h"
#include "device.h"



void Uart_Init(Void);
void Uart_Transmit(void);
void Uart_ReceiveData(void);


__interrupt void Uart_RxISR(void);
__interrupt void Uart_TxISR(void);

#endif