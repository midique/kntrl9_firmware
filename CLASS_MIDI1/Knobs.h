/*
 * Knobs.h
 *
 * Created: 20/04/2020 15:32:50
 *  Author: Koen
 */ 

#ifndef KNOBS_H_
#define KNOBS_H_

#define MAX_VALUE   127
#define LED_PIN     6

#define POTI_S0 0
#define POTI_S1 1
#define POTI_S2 30
#define IC_FADERS 5

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>


void Knobs_Init(void);
uint16_t knob_read();
void knob_set(uint8_t channel, uint8_t address);


#endif /* KNOBS_H_ */