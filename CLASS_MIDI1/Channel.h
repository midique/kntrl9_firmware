/*
 * Channel.h
 *
 * Created: 23/04/2020 13:36:01
 *  Author: Koen
 */ 


#ifndef CHANNEL_H_
#define CHANNEL_H_


#include <stdint.h>
#include <stdbool.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "Settings.h"
#include "Knobs.h"

typedef struct
		{
			// The number of the channel (0-NUM_CHANNELS-1)
			uint8_t number;
			// The knobs on this channel
			knob_t knobs[3];
		} channel_t;
		
channel_t channels[NUM_CHANNELS];
		
void Channels_Init(channel_t* ptrChannels, mode_settings_t *mode_settings);
uint8_t GetADCAddress(uint8_t channel_number);
uint8_t GetMasterAddress(uint8_t channel_number);
void SelectChannel(channel_t *channel);

#endif /* CHANNEL_H_ */