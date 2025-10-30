//#include "at89c51rc2.h"
#include "utils.h"
#include "gpio.h"
#include "timer.h"
#include "uart.h"
#include "cobs.h"
#include "display.h"

/*
Implementirati program za rad digitalnog sata sa alarmom. Vreme se sastoji od sata, minuta i 
sekunde. Vremena se prikazuju na displeju u formatu: Sat:Min:Sek. U prvom redu displeja prikazuje se 
trenutno vreme, u drugom vreme alarma. Prikazivanje vremena je potrebno uraditi na svaku sekundu. 
Zadavanje vremena i alarma se zadaje preko tastera. Potrebno je osmisliti protokol za zadavanje trenutnog 
vremena i alarma i implementirati ga. Kad se trenutno vreme poklopi sa vremenom alarma potrebno je 
poslati poruku COBS protokolom.
*/

/*
Protokol Tastera:
P0.0 -> Start/Stop (StartStop varijabla)
P0.7 -> Promena Stanja (stanje varijabla, 0-5)
P0.1 -> Inkrementiraj (+1)
*/

volatile uint8_t start_alarm = 0;
uint8_t alarm_msg[] = "ALARM"; // Poruka za COBS

void main(void){

	uint8_t tmod = 0x20;
	
	// Nove varijable za debouncing (premeštene iz ISR-a)
	uint8_t tren_sat_h = 0, pret_sat_h = 0, sat_count = 0, tren_sat_s = 0;
	uint8_t tren_alarm_h = 0, pret_alarm_h = 0, alarm_count = 0, tren_alarm_s = 0;
	uint8_t tren_StartStop_h = 0, pret_StartStop_h = 0, StartStop_count = 0, tren_StartStop_s = 0;
	uint8_t tren_stanje_h = 0, pret_stanje_h = 0, stanje_count = 0, tren_stanje_s = 0;
													
	//INICIJALIZACIJA
	initGPIO();
	initUART(0x80, 0x50, 0x1C, 253);
	init_timer(tmod, 0x47, 0x47); // Vrednost 0x47 za ~27.7us (3600*27.7us = 1s)
	initDisplay();
	start_timer();
	intEN(1);

	while(1){

	// =======================================================
	// DEBOUNCING LOGIKA (radi svakih ~5ms)
	// =======================================================
	if (debounce_flag) {
		debounce_flag = 0; // Resetuj fleg

		// --- Debounce za Taster P0.1 (Sat +) ---
		tren_sat_h = P0_1;
		if(tren_sat_h == pret_sat_h){
			if(++sat_count == 5){ 
				tren_sat_s = tren_sat_h;
			}
		} else {
			sat_count = 0;
			pret_sat_h = tren_sat_h;
		}

		// --- Debounce za Taster P0.0 (Start/Stop) ---
		tren_StartStop_h = P0_0;
		if(tren_StartStop_h == pret_StartStop_h){
			if(++StartStop_count == 5){
				tren_StartStop_s = tren_StartStop_h;
			}
		} else {
			StartStop_count = 0;
			pret_StartStop_h = tren_StartStop_h;
		}

		// --- Debounce za Taster P0.7 (Promena stanja) ---
		tren_stanje_h = P0_7;
		if(tren_stanje_h == pret_stanje_h){
			if(++stanje_count == 5){
				tren_stanje_s = tren_stanje_h;
			}
		} else {
			stanje_count = 0;
			pret_stanje_h = tren_stanje_h;
		}
	} // kraj debounce bloka


	// =======================================================
	// LOGIKA SATA (radi svake 1 sekunde)
	// =======================================================
	if(timer_flag == 1){
		timer_flag = 0; // Resetuj fleg

		// 1. Inkrementiraj vreme (samo ako je StartStop aktivan)
		if(StartStop){
			sat_s++;
			if(sat_s > 59){
				sat_s = 0;
				sat_min++;
				if(sat_min > 59){
					sat_min = 0;
					sat_h++;
					if(sat_h > 23){
						sat_h = 0;
					}
				}
			}
		}

		// 2. Proveri da li je alarm aktivan
		if((sat_h == alarm_h) && (sat_min == alarm_min) && (sat_s == alarm_s) && StartStop){
			if (start_alarm == 0) {
				// Alarm je UPRAVO POČEO
				clearDisplay();
				writeLine("Ring Ring!"); 
				send_message(alarm_msg, 5);
			}
			start_alarm = 1;
		} else {
			if (start_alarm == 1) {
				// Alarm je UPRAVO PRESTAO
				P2 = 0x00; // Ugasi LED za svaki slučaj
			}
			start_alarm = 0;
		}

		// 3. Osveži displej (samo ako alarm NIJE aktivan)
		if(!start_alarm){
			refreshDisplay();
		}
	} // kraj 1-sec bloka


	// =======================================================
	// LOGIKA BLINKANJA (radi svakih ~340ms, samo kad je alarm aktivan)
	// =======================================================
	if(blink_flag == 1){
		blink_flag = 0; // Resetuj fleg

		if(start_alarm){ // Dupla provera
			P2 = ~P2; // Blinkaj LED
		}
	}


	// =======================================================
	// PROVERA TASTERA (radi stalno)
	// =======================================================
	if(tren_sat_s == 0){ // Taster P0.1 pritisnut (debouncovan)
		switch(stanje){
			case 0: if(sat_h < 23) sat_h++; else sat_h = 0; break;
			// ISPRAVKA: Popunjeni ostali slučajevi
			case 1: if(sat_min < 59) sat_min++; else sat_min = 0; break;
			case 2: if(sat_s < 59) sat_s++; else sat_s = 0; break;
			case 3: if(alarm_h < 23) alarm_h++; else alarm_h = 0; break;
			case 4: if(alarm_min < 59) alarm_min++; else alarm_min = 0; break;
			case 5: if(alarm_s < 59) alarm_s++; else alarm_s = 0; break;
		}
		if(!start_alarm) refreshDisplay(); // Odmah osveži
		tren_sat_s = 1; // Ručno resetuj fleg tastera
	}

	if(tren_StartStop_s == 0){ // Taster P0.0 pritisnut
		StartStop = ~StartStop;
		tren_StartStop_s = 1; // Ručno resetuj
	}

	if(tren_stanje_s == 0){ // Taster P0.7 pritisnut
		if(stanje < 5) stanje++; else stanje = 0;
		tren_stanje_s = 1; // Ručno resetuj
	}

} // kraj while(1)
}