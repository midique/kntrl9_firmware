/*
 * Mode_Ableton.c
 *
 * Created: 8/1/2020 07:28:23
 *  Author: Koen
 */ 

#include "Mode_Ableton.h"

void mode_ableton_handle_knob(kntrl9_t *ptrKntrl9, knob_t *ptrKnob, uint16_t val)
{
	if (ptrKntrl9->live_channel < 0) return;
	
	// 14 bits expects a value between 0-1024.
	//ptrKnob->last_sent_value = MIDI_Send14BitsCC(ptrKntrl9->live_channel, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
	
	if (ptrKnob->ptrKnobSettings->val2 != 0 || ptrKnob->ptrKnobSettings->val3 != 0)
	{
		// Scale the value to be between val2 and val3
		val = (ptrKnob->ptrKnobSettings->val2 * 8) + ((((ptrKnob->ptrKnobSettings->val3 * 8) - (ptrKnob->ptrKnobSettings->val2 * 8)) / MAX_ADC_VALUE) * val);
	}
	
	ptrKnob->last_sent_value = MIDI_Send14BitsCC(7, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
	//ptrKnob->last_sent_value = MIDI_SendCC(7, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
}

void mode_ableton_handle_button_release(kntrl9_t *ptrKntrl9, button_t *ptrButton)
{
	if (ptrKntrl9->live_channel < 0) return;

	if(ptrButton->midi_cc_identifier >= 0)
	{
		//button.last_sent_value = MIDI_SendCC(ptrKntrl9->live_channel, button.midi_cc_identifier, 0, button.last_sent_value);
		ptrButton->last_sent_value = MIDI_SendCC(7, ptrButton->midi_cc_identifier, 0, ptrButton->last_sent_value);
	}
}

void mode_ableton_handle_button_press(kntrl9_t *ptrKntrl9, button_t *ptrButton)
{
	if (ptrKntrl9->live_channel < 0) return;

	if(ptrButton->midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val2);
		//button.last_sent_value = MIDI_SendCC(ptrKntrl9->live_channel, button.midi_cc_identifier, 127, button.last_sent_value);
		ptrButton->last_sent_value = MIDI_SendCC(7, ptrButton->midi_cc_identifier, 127, ptrButton->last_sent_value);
	}
}

void mode_ableton_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	if (ptrKntrl9->live_channel < 0) return;
	
	// *** GOODBYE
	// Received an Ableton goodbye message
	if(memcmp(ptrBuffer, SYSEX_GOODBYE_MESSAGE, 10) == 0)
	{
		enabled_modes &= ~(1 << STATE_ABLETON_INIT);
		ptrKntrl9->machine_state = STATE_ABLETON_EXIT;
	}
}

void mode_ableton_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	if (ptrKntrl9->live_channel < 0) return;
	
	if ((data1 & ptrKntrl9->live_channel) == ptrKntrl9->live_channel 
		&& data2 >= LED_START_CC_IDENTIFIER 
		&& data2 <= LED_START_CC_IDENTIFIER + NUM_LEDS 
		&& data3 < 128)
	{
		LedManager_Set_AbletonColorIndex(0, data2 - LED_START_CC_IDENTIFIER, data3, false);
	}
}

void mode_ableton_init(kntrl9_t *ptrKntrl9)
{
	ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings(ptrKntrl9->live_channel);
	Button_Apply_Settings(ptrKntrl9->buttons, ptrKntrl9->mode_settings);

}