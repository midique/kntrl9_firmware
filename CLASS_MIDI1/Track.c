/*
* Track.c
*
* Created: 23/04/2020 14:28:16
*  Author: Koen
*/
#include "Track.h"

void Track_Init(track_t* ptrTracks, mode_settings_t mode_settings)
{
	for(uint8_t i = 0; i < NUM_TRACKS; i++)
	{
		track_t c;
		
		c.number = i;
		
		switch (i)
		{
			case 8:
				// This is the master track, all potis are on the same multiplexer.
				c.knobs[0].mux_address = 0b00001;
				c.knobs[0].adc_address = 0b00100100;
				c.knobs[1].mux_address = 0b00001;
				c.knobs[1].adc_address = 0b00101000;
				c.knobs[2].mux_address = 0b00001;
				c.knobs[2].adc_address = 0b00101100;
			break;
			default:
				// Each row has its own multiplexer
				c.knobs[0].mux_address = 0b00101;
				c.knobs[0].adc_address = Track_GetADCAddress(i);
				c.knobs[1].mux_address = 0b00110;
				c.knobs[1].adc_address = Track_GetADCAddress(i);
				c.knobs[2].mux_address = 0b00000;
				c.knobs[2].adc_address = Track_GetADCAddress(i);
			break;
		}
		
		for (uint8_t b = 0; b < 3; b++)
		{
			// Load the knob settings from the current mode settings into the knobs
			uint8_t button_index = (i * 3) + b;
			c.knobs[b].midi_control_number = mode_settings.knob_settings[button_index].cc_id;
			c.knobs[b].midi_channel_number = mode_settings.knob_settings[button_index].cc_channel;
			c.knobs[b].midi_message_type = Settings_GetBit(mode_settings.knob_message_types, button_index);
		}
		
		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			c.knobs[0].value_history[j] = 0;
			c.knobs[1].value_history[j] = 0;
			c.knobs[2].value_history[j] = 0;
		}
		
		ptrTracks[i] = c;
	}
}

uint8_t Track_GetADCAddress(uint8_t track_number)
{
	uint8_t adc_address;

	switch(track_number)
	{
		case 0:
		adc_address = 0b011;
		break;
		case 1:
		adc_address = 0b000;
		break;
		case 2:
		adc_address = 0b001;
		break;
		case 3:
		adc_address = 0b010;
		break;
		case 4:
		adc_address = 0b100;
		break;
		case 5:
		adc_address = 0b110;
		break;
		case 6:
		adc_address = 0b111;
		break;
		case 7:
		adc_address = 0b101;
		break;
		default:
		adc_address = 0b000;
	}
	
	// Move bits to the right position to match the pins
	return (adc_address & 0b001) << 2 | (adc_address & 0b010) << 2 | (adc_address & 0b100) << 3;
}