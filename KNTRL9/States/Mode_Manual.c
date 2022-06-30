/*
* Mode_Manual.c
*
* Created: 8/1/2020 08:57:43
*  Author: Koen
*/

#include "Mode_Manual.h"

void mode_manual_handle_knob(kntrl9_t *ptrKntrl9, knob_t *ptrKnob, uint16_t val)
{
	// Works
	//ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->midi_channel_number % 16, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
	// Does not work 
	//ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
	// TODO important Figure out why!!! 

    //          NRPN:        CC:
    // VAL1     MSB          Value
    // VAL2     MinRange	 MinRange
    // VAL3     MaxRange	 MaxRange
    // VAL4     LSB          Channel

	// Value can range from 0 to 1024

	if (ptrKnob->ptrKnobSettings->val2 != 0 || ptrKnob->ptrKnobSettings->val3 != 0)
	{
		// Scale the value to be between val2 and val3
		val = (ptrKnob->ptrKnobSettings->val2 * 8) + ((((ptrKnob->ptrKnobSettings->val3 * 8) - (ptrKnob->ptrKnobSettings->val2 * 8)) / MAX_ADC_VALUE) * val);
	}

	switch(ptrKnob->midi_message_type)
	{
		case MIDI_MESSAGE_TYPE_CC:
			ptrKnob->last_sent_value = MIDI_SendCC(ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_CC_14_BIT:
			// Value should now be between 0x00 and 1023
			ptrKnob->last_sent_value = MIDI_Send14BitsCC(ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
		case MIDI_MESSAGE_TYPE_NRPN:
			ptrKnob->last_sent_value = MIDI_SendNRPN(0, ptrKnob->ptrKnobSettings->val4 % 16, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
			break;
	}
}

void mode_manual_handle_button_release(kntrl9_t *ptrKntrl9, button_t *ptrButton)
{
	if(ptrButton->midi_cc_identifier >= 0)
	{
		ptrButton->last_sent_value = MIDI_SendCC(ptrButton->midi_channel, ptrButton->midi_cc_identifier, 0, ptrButton->last_sent_value);
	}
}

void mode_manual_handle_button_press(kntrl9_t *ptrKntrl9, button_t *ptrButton)
{
	if(ptrButton->midi_cc_identifier >= 0)
	{
		ptrButton->last_sent_value = MIDI_SendCC(ptrButton->midi_channel, ptrButton->midi_cc_identifier, 1023, ptrButton->last_sent_value);
	}
}

void mode_manual_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
}

void mode_manual_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	if ((data1 & ptrKntrl9->selected_template_index) == ptrKntrl9->selected_template_index
	&& data2 >= LED_START_CC_IDENTIFIER
	&& data2 <= LED_START_CC_IDENTIFIER + NUM_LEDS
	&& data3 < 128)
	{
		LedManager_Set_ColorIndex(0, data2 - LED_START_CC_IDENTIFIER, data3, false);
	}}

void mode_manual_init(kntrl9_t *ptrKntrl9)
{
	ptrKntrl9->mode_settings = Settings_GetModeSettings(ptrKntrl9->template_index);
	
	//// Apply LEDs
	//for(uint8_t i = 0; i < NUM_LEDS; i++)
	//{
		//LedManager_Set_ColorIndex(0, i, ptrKntrl9->mode_settings.led_color_index[i], false);
	//}
}