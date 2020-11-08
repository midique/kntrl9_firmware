/*
* Modes.c
*
* Created: 8/1/2020 07:23:38
*  Author: Koen
*/

#include "Modes.h"

bool selecting_mode = false;

void (*_mode_handle_knob)(knob_t *, uint16_t) = NULL;
void (*_mode_handle_button_press)(button_t) = NULL;
void (*_mode_handle_button_release)(button_t) = NULL;
void (*_mode_handle_sysex)(uint8_t*) = NULL;

void Mode_Init(uint8_t mode_index)
{
	// TODO : Create separate functions for this again
	switch(mode_index)
	{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			_mode_handle_sysex = mode_manual_handle_sysex;
			_mode_handle_knob = mode_manual_handle_knob;
			_mode_handle_button_press = mode_manual_handle_button_press;
			_mode_handle_button_release = mode_manual_handle_button_release;
			
			mode_manual_init(mode_index);
		break;
		case 5:
		// Ableton mode always has index 5
			mode_index = 5;
			_mode_handle_sysex = mode_ableton_handle_sysex;
			_mode_handle_knob = mode_ableton_handle_knob;
			_mode_handle_button_press = mode_ableton_handle_button_press;
			_mode_handle_button_release = mode_ableton_handle_button_release;
			
			mode_ableton_init();
		break;
		default:
			// Displays a binary number on the LEDs to indicate an error.
			LedManager_Display_Number(128, 0, 0, mode_index, 5000);
		break;
	}
		
	current_mode_index = mode_index;
}

void Mode_Handle()
{
}

uint8_t Mode_Get_Index()
{
	return mode_index;
}

/*Handles sysex commands. Handles mode-agnostic sysex commands first, then (also) calls the current mode's handle_sysex method. */
void Mode_Handle_Sysex(uint8_t *ptrBuffer)
{
	uint8_t virtual_cable = ptrBuffer[0] & 0x0F;
	uint8_t command = ptrBuffer[1] & 0xF0;

	switch(command)
	{
		case 0x10:
			// Update knob address
			//  SYSEX  VIRTCABLE COMMAND  COLUMN   ROW   ADDRESS
			// <0xF0 | virtcable> <0x10 | column> <row> <address>
			setKnobAddress(&tracks[ptrBuffer[2]-1].knobs[ptrBuffer[1]-1], ptrBuffer[3], ptrBuffer[4]);
			break;
		case 0x20:
			// Set channel color
			// <0xF0 | virtcable> <0x20 | column> <red> <green> <blue>
			// Example: Set 1 to green a bit: F0 21 00 22 00 F7
			// The channel will later be used to set the color of a certain bank only. It is ignored for now.
			LedManager_Set_Color(virtual_cable, ptrBuffer[1] & 0x0F, ptrBuffer[2] * 2, ptrBuffer[3] * 2, ptrBuffer[4] * 2, false);
			break;
		case 0x30:
			// Reset LEDs
			LedManager_ResetAll(virtual_cable);
			break;
		case 0x40:
			{
				// Reset all LEDs
				uint8_t offset = 2;
			
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
					LedManager_Set_Color(virtual_cable, i, ptrBuffer[offset] * 2, ptrBuffer[offset + 1] * 2, ptrBuffer[offset + 2] * 2, false);
					offset += 3;
				}
			}
			break;
		case 0x50:
			{
				// <0xF0 | virtcable> <0x20 | bank/template/mode> (<red> <green> <blue>) * 27 <0xF7>
				// Example: F0 40 27 0 7f 7f 28 7F 0 7F 29 120 120 120 30 7F 7F 7F 31 7F 7F 7F 32 7F 7F 7F 33 7F 7F 7F 34 7F 7F 7F 35 7F 7F 7F 0 1 1 0 3 1 2 0 6 1 3 0 9 1 4 0 12 1 5 0 15 1 6 0 18 1 7 0 21 1 8 0 24 1 9 0 1 1 10 0 4 1 11 0 7 1 12 0 10 1 13 0 13 1 14 0 16 1 15 0 19 1 16 0 22 1 17 0 25 1 18 0 2 1 18 0 5 1 18 0 8 1 18 0 11 1 18 0 14 1 18 0 17 1 18 0 20 1 18 0 23 1 18 0 26 1 19 0 F7
				uint8_t mode_index = ptrBuffer[1] & 0x0F;
							
				// Get the current mode_settings using the channel as mode index
				mode_settings_t ms = Settings_GetModeSettings(mode_index);
			
				// Read data from the MIDI SYSEX command
				// The order should always be the same. The first NUM_LEDS chunks (of 3 bytes each) are for the LEDs
				uint8_t offset = 2;
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
					// TODO : This will be removed when mode switch works
					uint8_t red = ptrBuffer[(i * 3) + offset] * 2;
					uint8_t green = ptrBuffer[i * 3 + offset + 1] * 2;
					uint8_t blue = ptrBuffer[i * 3 + offset + 2] * 2;
				
					// Compress each and save them into the mode settings
					ms.led_color[i] = LedManager_Compress(red, green, blue);
					
					// Uncomment this to directly show the new color, not recommended but useful for testing.
					//LedManager_Set_Color(0, i, red, green, blue, false);
				}
			
				// Write to EEPROM at location
				Settings_Save_Mode_Settings(mode_index, ms);
			
				// Switch to this mode
				Mode_Init(mode_index);
			}
			break;
		default:
			if(memcmp(ptrBuffer, PREFIX_TEMPLATE_SYSEX, sysex_message_length - 1) == 0)
			{
				// KNTRL 9 Ableton MIDI remote script template request
				uint8_t error = SendSysex(LIVE_MIDI_CHANNEL, PREFIX_TEMPLATE_SYSEX, 9);
			
				if(error != ENDPOINT_RWSTREAM_NoError)
				{
					//LedManager_Set_Color(0, 0, 255, 0, 0, false);
				}
			}
			else if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
			{
				// This is the identity request from Ableton. This means, we should send a response and start Ableton mode
				if(!SendIdentityResponse())
				{
					LedManager_Set_Color(0, 1, 255, 0, 0, false);
				}
				else
				{
					// Enable Ableton mode
					enabled_modes |= MODE_ABLETON;
					// Switch to Ableton mode
					//Mode_Switch(5);
					LedManager_Set_Color(0, 7, 255, 0, 0, false);
				}
			}
			else
			{
				// Received unknown SYSEX, ignore for now
				LedManager_Set_Color(0, 2, 255, 0, 0, false);
				LogMessage("Received unknown SYSEX! ");
			}
	}
	
	if(_mode_handle_sysex != NULL)
	{
		_mode_handle_sysex(ptrBuffer);
	}
	
	sysex_message_length = 0;
}

void Mode_Handle_Knob(knob_t *ptrKnob, uint16_t value)
{
	if(_mode_handle_knob == NULL)
	{
		LedManager_Set_Color(0, 6, 128, 0, 0, false);
	}
	else
	{
		_mode_handle_knob(ptrKnob, value);
	}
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
	LedManager_Set_Color(0, selected_mode_index, 128, 128, 128, true);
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
			case 0:			
			case 1:
			case 2:
			case 3:
			case 4:
				LedManager_Set_Color(0, global_settings.mode_index, 128, 128, 0, true);

				Mode_Init(global_settings.mode_index);
				break;
			case MODE_INDEX_ABLETON:
				if (enabled_modes &= MODE_ABLETON == MODE_ABLETON)
				{
					LedManager_Set_Color(0, global_settings.mode_index, 0, 0, 128, true);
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

void Mode_Handle_Button_Press(button_t button)
{
	if(button.type == SHIFT_BUTTON_INDEX)
	{
		// Shift was just pressed. enable selecting_mode mode.
		selecting_mode = true;
		LedManager_Set_Color(0, selected_mode_index, 128, 128, 128, true);
	}
	else if(!selecting_mode && _mode_handle_button_press != NULL)
	{
		_mode_handle_button_press(button);
	}
}

void Mode_Handle_Button_Release(button_t button)
{
	if(button.type == SHIFT_BUTTON_INDEX)
	{
		// Shift was just released. If we were in selecting_mode mode, apply the new mode.
		if(selecting_mode)
		{
			// Will update to the selected mode, if this differs from the current mode.
			mode_settings = Settings_GetModeSettings(selected_mode_index);
			Mode_Update();
		}
		
		// TODO: There might be cases where a shift release is missed, in which case the midi_shift_value will never be updated. Maybe
		// use Button_Shift_Is_Pressed(buttons) here in stead of hard coded false.
		selecting_mode = false;
	}
	else
	{
		if(selecting_mode)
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
			// Handle button release in mode
			_mode_handle_button_release(button);
		}
	}
}
