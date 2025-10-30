#include "display.h"
#include <intrins.h>
#include "timer.h"

void initP1P3(void)
{ // inicijalizacija portova koji se koriste za LCD

	P1 = 0xE0;
	P3 = 0xF3;
}

// ISPRAVKA: Implementacija 'busy-wait' delay funkcija
// Ove funkcije su neophodne za inicijalizaciju LCD-a
// Vrednosti u petljama su aproksimacije i možda će ih trebati podesiti
void delay_ms(uint16_t ms){
	uint16_t i, j;
	for(i=0; i<ms; i++)
		for(j=0; j<112; j++); // Podesiti '112' ako je kašnjenje netačno
}

void delay_us(uint16_t us){
	uint16_t i;
	for(i=0; i<us; i++)
		_nop_(); // Pretpostavka da 1 _nop_ traje ~1us
}


// ISPRAVKA: 'wait' funkcije su bile logički neispravne.
// Sada pozivaju ispravne 'delay' funkcije.
void wait1s(void)
{ // cekaj 1s nakon inicijalizacije
	delay_ms(1000);
}

void wait50micro(void)
{
	delay_us(50);
}

void wait2ms(void)
{
	delay_ms(2);
}

void initDisplay(void)
{ // ovo je inicijalizacija displeja na cetvorobitni rezim rada.

	initP1P3();

	wait1s(); // Sada će ova funkcija zaista čekati 1 sekund

	LCD_RS = 0; // functionset
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0; 
	LCD_D5 = 1;
	LCD_D4 = 0; 
	LCD_EN = 0; 

	wait50micro(); // Sada će ova funkcija čekati 50us

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 1;
	LCD_D4 = 0;
	LCD_EN = 0;

	_nop_();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 1;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;

	wait50micro();

	// display on, cursor on, blink on
	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;

	_nop_();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 1;
	LCD_D6 = 1;
	LCD_D5 = 1;
	LCD_D4 = 1;
	LCD_EN = 0;

	wait50micro();

	// display clear
	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;

	_nop_();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 1;
	LCD_EN = 0;

	wait2ms(); // Sada će ova funkcija čekati 2ms
	wait2ms();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;

	_nop_();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 1;
	LCD_D5 = 1;
	LCD_D4 = 0;
	LCD_EN = 0;
	
	wait50micro();
	wait2ms();
	
	LCD_BL = 1;
}

void clearDisplay(void)
{ // funkcija koja brise sve sto pise na displeju
	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;

	_nop_();

	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 1;
	LCD_EN = 0;
	wait2ms();
	wait2ms();
}

bit getbit(uint8_t n, uint8_t k)
{// funkcija koja vraca bit koji se nalazi na poziciji n
	uint8_t mask = 1 << k;
	uint8_t masked_n = n & mask;
	bit thebit = masked_n >> k;
	return thebit;
}

void writeChar(uint8_t karakter)
{ // funkcija koja pise 1 karakter na displej
	LCD_RS = 1;
	LCD_EN = 1;
	LCD_D7 = getbit(karakter, 7);
	LCD_D6 = getbit(karakter, 6);
	LCD_D5 = getbit(karakter, 5);
	LCD_D4 = getbit(karakter, 4);
	LCD_EN = 0;
	_nop_();
	LCD_EN = 1;
	LCD_D7 = getbit(karakter, 3);
	LCD_D6 = getbit(karakter, 2);
	LCD_D5 = getbit(karakter, 1);
	LCD_D4 = getbit(karakter, 0);
	LCD_EN = 0;
	wait50micro();
}

void writeLine(uint8_t *message)
{ // funkcija koja pise jedan string na displej
	uint8_t n = 0;
	while (message[n] != '\0')
	{
		writeChar(message[n]);
		n++;
	}
}

void newLine(void)
{ // funkcija za prelazak u novi red na lcdu
	LCD_RS = 0;
	LCD_EN = 1;
	LCD_D7 = 1;
	LCD_D6 = 1;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;
	_nop_();
	LCD_EN = 1;
	LCD_D7 = 0;
	LCD_D6 = 0;
	LCD_D5 = 0;
	LCD_D4 = 0;
	LCD_EN = 0;
	wait2ms();
	wait2ms();
}

void refreshDisplay(void){
	//refresovanje displeja -> svaka sekunda se ispisuje!
	clearDisplay();
	writeChar(sat_h / 10 + '0');
	writeChar(sat_h % 10 + '0');
	writeChar(':');
	writeChar(sat_min / 10 + '0');
	writeChar(sat_min % 10 + '0');
	writeChar(':');
	writeChar(sat_s / 10 + '0');
	writeChar(sat_s % 10 + '0');

	newLine();	//prelazak u novi red
	writeChar(alarm_h / 10 + '0');
	writeChar(alarm_h % 10 + '0');
	writeChar(':');
	writeChar(alarm_min / 10 + '0');
	writeChar(alarm_min % 10 + '0');
	writeChar(':');
	writeChar(alarm_s / 10 + '0');
	writeChar(alarm_s % 10 + '0');
}