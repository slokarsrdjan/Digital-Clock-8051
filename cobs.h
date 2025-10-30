#ifndef COBS_H
#define COBS_H

#include "utils.h"

uint8_t* code_message(uint8_t* message, uint8_t len);
uint8_t* decode_message(uint8_t* coded_message);
void parseCOBS(uint8_t* message);

#endif

/*										  
SERIJSKA KOMUNIKACIJA

PCON -> upravljanje rezimima napajanja, takodje kontrolise frekvenciju oscilatora
	 -> treba 0x80 == 1000 0000
	 -> bit7 = 1 => brzina prenosa je udvostrucena
	 -> bit0 = 0 => nije Idle mod

SCON -> kljucan za serijsku komunikaciju; postavlja mod rada
	 ->	kontrola prijema i slanja podataka

BDRCON -> upravlja brzinom prenosa podataka

BRL -> koristi se zajedno sa BDRCON registrom
	-> vrednost u ovom registru odredjuje tacnu brzinu prenosa

*/