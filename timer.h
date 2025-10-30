#ifndef TIMER_H
#define TIMER_H

#include "utils.h"

extern volatile uint16_t ref_br_prekida;	//referentna vrednost broja prekia
extern volatile uint16_t br_prekida;
extern volatile uint8_t timer_flag;		//kada je na 1, treba da se menja stanje dioda

extern volatile uint8_t sat_h;
extern volatile uint8_t sat_min;
extern volatile uint8_t sat_s;

extern volatile uint8_t alarm_h;
extern volatile uint8_t alarm_min;
extern volatile uint8_t alarm_s;

extern volatile uint8_t stanje;

extern volatile uint8_t StartStop;		

// Novi flegovi koje postavlja ISR
extern volatile uint8_t debounce_flag;	// Fleg za pokretanje debouncing-a
extern volatile uint8_t blink_flag;		// Fleg za blinkanje LED dioda

void timer_int(void);		//prekid tajmera
void init_timer(uint8_t tmod, uint8_t th1, uint8_t tl1); 	//inicijalizacija tajmera
void start_timer(void);	

extern volatile uint8_t start_alarm;

#endif