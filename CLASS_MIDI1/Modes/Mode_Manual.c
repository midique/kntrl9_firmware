/*
* Mode_Manual.c
*
* Created: 8/1/2020 08:57:43
*  Author: Koen
*/

#include "Mode_Manual.h"

void mode_manual_handle_knob(knob_t *ptrKnob, uint16_t val)
{
	// Works
	
	// Does not work 
	//ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
	// TODO important Figure out why!!! 

	// Value can range from 0 to 1024
	switch(ptrKnob->midi_message_type)
	{
		case MIDI_MESSAGE_TYPE_CC:
			ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_CC_14_BIT:
			ptrKnob->last_sent_value = MIDI_Send14BitsCC(ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_NRPN:
			if (ptrKnob->ptrKnobSettings->val2 != 0 || ptrKnob->ptrKnobSettings->val3 != 0)
			{
				val = ptrKnob->ptrKnobSettings->val2 + (((ptrKnob->ptrKnobSettings->val3 - ptrKnob->ptrKnobSettings->val2) / 1024.0) * val);
			}
			
			ptrKnob->last_sent_value = MIDI_SendNRPN(0, ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
		default:
			ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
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
}

void mode_manual_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	
}

void mode_manual_init(kntrl9_t *ptrKntrl9)
{
	LedManager_ResetAll(0);
	
	ptrKntrl9->mode_settings = Settings_GetModeSettings(ptrKntrl9->template_index);
	
	// Apply LEDs
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		LedManager_Set_ColorIndex(0, i, ptrKntrl9->mode_settings.led_color_index[i], false);
	}
}