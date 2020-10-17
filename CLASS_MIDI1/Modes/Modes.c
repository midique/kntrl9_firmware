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
		LedManager_Set_Color(channel, ptrBuffer[1] & 0x0F, ptrBuffer[2] * 2, ptrBuffer[3] * 2, ptrBuffer[4] * 2, color_ratio, false);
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
				// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
				LedManager_Set_Color(channel, i, ptrBuffer[offset] * 2, ptrBuffer[offset + 1] * 2, ptrBuffer[offset + 2] * 2, color_ratio, false);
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
					//LedManager_Set_Color(0, 0, 255, 0, 0, color_ratio, false);
				}
			}
			else if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
			{
				// This is the identity request from Ableton. This means, we should send a response and start Ableton mode
				if(!SendIdentityResponse())
				{
					LedManager_Set_Color(0, 1, 255, 0, 0, color_ratio, false);
				}
				else
				{
					// Enable Ableton mode
					enabled_modes |= MODE_ABLETON;
					// Switch to Ableton mode
					Mode_Switch(MODE_ABLETON);
					LedManager_Set_Color(0, 7, 255, 0, 0, color_ratio, false);
				}
			}
			else
			{
				// Received unknown SYSEX, ignore for now
				//LedManager_Set_Color(0, 2, 255, 0, 0, color_ratio, false);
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
#if ENABLE_DEBUG_LIGHTS
	else
	{
		Leds_Blink_All_Start(128, 0, 0, 2, 400);
	}
#endif	
}


/** Moves the mode index but does not update the mode */
void Mode_Move_Index(int8_t direction)
{
	selected_mode_index += direction;
	
	if(selected_mode_index < 0)
	{
		selected_mode_index = NUM_MODES - 1;
	}
	
	if(selected_mode_index >= NUM_MODES)
	{
		selected_mode_index = 0;
	}
	
	// Update LED
}

/** Updates the controller to the current mode */
void Mode_Update()
{
	// Mode index actually changed, update to new mode index.
	if(selected_mode_index != global_settings.mode_index)
	{
		global_settings.mode_index = selected_mode_index;
	
		switch(global_settings.mode_index)
		{
			case MODE_INDEX_MANUAL_1:
			case MODE_INDEX_MANUAL_2:
			case MODE_INDEX_MANUAL_3:
			case MODE_INDEX_MANUAL_4:
			LedManager_Set_Color(0, global_settings.mode_index, 128, 128, 0, default_color_ratio, true);

			Mode_Init(MODE_MANUAL);
			break;
			case MODE_INDEX_ABLETON:
			if (enabled_modes &= MODE_ABLETON == MODE_ABLETON)
			{
				LedManager_Set_Color(0, global_settings.mode_index, 0, 0, 128, default_color_ratio, true);
				Mode_Init(MODE_ABLETON);
			}
			else
			{
				// Skip the Ableton mode since it's not enabled
				Mode_Move_Index(1);
			}
			break;
		}
	}
}
void Mode_Handle_Button_Release(button_t button, bool shift_pressed)
{
	if(shift_pressed && button.type != SHIFT_BUTTON_INDEX)
	{
		// Shift button is pressed while one of the other buttons is released. This select mode index.
		
		switch(button.type)
		{
			case LEFT_BUTTON_INDEX:
			Mode_Move_Index(-1);
			break;
			case RIGHT_BUTTON_INDEX:
			Mode_Move_Index(1);
			break;
		}
		
	}
	else if(_mode_handle_button_release != NULL)
	{
		_mode_handle_button_release(button);
	}
#if ENABLE_DEBUG_LIGHTS
	else
	{
		Leds_Blink_All_Start(128, 0, 0, 3, 400);
	}
#endif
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
				
				mode_manual_init(mode_index);
				break;			
			case MODE_ABLETON:
				// Ableton mode always has index 5
				mode_index = 5;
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