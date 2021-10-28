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
			ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_CC_14_BIT:
			ptrKnob->last_sent_value = MIDI_Send14BitsCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
			break;
	}
}

void mode_manual_handle_button_release(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val1);
		button.last_sent_value = MIDI_SendCC(button.midi_channel, button.midi_cc_identifier, 0, button.last_sent_value);
	}
}

void mode_manual_handle_button_press(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val2);
		button.last_sent_value = MIDI_SendCC(button.midi_channel, button.midi_cc_identifier, 127, button.last_sent_value);
	}
}

void mode_manual_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	// Received an identity request from Ableton. This means we should send a response and start Ableton mode
	if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
	{
		if(MIDI_SendIdentityResponse())
		{
			// Add Ableton to the enabled modes
			enabled_modes |= MODE_ABLETON_INIT;
			
			ptrKntrl9->mode = MODE_ABLETON_INIT;
		}
	}
}

void mode_manual_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	
}

void mode_manual_init(kntrl9_t *ptrKntrl9)
{
	LedManager_ResetAll(0);
	
	ptrKntrl9->mode_settings = Settings_GetModeSettings(ptrKntrl9->template_index);
	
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