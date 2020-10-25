/*
* Settings.c
*
* Created: 7/18/2020 23:23:13
*  Author: Koen
*/

#include "Settings.h"
#include "LedManager.h"
#include "Modes/Modes.h"

eevars_t EEMEM eevars;

void Settings_Update(mode_settings_t *_mode_settings, global_settings_t *_global_settings)
{
	if(!EEPROM_is_programmed() || ALWAYS_UPDATE_EEPROM)
	{
		CreateDefaultSettings();
		Leds_Blink_All_Start(128, 128, 0, 3, 50);
	}
	
	if(_global_settings->mode_index >= NUM_MODES)
	{
		_global_settings->mode_index = 0;
	}
	
	Settings_Load_Mode_Settings(&mode_settings);
	eeprom_busy_wait();
	eeprom_read_block((void*)_global_settings, (const void *)&eevars.settings.global_settings, sizeof(global_settings_t));
}

/* Creates default settings for the given channel */
mode_settings_t Settings_Create_Channel_Mode_Settings(uint8_t channel)
{
	mode_settings_t s;
	
	for(uint8_t m = 0; m < NUM_MODES; m++)
	{
		for(uint8_t c = 0; c < NUM_CHANNELS; c++)
		{
			for(uint8_t k = 0; k < 3; k++)
			{
				uint8_t knob_index = c * 3 + k;
				
				s.knob_settings[knob_index].cc_channel = m;
				s.knob_settings[knob_index].cc_id = knob_index;
			}
		}
	}
	
	return s;
}

void Settings_Load_Mode_Settings(mode_settings_t *mode_settings)
{
	if(global_settings.mode_index == MODE_INDEX_ABLETON)
	{
		*mode_settings = Settings_Create_Channel_Mode_Settings(LIVE_CHANNEL);
	}
	else
	{
		eeprom_busy_wait();
		eeprom_read_block((void *)mode_settings, (const void *)&(eevars.settings.mode_settings[global_settings.mode_index]), sizeof(mode_settings_t));
	}
}

void CreateDefaultSettings()
{
	settings_t default_settings = {
		.global_settings = {
			.progd_flag = PROGD_FLAG,
			.color_ratio = {
				.red = 1.0,
				.green = 1.0,
				.blue = 1.0,
			},
			.mode = MODE_MANUAL,
		},
	};
	
	for(uint8_t m = 0; m < NUM_MODES - 1; m++)
	{
		default_settings.mode_settings[m] = Settings_Create_Channel_Mode_Settings(m);
	}
	
	eeprom_busy_wait();
	eeprom_update_block((const void *)&(default_settings), (void *)&eevars.settings, sizeof(default_settings));
	
#if ENABLE_DEBUG_LIGHTS
	Leds_Blink_All_Start(0, 128, 0, 1, 50);
#endif
}

void Settings_Save_Mode_Settings(uint8_t mode_index, mode_settings_t mode_settings)
{
	eeprom_busy_wait();
	eeprom_update_block((const void *)&(mode_settings), (void *)&eevars.settings.mode_settings[mode_index], sizeof(mode_settings));
}

void EEPROM_UpdateColorRatio(color_ratio_t *color_ratio)
{
	eeprom_update_block(color_ratio, &eevars.settings.global_settings.color_ratio, sizeof(color_ratio_t));
}

void SaveSettings(uint8_t _mode_index)
{
	//eeprom_update_block(&settings, &eevars.settings, sizeof(settings_t));
}

bool EEPROM_is_programmed()
{
	uint16_t progd_flag = eeprom_read_word(&eevars.settings.global_settings.progd_flag);
	
	return progd_flag == PROGD_FLAG;
}


