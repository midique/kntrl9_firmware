/*
 * Mode_Ableton.c
 *
 * Created: 8/1/2020 07:28:23
 *  Author: Koen
 */ 

#include "Mode_Ableton.h"

void mode_ableton_handle_knob(knob_t *ptrKnob, uint16_t val)
{
	// 14 bits expects a value between 0-1024.
	ptrKnob->last_sent_value = MIDI_Send14BitsCC(LIVE_MIDI_CHANNEL, ptrKnob->midi_control_number, val, ptrKnob->last_sent_value);
}

void mode_ableton_handle_button_release(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		button.last_sent_value = MIDI_SendCC(LIVE_MIDI_CHANNEL, button.midi_cc_identifier, 0, button.last_sent_value);
	}
}

void mode_ableton_handle_button_press(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.midi_cc_identifier >= 0)
	{
		//SendCC(button.ptrSettings->cc_channel, button.ptrSettings->cc_id, button.ptrSettings->val2);
		button.last_sent_value = MIDI_SendCC(LIVE_MIDI_CHANNEL, button.midi_cc_identifier, 127, button.last_sent_value);
	}
}

void mode_ableton_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
}

void mode_ableton_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{

}

void mode_ableton_init(kntrl9_t *ptrKntrl9)
{
	Leds_Blink_All_Start(0, 0, 128, 3, 50);
	ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings();
}