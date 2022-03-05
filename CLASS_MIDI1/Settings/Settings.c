/*
* Settings.c
*
* Created: 7/18/2020 23:23:13
*  Author: Koen
*/

#include "Settings.h"
#include "../Button.h"
#include "../LedManager.h"

eevars_t EEMEM eevars;

void Settings_Init(bool reset_to_factory_defaults)
{
	if(!Settings_EEPROM_is_programmed() || reset_to_factory_defaults || ALWAYS_UPDATE_EEPROM)
	{
		// There are no settings in EEPROM (Or we always want to update EEPROM for some reason). New settings will be created.
		
		// TODO Enable some synchronous blinking
		LedManager_Blink(64, 0, 64, 1, 50);
		
		settings_t settings = {
			.global_settings = {
				.progd_flag = PROGD_FLAG,
			}
		};
		
		// Create new settings and save them into the EEPROM
		for(uint8_t template_index = 0; template_index < NUM_TEMPLATES; template_index++)
		{
			mode_settings_t mode_settings;
			
			for(uint8_t t = 0; t < NUM_LEDS; t++)
			{
				// Pick a default color using the template index
				mode_settings.led_color_index[t] = template_index;
				
				for(uint8_t knob_index = 0; knob_index < NUM_KNOBS; knob_index++)
				{
					// Set the knob message type bit to CC
					Settings_SetKnobType(&mode_settings, knob_index, MIDI_MESSAGE_TYPE_CC);
					
					mode_settings.knob_settings[knob_index].val4 = template_index;
					mode_settings.knob_settings[knob_index].val1 = knob_index;
				}
				
				for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
				{
					if(button_index == SHIFT_BUTTON_INDEX)
					{
						mode_settings.button_settings[button_index].val4 = -1;
						mode_settings.button_settings[button_index].val1 = -1;
						mode_settings.button_settings[button_index].val2 = 0;
						mode_settings.button_settings[button_index].val3 = 0;
					}
					else
					{
						mode_settings.button_settings[button_index].val4 = template_index;
						mode_settings.button_settings[button_index].val1 = 69 + button_index;
						mode_settings.button_settings[button_index].val2 = 0;
						mode_settings.button_settings[button_index].val3 = 127;
					}
				}
				
				settings.mode_settings[template_index] = mode_settings;
			}
			
			eeprom_busy_wait();
			
			// BAM!! Save the whole shebang into the EEPROM
			eeprom_update_block((const void *)&settings, (void *)&eevars.settings, sizeof(eevars));

			LedManager_Blink(64, 0, 0, 2, 50);
			// TODO Disable asynchronous blinking
		}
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

mode_settings_t Settings_GetAbletonModeSettings()
{
	mode_settings_t mode_settings;
	
	for(uint8_t knob_index = 0; knob_index < NUM_KNOBS; knob_index++)
	{
		// Set the knob message type bit to CC
		Settings_SetKnobType(&mode_settings, knob_index, MIDI_MESSAGE_TYPE_CC);
		
		mode_settings.knob_settings[knob_index].val1 = knob_index;
		mode_settings.knob_settings[knob_index].val4 = LIVE_MIDI_CHANNEL;
	}
	
	for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
	{
		if(button_index == SHIFT_BUTTON_INDEX)
		{
			mode_settings.button_settings[button_index].val1 = -1;
			mode_settings.button_settings[button_index].val2 = 0;
			mode_settings.button_settings[button_index].val3 = 0;
			mode_settings.button_settings[button_index].val4 = -1;
		}
		else
		{
			mode_settings.button_settings[button_index].val1 = 69 + button_index;
			mode_settings.button_settings[button_index].val2 = 0;
			mode_settings.button_settings[button_index].val3 = 127;
			mode_settings.button_settings[button_index].val4 = LIVE_MIDI_CHANNEL;
		}
	}
	
	return mode_settings;
}

global_settings_t Settings_GetGlobalSettings()
{
	global_settings_t _global_settings;
	eeprom_busy_wait();
	eeprom_read_block((void *)&_global_settings, (const void *)&(eevars.settings.global_settings), sizeof(global_settings_t));
	
	return _global_settings;
}

/* Sets the knob type into the settings using one 64 bit unsigned int and one 8 bit */
void Settings_SetKnobType(mode_settings_t *settings, uint32_t knob_index, uint32_t value)
{
	if (knob_index < 16)
	{
		uint32_t bit_mask = ((uint32_t)3 << (knob_index * (uint32_t)2));
		settings->knob_message_types_1 = (settings->knob_message_types_1 & (~bit_mask)) | (value << ((uint32_t)knob_index * (uint32_t)2));
	}
	else if (knob_index >= 16 && knob_index < 32)
	{
		uint32_t bit_mask = ((uint32_t)3 << ((knob_index - 16) * (uint32_t)2));
		settings->knob_message_types_2 = (settings->knob_message_types_2 & (~bit_mask)) | (value << ((knob_index - 16) * 2));
	}
	else
	{
		uint8_t bit_mask = (3 << ((knob_index - 32) * 2));
		settings->knob_message_types_3 = (settings->knob_message_types_3 & (~bit_mask)) | (value << ((knob_index - 32) * 2));
	}
}


/* Sets the knob type into the settings using one 64 bit unsigned int and one 8 bit */
uint8_t Settings_GetKnobType(mode_settings_t *settings, uint32_t knob_index)
{
	if (knob_index < 16)
	{
		uint32_t bit_mask = ((uint32_t)3 << (knob_index * (uint32_t)2));

		// Shift the value into knob_message_types_1 using a shifted 3 (0b11) as mask
		return (settings->knob_message_types_1 & bit_mask) >> ((uint32_t)knob_index * (uint32_t)2);
	}
	else if (knob_index >= 16 && knob_index < 32)
	{
		uint32_t bit_mask = ((uint32_t)3 << ((knob_index - 16) * (uint32_t)2));

		// Shift the value into knob_message_types_2 using a shifted 3 (0b11) as mask
		return (settings->knob_message_types_2 & bit_mask) >> ((uint32_t)(knob_index - 16) * (uint32_t)2);
	}
	else
	{
		uint8_t bit_mask = (3 << ((knob_index - 32) * 2));

		// Shift the value into knob_message_types_3 using a shifted 3 (0b11) as mask
		return (settings->knob_message_types_3 & bit_mask) >> ((knob_index - 32) * 2);
	}
}


bool Settings_EEPROM_is_programmed()
{
	uint16_t progd_flag = eeprom_read_word(&eevars.settings.global_settings.progd_flag);
	
	return progd_flag == PROGD_FLAG;
}