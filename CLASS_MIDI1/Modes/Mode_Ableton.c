/*
 * Mode_Ableton.c
 *
 * Created: 8/1/2020 07:28:23
 *  Author: Koen
 */ 

#include "Mode_Ableton.h"

void mode_ableton_handle_knob(knob_t *ptrKnob, bool shift_pressed, uint16_t val)
{
	if(shift_pressed)
	{
		// Shift button is pressed, send alternative CC
		SendCC(ptrKnob->shift_midi_channel_number, ptrKnob->shift_midi_control_number, val);
	}
	else
	{
		SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val);
	}
}

void mode_ableton_handle_button_release(button_t button)
{
	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 0);
	}
}

void mode_ableton_handle_button_press(button_t button)
{

	if(button.midi_cc_identifier > 0)
	{
		SendCC(button.midi_channel, button.midi_cc_identifier, 127);
	}
}

void mode_ableton_handle_sysex(uint8_t* ptrBuffer)
{
	
}

void mode_ableton_init()
{
	Leds_Blink_All_Start(0, 0, 128, 3, 50);
}