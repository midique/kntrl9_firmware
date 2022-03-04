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
	ptrKnob->last_sent_value = MIDI_Send14BitsCC(LIVE_MIDI_CHANNEL, ptrKnob->ptrKnobSettings->val1, val, ptrKnob->last_sent_value);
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
	// Received an Ableton begin sysex message (exactly what we were waiting for!)
	if(memcmp(ptrBuffer, PREFIX_TEMPLATE_SYSEX, sysex_message_length - 1) == 0)
	{
		// Send template back for script to initialize
		uint8_t error = MIDI_SendSysex(LIVE_MIDI_CHANNEL, PREFIX_TEMPLATE_SYSEX, 9);
		
		if(error != ENDPOINT_RWSTREAM_NoError)
		{
			LedManager_Set_Color(0, 0, 255, 0, 0, false);
		}
	}
	
	// Received an Ableton begin sysex message (exactly what we were waiting for!)
	if(memcmp(ptrBuffer, SYSEX_GOODBYE_MESSAGE, 6) == 0)
	{
		LedManager_Blink(65, 0, 65, 1, 500);
		enabled_modes &= ~(1 << MODE_ABLETON_INIT);
		ptrKntrl9->mode = MODE_MANUAL_INIT;
	}
}

void mode_ableton_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	if ((data1 & LIVE_MIDI_CHANNEL) == LIVE_MIDI_CHANNEL)
	{
		switch (data2)
		{
			case 0x46:
			case 0x47:
			case 0x48:
			case 0x49:
			case 0x4A:
			case 0x4B:
			case 0x4C:
			case 0x4D:
			case 0x4E:
				if (data3 < 128)
				{
					LedManager_Set_AbletonColorIndex(0, data2 - 0x46, data3, false);
				}
				break;
		}
	}
}

void mode_ableton_init(kntrl9_t *ptrKntrl9)
{
	Leds_Blink_All_Start(0, 0, 128, 3, 50);
	ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings();
	
	// Send template
	
}