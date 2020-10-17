/*
 * Mode_Manual.c
 *
 * Created: 8/1/2020 08:57:43
 *  Author: Koen
 */ 

#include "Mode_Manual.h"

void mode_manual_handle_knob(knob_t *ptrKnob, bool shift_pressed, uint16_t val)
{
	if(shift_pressed)
	{
		// Shift button is pressed, send alternative CC
		SendCC(ptrKnob->shift_midi_channel_number, ptrKnob->shift_midi_control_number, val, false);
	}
	else
	{
		SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val, false);
	}
}

void mode_manual_handle_button_release(button_t button)
{
	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 0, true);
	}
}

void mode_manual_handle_button_press(button_t button)
{
	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 127, true);
	}
}

void mode_manual_handle_sysex(uint8_t* ptrBuffer)
{
	
}

void mode_manual_init(uint8_t mode_index)
{
	//LedManager_Set_Progress(global_settings.mode_index, 0);
	// Setup buttons for this mode
	Settings_Update(&mode _settings, &global_settings);
}