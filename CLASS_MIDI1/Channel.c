/*
* Channel.c
*
* Created: 23/04/2020 14:28:16
*  Author: Koen
*/
#include "Channel.h"

void Channels_Init(channel_t* ptrChannels, mode_settings_t *mode_settings)
{
	for(uint8_t i = 0; i < NUM_CHANNELS; i++)
	{
		channel_t c;
		
		c.number = i;
		
		switch (i)
		{
			case 8:
			c.knobs[0].mux_address = 0b00001;
			c.knobs[0].adc_address = GetMasterAddress(i);
			c.knobs[1].mux_address = 0b00001;
			c.knobs[1].adc_address = GetMasterAddress(i);
			c.knobs[2].mux_address = 0b00001;
			c.knobs[2].adc_address = GetMasterAddress(i);
			break;
			default:
			c.knobs[0].mux_address = 0b00101;
			c.knobs[0].adc_address = GetAddress(i);
			c.knobs[1].mux_address = 0b00110;
			c.knobs[1].adc_address = GetAddress(i);
			c.knobs[2].mux_address = 0b00000;
			c.knobs[2].adc_address = GetAddress(i);
			break;
		}
		
		for (uint8_t b = 0; b < 3; b++)
		{
			uint8_t button_index = (i * 3) + b;
			c.knobs[b].midi_control_number = mode_settings->knob_cc_identifiers[button_index];
			c.knobs[b].midi_channel_number = mode_settings->knob_cc_channels[button_index];
			c.knobs[b].shift_midi_control_number = mode_settings->knob_shift_cc_identifiers[button_index];
			c.knobs[b].shift_midi_channel_number = mode_settings->knob_shift_cc_channels[button_index];
		}
		
		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			c.knobs[0].value_history[j] = 0;
			c.knobs[1].value_history[j] = 0;
			c.knobs[2].value_history[j] = 0;
		}
		
		ptrChannels[i] = c;
	}
}

uint8_t GetMasterAddress(uint8_t channel_number)
{
	// TODO
	return 0;
}

uint8_t GetAddress(uint8_t channel_number)
{
	uint8_t mux_address;

	switch(channel_number)
	{
		case 0:
		mux_address = 0b011;
		break;
		case 1:
		mux_address = 0b000;
		break;
		case 2:
		mux_address = 0b001;
		break;
		case 3:
		mux_address = 0b010;
		break;
		case 4:
		mux_address = 0b100;
		break;
		case 5:
		mux_address = 0b110;
		break;
		case 6:
		mux_address = 0b111;
		break;
		case 7:
		mux_address = 0b101;
		break;
		default:
		mux_address = 0b000;
	}
	
	// Move bits to the right position to match the pins
	return (mux_address & 0b001) << 2 | (mux_address & 0b010) << 2 | (mux_address & 0b100) << 3;
}