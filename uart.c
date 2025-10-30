#include "at89c51rc2.h"
#include "timer.h"
#include "uart.h"
#include "cobs.h"

uint8_t start = 0;

uint8_t* send_buffer;
uint8_t receive_buffer[KAPACITET_BAFERA];
uint16_t bufferIndex = 0;
uint8_t end = 0;

void initUART(uint8_t PCON_reg, uint8_t SCON_reg, uint8_t BDRCON_reg, uint8_t BRL_reg){
	PCON &= 0x3F;
	PCON |= PCON_reg & 0xC0; //0x80

	SCON &= 0x0F;
	SCON |= SCON_reg & 0xF0; //0x50

	BDRCON &= 0xE0;
	BDRCON |= BDRCON_reg & 0x1F; // 0x1C

	BRL = BRL_reg; //253

	//TI = 1;
}

void intEn(uint8_t enable){
	ES = enable & 0x01;
}

void UART_int(void) interrupt 4{
	if(TI){
		TI = 0;

		if(!end){
			if(*(++send_buffer) == KRAJ_PORUKE){
				end = 1;
			}		
			SBUF = *send_buffer;
		}
	} else {
		uint8_t primljen_bajt;

		RI = 0;
		primljen_bajt = SBUF;
		receive_buffer[bufferIndex] = primljen_bajt;

		if(primljen_bajt == KRAJ_PORUKE){
			if(receive_buffer[0] != KRAJ_PORUKE){
				parseCOBS(receive_buffer);
			}
			buffer_empty();
		} else {
			bufferIndex = (bufferIndex + 1) % KAPACITET_BAFERA;	
		}
	}	
}

void send_message(uint8_t* message, uint8_t len){
	end = 0;
	send_buffer = code_message(message, len);
	SBUF = *send_buffer;
}

void buffer_empty(void){
	uint8_t i;
	for(i=0; i<KAPACITET_BAFERA; i++){
		receive_buffer[i] = 0x00;
	}
	bufferIndex = 0; 
}