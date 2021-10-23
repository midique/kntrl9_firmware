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
			ptrKnob->last_sent_value = SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_CC_14_BIT:
			ptrKnob->last_sent_value = Send14BitsCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
			break;
	}
}

void mode_manual_handle_button_release(button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val1);
		button.last_sent_value = SendCC(button.midi_channel, button.midi_cc_identifier, 0, button.last_sent_value);
	}
}

void mode_manual_handle_button_press(button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val2);
		button.last_sent_value = SendCC(button.midi_channel, button.midi_cc_identifier, 127, button.last_sent_value);
	}
}

void mode_manual_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	// Ignore all SYSEX messages in manual mode.
	// TODO, unless this is the first time it receives an Ableton begin sysex message!
}

void mode_manual_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	
}

void mode_manual_init(kntrl9_t *ptrKntrl9)
{
	LedManager_ResetAll(0);
	
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
		// TODO : This will be removed when mode switch works
		uint8_t red;
		uint8_t green;
		uint8_t blue;
		
		LedManager_Decompress(ptrKntrl9->mode_settings.led_color[i], &red, &green, &blue);
		LedManager_Set_Color(0, i, red / 2, green / 2, blue / 2, false);
	}
}