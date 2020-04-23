/*
 * Channel.h
 *
 * Created: 23/04/2020 13:36:01
 *  Author: Koen
 */ 


#ifndef CHANNEL_H_
#define CHANNEL_H_

#define HISTORY_SIZE 10
#define NUM_CHANNELS 6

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
	bool has_changed;
	
} knob_t;

typedef struct
		{
			// The number of the channel (0-7)
			uint8_t  number;
			
			// Knobs
			knob_t top;
			knob_t bottom;
			knob_t fader;
			
			// Value history to calculate moving average
			
			uint16_t top_knob_value_history[HISTORY_SIZE];
			uint16_t bottom_knob_value_history[HISTORY_SIZE];
		} channel_t;
		
void SetupChannels(channel_t* ptrChannels);
uint8_t GetAddress(uint8_t channel_number);
uint8_t GetMasterAddress(uint8_t channel_number);
void SelectChannel(channel_t *channel);

uint16_t GetValue(knob_t *knob, double max);

#endif /* CHANNEL_H_ */