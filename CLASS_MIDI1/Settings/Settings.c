/*
* Settings.c
*
* Created: 7/18/2020 23:23:13
*  Author: Koen
*/

#include "Settings.h"

mode_settings_t Settings_GetModeSettings(uint8_t mode_index)
{
	mode_settings_t mode_settings;
	
	for(uint8_t c = 0; c < NUM_TRACKS; c++)
	{
		for(uint8_t k = 0; k < 3; k++)
		{
			uint8_t knob_index = c * 3 + k;
			
			// Save 
			Settings_SetBit(&mode_settings.knob_message_types, knob_index, MIDI_MESSAGE_TYPE_CC);
			
			// By default, use the channel number as cc channel
			mode_settings.knob_settings[knob_index].cc_channel = mode_index;
			mode_settings.knob_settings[knob_index].cc_id = knob_index;
		}
	}
	for(uint8_t l = 0; l < NUM_LEDS; l++)
	{
		switch(mode_index)
		{
			case 1:
				mode_settings.led_color[l] = 0xF000;
				break;
			case 2:
				mode_settings.led_color[l] = 0x0F00;
				break;
			case 3:
				mode_settings.led_color[l] = 0x00F0;
				break;
			default:
				mode_settings.led_color[l] = 0x000F;
				break;
		}
	}
	
	return mode_settings;
}

global_settings_t Settings_GetGlobalSettings()
{
	global_settings_t settings = {
		.progd_flag = PROGD_FLAG,
		.mode = 0,
	};
	
	return settings;
}

bool Settings_GetBit(unsigned long source, uint8_t bit_index)
{
	return ((1 << bit_index) & source) >> bit_index;
}

void Settings_SetBit(unsigned long *source, uint8_t bit_index, bool value)
{
	*source |= (value << bit_index);
}
