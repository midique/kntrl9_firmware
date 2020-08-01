/*
* Modes.c
*
* Created: 8/1/2020 07:23:38
*  Author: Koen
*/

#include "Modes.h"

void (*_mode_handle_knob)(knob_t *, bool, uint16_t) = NULL;
void (*_mode_handle_button_press)(button_t) = NULL;
void (*_mode_handle_button_release)(button_t) = NULL;
void (*_mode_handle_sysex)(uint8_t*) = NULL;

void Mode_Init(uint8_t mode)
{
	Mode_Switch(mode);
	Settings_Load_Mode_Settings(&mode_settings);
	Channels_Init(channels, &mode_settings);
}

void Mode_Handle()
{
}

uint8_t Mode_Get_Index()
{
	return mode_index;
}

void Mode_Handle_Sysex(uint8_t *ptrBuffer)
{
	uint8_t channel = (ptrBuffer[0] & 0xF0) >> 4;

	switch(ptrBuffer[1] & 0xF0)
	{
		case 0x10:
		// Update knob address
		//  SYSEX  CHANNEL COMMAND  COLUMN   ROW   ADDRESS
		// <0xF0 | channel> <0x10 | column> <row> <address>
		setKnobAddress(&channels[ptrBuffer[2]-1].knobs[ptrBuffer[1]-1], ptrBuffer[3], ptrBuffer[4]);
		break;
		case 0x20:
		// Set channel color
		// <0xF0 | channel> <0x20 | column> <red> <green> <blue>
		// The channel will later be used to set the color of a certain bank only. It is ignored for now.
		setChannelColor(channel, ptrBuffer[1] & 0x0F, ptrBuffer[2], ptrBuffer[3], ptrBuffer[4], color_ratio);
		//setChannelColor(0, ptrBuffer[2] & 0x0F, ptrBuffer[3], ptrBuffer[4], ptrBuffer[5]);
		break;
		case 0x30:
		// Reset LEDs
		LedResetAll(channel);
		break;
		case 0x40:
		{
			// Reset all LEDs
			uint8_t offset = 2;
			
			for(uint8_t i = 0; i < NUM_LEDS; i++)
			{
				setChannelColor(channel, i, ptrBuffer[offset], ptrBuffer[offset + 1], ptrBuffer[offset + 2], color_ratio);
				offset += 3;
			}
		}
		break;
		default:
			if(memcmp(ptrBuffer, PREFIX_TEMPLATE_SYSEX, sysex_message_length - 1) == 0)
			{
				// KNTRL 9 Ableton MIDI remote script template request
				uint8_t error = SendSysex(LIVE_MIDI_CHANNEL, PREFIX_TEMPLATE_SYSEX, 9);
			
				if(error != ENDPOINT_RWSTREAM_NoError)
				{
					setChannelColor(0, 0, 255, 0, 0, color_ratio);
				}
			}
			else if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
			{
				if(!SendIdentityResponse())
				{
					setChannelColor(0, 1, 255, 0, 0, color_ratio);
				}
				else
				{
					// Enable Ableton mode
					enabled_modes |= MODE_ABLETON;
					Mode_Switch(MODE_ABLETON);
				}
			}
			else
			{
				// Received unknown SYSEX, ignore for now
				//setChannelColor(0, 2, 255, 0, 0);
			}
	}
	
	if(_mode_handle_sysex != NULL)
	{
		_mode_handle_sysex(ptrBuffer);
	}
	
	sysex_message_length = 0;
}

void Mode_Handle_Knob(knob_t *ptrKnob, bool shift_pressed, uint16_t value)
{
	if(_mode_handle_knob != NULL)
	{
		_mode_handle_knob(ptrKnob, shift_pressed, value);
	}
	else
	{
		Leds_Blink_All_Start(128, 0, 0, 1, 400);
	}
}

void Mode_Handle_Button_Press(button_t button, bool shift_pressed)
{
	if(_mode_handle_button_press != NULL)
	{
		_mode_handle_button_press(button);
	}
	else
	{
		Leds_Blink_All_Start(128, 0, 0, 2, 400);
	}
}

void Mode_Move(int8_t direction)
{
	global_settings.mode_index += direction;
	
	if(global_settings.mode_index < 0)
	{
		global_settings.mode_index = NUM_MODES - 1;
	}
	
	if(global_settings.mode_index >= NUM_MODES)
	{
		global_settings.mode_index = 0;
	}
	
	switch(global_settings.mode_index)
	{
		case 1:
		case 2:
		case 3:
		case 4:
			Mode_Init(MODE_MANUAL);
			break;
		case 5: 
			Mode_Init(MODE_ABLETON);
			break;
	}
	
	setChannelColor(0, global_settings.mode_index, 128, 128, 0, default_color_ratio);
}

void Mode_Handle_Button_Release(button_t button, bool shift_pressed)
{
	if(shift_pressed)
	{
		switch(button.type)
		{
			case LEFT_BUTTON_INDEX:
			Mode_Move(-1);
			break;
			case RIGHT_BUTTON_INDEX:
			Mode_Move(1);
			break;
		}
		
	}
	else if(_mode_handle_button_release != NULL)
	{
		_mode_handle_button_release(button);
	}
	else
	{
		Leds_Blink_All_Start(128, 0, 0, 3, 400);
	}
}

void Mode_Switch(uint8_t new_mode)
{
	if(current_mode != new_mode && ((new_mode & enabled_modes) == new_mode))
	{
		switch(new_mode)
		{
			case MODE_MANUAL:
				_mode_handle_sysex = mode_manual_handle_sysex;
				_mode_handle_knob = mode_manual_handle_knob;
				_mode_handle_button_press = mode_manual_handle_button_press;
				_mode_handle_button_release = mode_manual_handle_button_release;
				
				mode_manual_init();
				break;			
			case MODE_ABLETON:
				_mode_handle_sysex = mode_ableton_handle_sysex;
				_mode_handle_knob = mode_ableton_handle_knob;
				_mode_handle_button_press = mode_ableton_handle_button_press;
				_mode_handle_button_release = mode_ableton_handle_button_release;
				
				mode_ableton_init();
				break;
			default:
				Leds_Blink_All_Start(128, 0, 0, 5, 200);
				break;

		}
		
		current_mode = new_mode;
	}
}