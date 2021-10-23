/*
* Modes.c
*
* Created: 8/1/2020 07:23:38
*  Author: Koen
*/

#include "Modes.h"

void (*_mode_handle_knob)(knob_t *, uint16_t) = NULL;
void (*_mode_handle_button_press)(button_t) = NULL;
void (*_mode_handle_button_release)(button_t) = NULL;
void (*_mode_handle_sysex)(kntrl9_t *, uint8_t*) = NULL;
void (*_mode_handle_cc)(kntrl9_t *, uint8_t, uint8_t, uint8_t, uint8_t) = NULL;

void Mode_Init(kntrl9_t *ptrKntrl9)
{
	// TODO : Create separate functions for this again
	switch(ptrKntrl9->selected_mode_index)
	{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
		_mode_handle_sysex = mode_manual_handle_sysex;
		_mode_handle_cc = mode_manual_handle_cc;
		_mode_handle_knob = mode_manual_handle_knob;
		_mode_handle_button_press = mode_manual_handle_button_press;
		_mode_handle_button_release = mode_manual_handle_button_release;
		
		mode_manual_init(ptrKntrl9);
		break;
		case 5:
		// Ableton mode always has index 5
		ptrKntrl9->selected_mode_index = 5;
		_mode_handle_sysex = mode_ableton_handle_sysex;
		_mode_handle_cc = mode_ableton_handle_cc;
		_mode_handle_knob = mode_ableton_handle_knob;
		_mode_handle_button_press = mode_ableton_handle_button_press;
		_mode_handle_button_release = mode_ableton_handle_button_release;
		
		mode_ableton_init(ptrKntrl9);
		break;
		default:
		// Displays a binary number on the LEDs to indicate an error.
		LedManager_Display_Number(128, 0, 0, ptrKntrl9->selected_mode_index, 5000);
		break;
	}
	
	ptrKntrl9->active_mode_index = ptrKntrl9->selected_mode_index;
	
	// TODO also save last known mode update to EEPROM
}

void Mode_Handle()
{
}

/** Updates the controller to the current mode and switches to it */
void Mode_Update(kntrl9_t *ptrKntrl9)
{
	// Mode index actually changed, update to new mode index.
	if(ptrKntrl9->selected_mode_index != ptrKntrl9->active_mode_index)
	{
		// Update the active mode index
		ptrKntrl9->active_mode_index = ptrKntrl9->selected_mode_index;
		
		// Initialize the new mode
		if(ptrKntrl9->active_mode_index == ABLETON_MODE_INDEX)
		{
			if (enabled_modes &= MODE_ABLETON == MODE_ABLETON)
			{
				LedManager_Blink(0,128,0,3, 50);

				ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings();
			}
			else
			{
				// Skip the Ableton mode since it's not enabled
				LedManager_Blink(128,128,128,3, 50);
				Mode_Move_Index(ptrKntrl9, 0);
				return;
			}
		}
		else
		{
			// Get the settings for this mode from the EEPROM
			ptrKntrl9->mode_settings = Settings_GetModeSettings(ptrKntrl9->selected_mode_index);
		}
		
		// Apply the settings for this mode to the tracks
		Track_Apply_Settings(ptrKntrl9);
		
		// Apply the settings for this mode to the buttons
		Button_Apply_Settings(ptrKntrl9);

		Mode_Init(ptrKntrl9);
	}
}

/*
Yes I know
*/
uint32_t GetColor(uint8_t index)
{
	switch (index)
	{
		case 0: return 0;
		case 1: return 1973790;
		case 2: return 8355711;
		case 3: return 16777215;
		case 4: return 16731212;
		case 5: return 16711680;
		case 6: return 5832704;
		case 7: return 1638400;
		case 8: return 16760172;
		case 9: return 16733184;
		case 10: return 5840128;
		case 11: return 2562816;
		case 12: return 16777036;
		case 13: return 16776960;
		case 14: return 5855488;
		case 15: return 1644800;
		case 16: return 8978252;
		case 17: return 5570304;
		case 18: return 1923328;
		case 19: return 1321728;
		case 20: return 5046092;
		case 21: return 65280;
		case 22: return 22784;
		case 23: return 6400;
		case 24: return 5046110;
		case 25: return 65305;
		case 26: return 22797;
		case 27: return 6402;
		case 28: return 5046152;
		case 29: return 65365;
		case 30: return 22813;
		case 31: return 7954;
		case 32: return 5046199;
		case 33: return 65433;
		case 34: return 22837;
		case 35: return 6418;
		case 36: return 5030911;
		case 37: return 43519;
		case 38: return 16722;
		case 39: return 4121;
		case 40: return 5015807;
		case 41: return 22015;
		case 42: return 7513;
		case 43: return 2073;
		case 44: return 5000447;
		case 45: return 255;
		case 46: return 89;
		case 47: return 25;
		case 48: return 8867071;
		case 49: return 5505279;
		case 50: return 1638500;
		case 51: return 983088;
		case 52: return 16731391;
		case 53: return 16711935;
		case 54: return 5832793;
		case 55: return 1638425;
		case 56: return 16731271;
		case 57: return 16711764;
		case 58: return 5832733;
		case 59: return 2228243;
		case 60: return 16717056;
		case 61: return 10040576;
		case 62: return 7950592;
		case 63: return 4416512;
		case 64: return 211200;
		case 65: return 22325;
		case 66: return 21631;
		case 67: return 255;
		case 68: return 17743;
		case 69: return 2425036;
		case 70: return 8355711;
		case 71: return 2105376;
		case 72: return 16711680;
		case 73: return 12451629;
		case 74: return 11529478;
		case 75: return 6618889;
		case 76: return 1084160;
		case 77: return 65415;
		case 78: return 43519;
		case 79: return 11007;
		case 80: return 4129023;
		case 81: return 7995647;
		case 82: return 11672189;
		case 83: return 4202752;
		case 84: return 16730624;
		case 85: return 8970502;
		case 86: return 7536405;
		case 87: return 65280;
		case 88: return 3931942;
		case 89: return 5898097;
		case 90: return 3735500;
		case 91: return 5999359;
		case 92: return 3232198;
		case 93: return 8880105;
		case 94: return 13835775;
		case 95: return 16711773;
		case 96: return 16744192;
		case 97: return 12169216;
		case 98: return 9502464;
		case 99: return 8609031;
		case 100: return 3746560;
		case 101: return 1330192;
		case 102: return 872504;
		case 103: return 1381674;
		case 104: return 1450074;
		case 105: return 6896668;
		case 106: return 11010058;
		case 107: return 14569789;
		case 108: return 14182940;
		case 109: return 16769318;
		case 110: return 10412335;
		case 111: return 6796559;
		case 112: return 1973808;
		case 113: return 14483307;
		case 114: return 8454077;
		case 115: return 10131967;
		case 116: return 9332479;
		case 117: return 4210752;
		case 118: return 7697781;
		case 119: return 14745599;
		case 120: return 10485760;
		case 121: return 3473408;
		case 122: return 1757184;
		case 123: return 475648;
		case 124: return 12169216;
		case 125: return 4141312;
		case 126: return 11755264;
		case 127:  return 4920578;
	}
}

void Mode_Handle_CC(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	switch (data2)
	{
		case 0x00:
		case 0x01:
		case 0x02:
		case 0x03:
		case 0x04:
		case 0x05:
		case 0x06:
		case 0x07:
		case 0x08:
		if (data3 >= 128)
		{
			LedManager_Set_Color(0, 4, 64, 0, 0, true);
		}
		else
		{
			// uint32_t color = ableton_rgb_colors[data3 % 128];
			// TODO : use array (tried it but it crashes);
			uint32_t color = GetColor(data3);
			uint8_t r = (uint8_t)((color & 0xFF0000) >> 16);
			uint8_t g = (uint8_t)((color & 0x00FF00) >> 8);
			uint8_t b = (uint8_t)((color & 0x0000FF));
			
			LedManager_Set_Color(0, data2, r, g, b, false);
		}
		break;
		default:
		LedManager_Set_Color(0, data2 % 8, 64, 0, 64, true);

		break;
	}
}

/*Handles sysex commands. Handles mode-agnostic sysex commands first, then (also) calls the current mode's handle_sysex method. */
void Mode_Handle_Sysex(kntrl9_t *ptrKntrl9, uint8_t *ptrBuffer)
{
	uint8_t virtual_cable = ptrBuffer[0] & 0x0F;
	uint8_t command = ptrBuffer[1] & 0xF0;
	
	switch(command)
	{
		case 0x10:
		// Update knob address
		//  SYSEX  VIRTCABLE COMMAND  COLUMN   ROW   ADDRESS
		// <0xF0 | virtcable> <0x10 | column> <row> <address>
		Knob_Set_Address(&ptrKntrl9->tracks[ptrBuffer[2]-1].knobs[ptrBuffer[1]-1], ptrBuffer[3], ptrBuffer[4]);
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
			// Update template
			// <0xF0 | virtcable> <0x20 | bank/template/mode> (<red> <green> <blue>) * 27 <0xF7>
			// Example: F0 40 27 0 7f 7f 28 7F 0 7F 29 120 120 120 30 7F 7F 7F 31 7F 7F 7F 32 7F 7F 7F 33 7F 7F 7F 34 7F 7F 7F 35 7F 7F 7F 0 1 1 0 3 1 2 0 6 1 3 0 9 1 4 0 12 1 5 0 15 1 6 0 18 1 7 0 21 1 8 0 24 1 9 0 1 1 10 0 4 1 11 0 7 1 12 0 10 1 13 0 13 1 14 0 16 1 15 0 19 1 16 0 22 1 17 0 25 1 18 0 2 1 18 0 5 1 18 0 8 1 18 0 11 1 18 0 14 1 18 0 17 1 18 0 20 1 18 0 23 1 18 0 26 1 19 0 F7
			ptrKntrl9->selected_mode_index = ptrBuffer[1] & 0x0F;
			
			// Get the current mode_settings using the channel as mode index
			mode_settings_t ms = Settings_GetModeSettings(ptrKntrl9->selected_mode_index);
			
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
				LedManager_Set_Color(0, i, red, green, blue, false);
				
				LedManager_Display_Number(red, green, blue, i, 500);
			}
			
			// Write to EEPROM at location
			Settings_Save_Mode_Settings(ptrKntrl9->selected_mode_index, ms);

			LedManager_Blink(127, 127, 127, 2, 100);
			
			// Switch to this mode
			Mode_Init(ptrKntrl9);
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
			if(SendIdentityResponse())
			{
				// Enable Ableton mode
				enabled_modes |= MODE_ABLETON;
				
				ptrKntrl9->selected_mode_index = ABLETON_MODE_INDEX;
				
				// Switch to Ableton mode
				Mode_Update(ptrKntrl9);
			}
		}
		else
		{
			if(_mode_handle_sysex != NULL)
			{
				_mode_handle_sysex(ptrKntrl9, ptrBuffer);
			}
		}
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
void Mode_Move_Index(kntrl9_t *ptrKntrl9, int8_t direction)
{
	ptrKntrl9->selected_mode_index += direction;
	
	if(ptrKntrl9->selected_mode_index < 0)
	{
		ptrKntrl9->selected_mode_index = NUM_MODES - 1;
	}
	
	if(ptrKntrl9->selected_mode_index >= NUM_MODES)
	{
		ptrKntrl9->selected_mode_index = 0;
	}
	
	// Update LED
	LedManager_Set_Color(0, ptrKntrl9->selected_mode_index, 128, 128, 128, true);
}

void Mode_Handle_Button_Press(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.type == SHIFT_BUTTON_INDEX)
	{
		// Shift was just pressed. enable selecting_mode mode.
		ptrKntrl9->selecting_mode = true;
		LedManager_Set_Color(0, ptrKntrl9->selected_mode_index, 128, 128, 128, true);
	}
	else if(!ptrKntrl9->selecting_mode && _mode_handle_button_press != NULL)
	{
		_mode_handle_button_press(button);
	}
}

void Mode_Handle_Button_Release(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.type == SHIFT_BUTTON_INDEX)
	{
		// Shift was just released. If we were in selecting_mode mode, apply the new mode.
		if(ptrKntrl9->selecting_mode)
		{
			// Update the mode, using the new selected mode index.
			Mode_Update(ptrKntrl9);
		}
		
		// TODO: There might be cases where a shift release is missed, in which case the midi_shift_value will never be updated. Maybe
		// use Button_Shift_Is_Pressed(buttons) here in stead of hard coded false.
		ptrKntrl9->selecting_mode = false;
	}
	else
	{
		if(ptrKntrl9->selecting_mode)
		{
			// Shift button is pressed while one of the other buttons is released. This select mode index.
			switch(button.type)
			{
				case LEFT_BUTTON_INDEX:
				Mode_Move_Index(ptrKntrl9, -1);
				break;
				case RIGHT_BUTTON_INDEX:
				Mode_Move_Index(ptrKntrl9, 1);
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
