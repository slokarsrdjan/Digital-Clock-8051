#include "at89c51rc2.h"
#include "gpio.h"

void initGPIO(void){
	P0 = 0xFF;	//tasteri -> ni jedan nije pritisnut
	//P1 = 0xE0;
	P2 = 0x00;	//didoe -> nisu upaljene
	//P3 = 0xF3;
}

//P1 i P3 cu inicijalzovati kod displaya!!!

/*
P1 = 1110 0000
Postavlja P1_0 - P0_3  na niski nivo jer se ta tri pina koriste
za komunukaciju sa LCD-om i ne trebaju nam nezeljeni signali

P3 = 1111 0011
P3_2 RS - register select
P3_3 EN - enable
-> ovi pinovi se koriste za kontrolu LCD.
Ovakva konfiguracija omogucava pravilnu sinhronizaciju i 
kontrolu nad displejem
*/
