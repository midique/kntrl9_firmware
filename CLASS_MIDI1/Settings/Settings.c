/*
* Settings.c
*
* Created: 7/18/2020 23:23:13
*  Author: Koen
*/

#include "Settings.h"
#include "../LedManager.h"

eevars_t EEMEM eevars;

void Settings_Init()
{
	if(!Settings_EEPROM_is_programmed() || ALWAYS_UPDATE_EEPROM)
	{
		// TODO Enable some synchronous blinking
		LedManager_Blink_Async(128, 0, 128, 1, 50);
		
		settings_t settings = {
			.global_settings = {
				.progd_flag = PROGD_FLAG,
				.mode = 0,
			}
		};
		
		// Create new settings and save them into the EEPROM
		for(uint8_t mode_index = 0; mode_index < NUM_MODES; mode_index++)
		{
			mode_settings_t mode_settings;
			
			for(uint8_t c = 0; c < NUM_TRACKS; c++)
			{
				for(uint8_t k = 0; k < 3; k++)
				{
					uint8_t knob_index = c * 3 + k;
					
					// Set the knob message type bit to CC
					Settings_SetBit(&mode_settings.knob_message_types, knob_index, MIDI_MESSAGE_TYPE_CC);
					
					mode_settings.knob_settings[knob_index].cc_channel = mode_index;
					mode_settings.knob_settings[knob_index].cc_id = knob_index;
				}
			}
			for(uint8_t l = 0; l < NUM_LEDS; l++)
			{
				switch(mode_index)
				{
					case 1:
					mode_settings.led_color[l] = 0xF000;
					break;
					case 2:
					mode_settings.led_color[l] = 0x0F00;
					break;
					case 3:
					mode_settings.led_color[l] = 0x00F0;
					break;
					default:
					mode_settings.led_color[l] = 0x000F;
					break;
				}
			}
			
			settings.mode_settings[mode_index] = mode_settings;
		}
		
		eeprom_busy_wait();
		
		// BAM!! Save the whole shebang into the EEPROM
		eeprom_update_block((const void *)&settings, (void *)&eevars.settings, sizeof(eevars));

		LedManager_Blink_Async(128, 128, 128, 2, 50);
		// TODO Disable blinking
	}
}

void Settings_Save_Mode_Settings(unsigned int mode_index, mode_settings_t mode_settings)
{
	eeprom_busy_wait();
	// BAM!! Save the whole shebang into the EEPROM
	eeprom_update_block((const void *)&mode_settings, (void *)&eevars.settings.mode_settings[mode_index], sizeof(mode_settings));
}

mode_settings_t Settings_GetModeSettings(uint8_t mode_index)
{
	mode_settings_t _mode_settings;
	
	eeprom_busy_wait();
	eeprom_read_block((void *)&_mode_settings, (const void *)&(eevars.settings.mode_settings[mode_index]), sizeof(mode_settings_t));
	
	return _mode_settings;
}

global_settings_t Settings_GetGlobalSettings()
{
	global_settings_t _global_settings;
	eeprom_busy_wait();
	eeprom_read_block((void *)&_global_settings, (const void *)&(eevars.settings.global_settings), sizeof(global_settings_t));
	
	return _global_settings;
}

bool Settings_GetBit(unsigned long source, uint8_t bit_index)
{
	return ((1 << bit_index) & source) >> bit_index;
}

void Settings_SetBit(unsigned long *source, uint8_t bit_index, bool value)
{
	*source |= (value << bit_index);
}

bool Settings_EEPROM_is_programmed()
{
	uint16_t progd_flag = eeprom_read_word(&eevars.settings.global_settings.progd_flag);
	
	return progd_flag == PROGD_FLAG;
}
