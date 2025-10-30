#include "at89c51rc2.h"
#include "cobs.h"
#include "utils.h"
#include "timer.h"
#include "uart.h"

/*
====== PRVI RED ==> SAT ==============
SAT_H 0x01 0x01 -> 0x03 0x01 0x01 0x00	|
SAT_M 0x01 0x02 -> 0x03 0x01 0x02 0x00	|=> +1
SAT_S 0x01 0x03 -> 0x03 0x01 0x03 0x00	|
=======================================

====== DRUGI RED ==> VREME ALARMA ======
ALARM_H 0x02 0x01 -> 0x03 0x02 0x01 0x00 |
ALARM_M 0x02 0x02 -> 0x03 0x02 0x02 0x00 |=> +1
ALARM_S 0x02 0x03 -> 0x03 0x02 0x03 0x00 |
========================================

============ START/STOP ==============
START 0x03 0x01 -> 0x03 0x03 0x01 0x00
STOP  0x03 0x02 -> 0x03 0x03 0x02 0x00
======================================
*/
																				   	
uint8_t message_OK[] = {0x01};
uint8_t message_ERROR[] = {0x00};

uint8_t* code_message(uint8_t* message, uint8_t len){
	uint8_t i, zero_index = 0;
	static uint8_t coded_message[KAPACITET_BAFERA];

	for(i=0; i<len; i++){
	//Ako je trenutni bajt 0, na mesto prethodne se upisuje nula
		if(message[i]==0){ //ako naidjes na nulu
			coded_message[zero_index] = (i+1) - zero_index;
			zero_index = i+1;	//azuriraj indkes za sledecu iteraciju
		} else {
			coded_message[i+1] = message[i];
		}
	}

	coded_message[zero_index] = (len + 1) - zero_index;
	coded_message[len+1] = 0;

	return coded_message;
}

uint8_t* decode_message(uint8_t* coded_message){
	uint8_t decoded_message[KAPACITET_BAFERA];
	uint8_t len=0, i=0, j=0, zero_pos;
	
	while(coded_message[i] != KRAJ_PORUKE){
		len++;
		i++;
	}
	len++;

	zero_pos = coded_message[0];
	for(i =1; i<len; i++){
		if(i == zero_pos){
			decoded_message[j++] = 0x00;
			zero_pos = i + coded_message[i];
		} else {
			decoded_message[j++] = coded_message[i];
		}
	}

	return decoded_message;
}

void parseCOBS(uint8_t* message) {
    uint8_t* decoded_message = decode_message(message);

    if (decoded_message[0] == 0x01) { // Prvi red: SAT
        if (decoded_message[1] == 0x01) { // SAT_H (sati)
            sat_h += 1;
            if (sat_h > 23) {
                sat_h = 0;
            }
            send_message(message_OK, sizeof(message_OK)); // Posalji potvrdu
        } else if (decoded_message[1] == 0x02) { // SAT_M (minute)
            sat_min += 1;
            if (sat_min > 59) {
                sat_min = 0;
            }
            send_message(message_OK, sizeof(message_OK)); // Posalji potvrdu
        } else if (decoded_message[1] == 0x03) { // SAT_S (sekunde)
            sat_s += 1;
            if (sat_s > 59) {
                sat_s = 0;
            }
            send_message(message_OK, sizeof(message_OK)); // Posalji potvrdu
        }
    } else if (decoded_message[0] == 0x02) { // Drugi red: ALARM
        if (decoded_message[1] == 0x01) { // ALARM_H (sati)
            alarm_h += 1;
            if (alarm_h > 23) {
                alarm_h = 0;
            }
            send_message(message_OK, sizeof(message_OK));
        } else if (decoded_message[1] == 0x02) { // ALARM_M (minute)
            alarm_min += 1;
            if (alarm_min > 59) {
                alarm_min = 0;
            }
            send_message(message_OK, sizeof(message_OK));
        } else if (decoded_message[1] == 0x03) { // ALARM_S (sekunde)
            alarm_s += 1;
            if (alarm_s > 59) {
                alarm_s = 0;
            }
            send_message(message_OK, sizeof(message_OK));
        }
    } else if (decoded_message[0] == 0x03) { // START/STOP
        if (decoded_message[1] == 0x01) { // START
            StartStop = 1; // Aktiviraj sat
            send_message(message_OK, sizeof(message_OK));
        } else if (decoded_message[1] == 0x02) { // STOP
            StartStop = 0; // Zaustavi sat
            send_message(message_OK, sizeof(message_OK));
        }
    } else {
        send_message(message_ERROR, sizeof(message_ERROR)); // Posalji gresku ako poruka nije prepoznata
    }
}