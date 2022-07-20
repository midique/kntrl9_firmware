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

uint8_t Settings_GetDefaultTemplateColor(uint8_t template_index)
{
	return template_index * 114 / NUM_TEMPLATES;
}

void Settings_Init(bool reset_to_factory_defaults)
{
	if(!Settings_EEPROM_is_programmed() || reset_to_factory_defaults || ALWAYS_UPDATE_EEPROM)
	{
		// There are no settings in EEPROM (Or we always want to update EEPROM for some reason). New settings will be created.
		
		// TODO Enable some synchronous blinking
		LedManager_Blink(64, 0, 64, 1, 500);
		
		settings_t _settings = {
			.global_settings = {
				.progd_flag = PROGD_FLAG,
				.last_known_mode_index = 0,
				.brightness = 127
			}
		};
		
		// Create new settings and save them into the EEPROM
		for(uint8_t template_index = 0; template_index < NUM_TEMPLATES; template_index++)
		{
			mode_settings_t mode_settings;
			
			for(uint8_t t = 0; t < NUM_LEDS; t++)
			{
				// Pick a default color using the template index
				mode_settings.led_color_index[t] = Settings_GetDefaultTemplateColor(template_index);
			}
			
			for(uint8_t knob_index = 0; knob_index < NUM_KNOBS; knob_index++)
			{
				// Set the knob message type bit to CC
				Settings_SetKnobType(&mode_settings, knob_index, MIDI_MESSAGE_TYPE_CC);
				
				mode_settings.knob_settings[knob_index].val1 = (knob_index % 9) * 4 + (knob_index / 9);
				mode_settings.knob_settings[knob_index].val2 = 0;
				mode_settings.knob_settings[knob_index].valMin = 0;
				mode_settings.knob_settings[knob_index].valMax = 0;
				mode_settings.knob_settings[knob_index].channel = template_index;
			}
			
			for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
			{
				if(button_index == SHIFT_BUTTON_INDEX)
				{
					mode_settings.button_settings[button_index].val1 = 0;
					mode_settings.button_settings[button_index].val2 = 0;
					mode_settings.button_settings[button_index].valMin = 0;
					mode_settings.button_settings[button_index].valMax = 0;
					mode_settings.button_settings[button_index].channel = 0;
				}
				else
				{
					mode_settings.button_settings[button_index].val1 = 80 + button_index;
					mode_settings.button_settings[button_index].val2 = 0;
					mode_settings.button_settings[button_index].valMin = 0;
					mode_settings.button_settings[button_index].valMax = 127;
					mode_settings.button_settings[button_index].channel = template_index;
				}
			}
			
			_settings.mode_settings[template_index] = mode_settings;
		}
		
		eeprom_busy_wait();
		
		// BAM!! Save the whole shebang into the EEPROM
		eeprom_update_block((const void *)&_settings, (void *)&eevars.settings, sizeof(eevars.settings));

		LedManager_Blink(0, 32, 0, 1, 1000);
	}
}

void Settings_SaveLastKnownModeIndex(uint8_t mode_index)
{
	//eeprom_busy_wait();
	
	//eeprom_update_byte((const uint8_t *)&(eevars.settings.global_settings.last_known_mode_index), mode_index);
}

uint8_t Settings_GetLastKnownModeIndex()
{
	return 0;
	//return eeprom_read_byte((const uint8_t*)&(eevars.settings.global_settings.last_known_mode_index));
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


mode_settings_t Settings_GetAbletonModeSettings(uint8_t cc_channel)
{
	/*
	The settings are as follows
	
	button 0			button 1			button 2 
	LEFT_BUTTON_INDEX	RIGHT_BUTTON_INDEX	SHIFT_BUTTON_INDEX
	cc: 0x50 (80)		cc: 0x51 (81)		cc: N/A
		
	
	knob 0		knob 1		knob 2		knob 3		knob 4		knob 5		knob 6		knob 7		knob 8
	cc1: 0x00	cc1: 0x01	cc1: 0x02	cc1: 0x03	cc1: 0x04	cc1: 0x05	cc1: 0x06	cc1: 0x07	cc1: 0x08
	cc2: 0x20	cc2: 0x21	cc2: 0x22	cc2: 0x23	cc2: 0x24	cc2: 0x25	cc2: 0x26	cc2: 0x27	cc2: 0x28

	knob 9		knob 10		knob 11		knob 12		knob 13		knob 14		knob 15		knob 16		knob 17
	cc1: 0x09	cc1: 0x0A	cc1: 0x0B	cc1: 0x0C	cc1: 0x0D	cc1: 0x0E	cc1: 0x0F	cc1: 0x10	cc1: 0x11
	cc2: 0x29	cc2: 0x2A	cc2: 0x2B	cc2: 0x2C	cc2: 0x2D	cc2: 0x2E	cc2: 0x2F	cc2: 0x30	cc2: 0x31

	knob 18		knob 19		knob 20		knob 21		knob 22		knob 23		knob 24		knob 25		knob 26
	cc1: 0x12	cc1: 0x13	cc1: 0x14	cc1: 0x15	cc1: 0x16	cc1: 0x17	cc1: 0x18	cc1: 0x19	cc1: 0x1A
	cc2: 0x29	cc2: 0x2A	cc2: 0x2B	cc2: 0x2C	cc2: 0x2D	cc2: 0x2E	cc2: 0x2F	cc2: 0x30	cc2: 0x31
	
	knob 27		knob 28		knob 29		knob 30		knob 31		knob 32	*	knob 33	*	knob 34	*	knob 35 *
	fader 1		fader 2		fader 3		fader 4		fader 5		fader 6		fader 7		fader 8		fader 9		
	cc1: 0x1B	cc1: 0x1C	cc1: 0x1D	cc1: 0x1E	cc1: 0x1F	cc1: 0x40	cc1: 0x41	cc1: 0x42	cc1: 0x43
	cc2: 0x29	cc2: 0x2A	cc2: 0x2B	cc2: 0x2C	cc2: 0x2D	cc2: 0x60	cc2: 0x61	cc2: 0x62	cc2: 0x63
	
	led 0 **	led 1		led 2		led 3		led 4		led 5		led 6		led 7		led 8	
	cc: 0x70	cc: 0x71	cc: 0x72	cc: 0x73	cc: 0x74	cc: 0x75	cc: 0x76	cc: 0x77	cc: 0x78
	
	* 0x20 is added to avoid overlap with knobs 0 - 31 using the formula: knob_index + (0x20 * (knob_index / 0x20))
	** Determined by LED_START_CC_IDENTIFIER. Not actually saved in the settings
	*/
	
	mode_settings_t mode_settings;
	
	for(uint8_t knob_index = 0; knob_index < NUM_KNOBS; knob_index++)
	{
		// Set the knob message type bit to CC
		Settings_SetKnobType(&mode_settings, knob_index, MIDI_MESSAGE_TYPE_CC_14_BIT);
		
		// Protect from overlapping because of 14 bit CC (from knob 32, 32 will be added)
		uint8_t midi_identifier = knob_index + (0x20 * (knob_index / 0x20));
		
		mode_settings.knob_settings[knob_index].val1 = midi_identifier;
		mode_settings.knob_settings[knob_index].valMin = 0;
		
		// Faders get a max value of 110 to avoid > 0 dB
		mode_settings.knob_settings[knob_index].valMax = knob_index >= 27 ? ABLETON_MAX_SLIDER_VALUE : ABLETON_MAX_ROTARY_VALUE;
		mode_settings.knob_settings[knob_index].channel = cc_channel;
	}
	
	for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
	{
		if(button_index == SHIFT_BUTTON_INDEX)
		{
			mode_settings.button_settings[button_index].val1 = -1;
			mode_settings.button_settings[button_index].val2 = -1; /*< This button does not send any CC values */
			mode_settings.button_settings[button_index].valMin = 0;
			mode_settings.button_settings[button_index].valMax = 0;
			mode_settings.button_settings[button_index].channel = 0;
		}
		else
		{
			mode_settings.button_settings[button_index].val1 = 0x50 + button_index;
			mode_settings.button_settings[button_index].val2 = 0;
			mode_settings.button_settings[button_index].valMin = 0;
			mode_settings.button_settings[button_index].valMax = 127;
			mode_settings.button_settings[button_index].channel = 7;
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