#include "timer.h"

// Definicije brojača za periode
// Ove vrednosti su bazirane na analizi originalnog koda
// 3600 prekida = ~1 sekunda
// 1250 prekida = ~340ms (za blinkanje)
// 180 prekida = ~5ms (za debounce)

#define PERIOD_SEKUNDA 3600
#define PERIOD_BLINK 1250
#define PERIOD_DEBOUNCE 180

// Globalne varijable iz .h fajla
volatile uint16_t ref_br_prekida = PERIOD_SEKUNDA; // Vraćeno na staro
volatile uint16_t br_prekida = 0;
volatile uint8_t timer_flag = 0;
volatile uint8_t sat_h = 0, sat_min = 0, sat_s = 0;
volatile uint8_t alarm_h = 0, alarm_min = 0, alarm_s = 0;
volatile uint8_t stanje = 0;
volatile uint8_t StartStop = 1;

// Novi flegovi
volatile uint8_t debounce_flag = 0;
volatile uint8_t blink_flag = 0;

// Brojači koje koristi SAMO ISR
static volatile uint16_t debounce_count = 0;
static volatile uint16_t blink_count = 0;


void init_timer(uint8_t tmod, uint8_t th1, uint8_t tl1){
	TMOD |= tmod & 0xF0; // Postavlja TMOD za Tajmer 1

	// U Modu 2 (8-bit auto-reload):
	// TH1 = Vrednost koja se RELOAD-uje
	// TL1 = Početna vrednost brojača

	TH1 = th1; // Postavi reload vrednost 
	TL1 = tl1; // Postavi početnu vrednost
}

void start_timer(void){
	TR1 = 1; // Startuj Tajmer 1
}

// 
// NOVA PREKIDNA RUTINA (ISR)
//
void timer_int(void) interrupt 3 {
    // NAPOMENA: Nema potrebe za resetovanjem TH1/TL1 jer je 8-bitni auto-reload mod
    
    // 1. Brojač za 1 sekundu (uvek radi)
    br_prekida++;
    if (br_prekida >= ref_br_prekida) { // ref_br_prekida je 3600
        br_prekida = 0;
        timer_flag = 1; // Signal za 'main' da je prošla 1 sekunda
    }

    // 2. Brojač za Debounce (uvek radi)
    debounce_count++;
    if (debounce_count >= PERIOD_DEBOUNCE) { // ~5ms
        debounce_count = 0;
        debounce_flag = 1; // Signal za 'main' da odradi debounce proveru
    }

    // 3. Brojač za Blinkanje (radi samo ako je alarm aktivan)
    //    'start_alarm' je globalna varijabla iz main.c
    if (start_alarm) {
        blink_count++;
        if (blink_count >= PERIOD_BLINK) { // ~340ms
            blink_count = 0;
            blink_flag = 1; // Signal za 'main' da promeni stanje LED
        }
    } else {
        blink_count = 0; // Resetuj brojač ako alarm nije aktivan
    }
}