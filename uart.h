#ifndef UART_H
#define UART_H
#include "utils.h"

#define KAPACITET_BAFERA 20
#define KRAJ_PORUKE 0x00

extern volatile uint8_t start;
extern volatile uint8_t* send_buffer;
extern volatile uint8_t receive_buffer[KAPACITET_BAFERA];
extern volatile uint16_t bufferIndex;

void initUART(uint8_t PCON_reg, uint8_t SCON_reg, uint8_t BDRCON_reg, uint8_t BRL_reg);
void UART_int(void);
void intEN(uint8_t enable);
void buffer_empty(void);
void receive_message(void);
void send_message(uint8_t* message, uint8_t len);
#endif