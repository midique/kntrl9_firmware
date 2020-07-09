/*
 * Channel.h
 *
 * Created: 23/04/2020 13:36:01
 *  Author: Koen
 */ 


#ifndef CHANNEL_H_
#define CHANNEL_H_

#define HISTORY_SIZE 20
#define NUM_CHANNELS 8
#define LIVE_CHANNEL 8
// The diff that triggers a knob change (+/-)
#define DIFF_THRESHOLD 3

#include <stdint.h>
#include <stdbool.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>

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
	
} knob_t;

typedef struct
		{
			// The number of the channel (0-7)
			uint8_t  number;
			knob_t knobs[3];
			
		} channel_t;
		
void SetupChannels(channel_t* ptrChannels);
uint8_t GetAddress(uint8_t channel_number);
uint8_t GetMasterAddress(uint8_t channel_number);
void SelectChannel(channel_t *channel);

uint16_t GetValue(knob_t *knob, uint8_t max);

#endif /* CHANNEL_H_ */