/*
* Mode_Manual.c
*
* Created: 8/1/2020 08:57:43
*  Author: Koen
*/

#include "Mode_Manual.h"

void mode_manual_handle_knob(knob_t *ptrKnob, uint16_t val)
{
	// Value can range from 0 to 1024
	switch(ptrKnob->midi_message_type)
	{
		case MIDI_MESSAGE_TYPE_CC:
			SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val);
			break;
		case MIDI_MESSAGE_TYPE_CC_14_BIT:
			Send14BitsCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val);
			break;
	}
}

void mode_manual_handle_button_release(button_t button)
{
	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 0);
	}
}

void mode_manual_handle_button_press(button_t button)
{
	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 127);
	}
}

void mode_manual_handle_sysex(uint8_t* ptrBuffer)
{
	// Ignore all SYSEX messages in manual mode.
}

void mode_manual_init(uint8_t mode_index)
{
	//LogMessage("Test");

	//LedManager_Set_Progress(global_settings.mode_index, 0);
	// Setup buttons for this mode
	char td[50];
	//sprintf(t, "Loading settings for mode %d ", mode_index);
	//LogMessage(t);

	//Settings_Load(&mode_settings, &global_settings, mode_index);

	sprintf(td, "mode_settings.led_color[0] %d ", mode_settings.led_color[0]);
	LogMessage(td);

	LogMessage("Reset all LEDs...");
	LedManager_ResetAll(0);
	
	uint8_t offset = 3;
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
		// TODO : This will be removed when mode switch works
		uint8_t red;
		uint8_t green;
		uint8_t blue;
		
		LedManager_Decompress(mode_settings.led_color[i], &red, &green, &blue);

		sprintf(td, "mode_settings.led_color[%d] = %d, %d, %d ", i, red, green, blue);
		LogMessage(td);
		
		LedManager_Set_Color(0, i, red, green, blue, false);
	}
}