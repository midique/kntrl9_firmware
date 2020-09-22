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

#define TAPER_A 0
#define TAPER_B 1
#define TAPER TAPER_B

// The diff that triggers a knob change (+/-)
#define DIFF_THRESHOLD 2

#define HISTORY_SIZE 20

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdbool.h>

typedef struct
{
	uint8_t mux_address;
	uint8_t adc_address;
	uint16_t value_history[HISTORY_SIZE];
	uint16_t value_history_total;
	uint16_t value_average;
	uint16_t previous_value_average;
	
	uint8_t history_index;
	
	bool has_changed;
	
	// The MIDI channel number (0-15 = 1-16)
	uint8_t midi_channel_number;
	
	// The MIDI control number for CC (0-127)
	uint8_t midi_control_number;
	
	// The MIDI channel number (0-15 = 1-16)
	uint8_t shift_midi_channel_number;
	
	// The MIDI control number for CC (0-127)
	int8_t shift_midi_control_number;	
} knob_t;

void Knobs_Init(void);
uint16_t knob_read();
void knob_set(uint8_t channel, uint8_t address);
void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number);
uint16_t GetKnobValue(knob_t *knob, uint16_t max);
uint16_t GetLinearValue(uint16_t logaritmic_value, uint16_t max);

#endif /* KNOBS_H_ */