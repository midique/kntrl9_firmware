/*
* Settings.c
*
* Created: 7/18/2020 23:23:13
*  Author: Koen


#include "Settings.h"
#include "LedManager.h"
#include "Modes/Modes.h"

eevars_t EEMEM eevars;

//Reads settings for the given mode index from the EEPROM to the _mode_settings and _global_settings.
void Settings_Load(mode_settings_t *_mode_settings, global_settings_t *_global_settings, uint8_t mode_index)
{
	if(!EEPROM_is_programmed() || ALWAYS_UPDATE_EEPROM)
	{
		LogMessage("Creating new settings...");
		//Settings_Create_And_Save_Default_Settings();
		LogMessage("Done creating new settings...");
	}
	
	// Load settings from EEPROM into _global_settings and _mode_settings
	LogMessage("Loading mode settings for current mode...");
	Settings_Load_Mode_Settings(_mode_settings, mode_index);
	LogMessage("Loading global setting...");
	Settings_Load_Global_Settings(_global_settings);
}

// Creates default settings for the given channel
mode_settings_t Settings_Create_Default_Channel_Mode_Settings(uint8_t channel)
{
	mode_settings_t mode_settings;
	
	for(uint8_t c = 0; c < NUM_TRACKS; c++)
	{
		for(uint8_t k = 0; k < 3; k++)
		{
			uint8_t knob_index = c * 3 + k;
			
			// By default, use the channel number as cc channel
			mode_settings.knob_settings[knob_index].cc_channel = channel;
			mode_settings.knob_settings[knob_index].cc_id = knob_index;
		}
	}
	for(uint8_t l = 0; l < NUM_LEDS; l++)
	{
		mode_settings.led_color[l] = 0xFFFF;
	}
	
	return mode_settings;
}

void Settings_Load_Mode_Settings(mode_settings_t *mode_settings, uint8_t mode_index)
{
	if(mode_index == MODE_INDEX_ABLETON)
	{
		// For Ableton, always create the default settings for the LIVE_CHANNEL (8)
		*mode_settings = Settings_Create_Default_Channel_Mode_Settings(LIVE_CHANNEL);
	}
	else
	{
		// Otherwise, read from EEPROM
		eeprom_busy_wait();
		eeprom_read_block((void *)mode_settings, (const void *)&(eevars.settings.mode_settings[global_settings.mode_index]), sizeof(mode_settings_t));
	}
}

void Settings_Load_Global_Settings(global_settings_t *_global_settings)
{
	eeprom_busy_wait();
	eeprom_read_block((void*)_global_settings, (const void *)&eevars.settings.global_settings, sizeof(global_settings_t));
}

void Settings_Create_And_Save_Default_Settings()
{
	settings_t default_settings = {
		.global_settings = {
			.progd_flag = PROGD_FLAG,
			.mode = 0,
		},
	};
	
	for(uint8_t m = 0; m < NUM_MODES - 1; m++)
	{
		default_settings.mode_settings[m] = Settings_Create_Default_Channel_Mode_Settings(m);
	}
	
	LogMessage("Waiting for EEPROM...");
	eeprom_busy_wait();
	LogMessage("Writing to EEPROM...");
	eeprom_update_block((const void *)&(default_settings), (void *)&eevars.settings, sizeof(default_settings));
}

void Settings_Save_Mode_Settings(uint8_t mode_index, mode_settings_t mode_settings)
{
	eeprom_busy_wait();
	eeprom_update_block((const void *)&(mode_settings), (void *)&eevars.settings.mode_settings[mode_index], sizeof(mode_settings));
}

//void EEPROM_UpdateColorRatio(color_ratio_t *color_ratio)
//{
	//eeprom_update_block(color_ratio, &eevars.settings.global_settings.color_ratio, sizeof(color_ratio_t));
//}

void SaveSettings(uint8_t _mode_index)
{
	//eeprom_update_block(&settings, &eevars.settings, sizeof(settings_t));
}

bool EEPROM_is_programmed()
{
	uint16_t progd_flag = eeprom_read_word(&eevars.settings.global_settings.progd_flag);
	
	return progd_flag == PROGD_FLAG;
}


*/