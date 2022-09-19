/*
* Settings.h
*
* Created: 7/12/2020 14:35:54
*  Author: Koen
*/


#ifndef SETTINGS_H_
#define SETTINGS_H_

#include <avr/eeprom.h>
#include <stdbool.h>

/* Change this to update to a new EEPROM version (resetting and thus deleting all EEPROM data) */
#define PROGD_FLAG 45
/* The firmware version (update on every release!) MAX 7 bits each!! */
#define FIRMWARE_VERSION_MINOR 0x05
#define FIRMWARE_VERSION_MAJOR 0x00
/* Or YOLO and set this to true to update the EEPROM on EVERY BOOT! Only use when desperate! */
#define ALWAYS_UPDATE_EEPROM false
/* The amount of templates (since, at time of writing, every mode holds about 124 bytes, take the amount of memory into account!) */
#define NUM_TEMPLATES 5
/* The amount of user selectable modes */
#define NUM_SELECTABLE_MODES 2

/* The MIDI CC channel that is reserved for Ableton use only (0-based) */
#define LIVE_CHANNEL 7

#define MAX_CC_VALUE 0x7F /*< Max 7 bit CC value */
#define MAX_14_BIT_CC_VALUE 0x3FFF /*< Max 14 bit CC value */
#define MAX_NRPN_VALUE 0x3FFF /*< Max NRPN value */

/* The number of knobs and faders. */
#define NUM_KNOBS 9*4
/* LED SETTINGS */
#define NUM_LEDS 9
/* The index of the first LED */
#define LED_START_CC_IDENTIFIER 0x70
/* The number of push buttons */
#define NUM_BUTTONS 3

/* MIDI SETTINGS */
#define MIDI_VIRTUAL_CABLE 0
#define ABLETON_MAX_SLIDER_VALUE 109
#define ABLETON_MAX_ROTARY_VALUE 128

#define MIDI_MESSAGE_TYPE_DISABLED 0
#define MIDI_MESSAGE_TYPE_CC 1
#define MIDI_MESSAGE_TYPE_CC_14_BIT 2
#define MIDI_MESSAGE_TYPE_NRPN 3

#define SETTINGS_READ_MODE_NORMAL 0
#define SETTINGS_READ_MODE_MSB 1
#define SETTINGS_READ_MODE_LSB 2

/* STATES */
#define STATE_MANUAL_INIT 1
#define STATE_ABLETON_INIT 2
#define STATE_SELECTION_INIT 3
#define STATE_SELECTION 4

#define STATE_MANUAL 5
#define STATE_ABLETON 6
#define STATE_ABLETON_EXIT 7
#define STATE_ABLETON_RECONNECT 8

/* Knob settings contain the CC options for a knob */
typedef struct {
	uint8_t val1 : 7;
	uint8_t val2 : 7;
	uint8_t valMin : 7;
	uint8_t valMax : 7;
	uint8_t channel : 4;
	/* This would bring the total bits over the 32 bits threshold and is now saved in mode_settings_t.knob_message_types_n */
	//uint8_t message_type : 2;
} knob_settings_t;

typedef struct {
	knob_settings_t knob_settings[NUM_KNOBS];
	knob_settings_t button_settings[NUM_BUTTONS]; //< Settings for the two push buttons (except the shift button)
	uint32_t knob_message_types_1; //< 32 bits to save two bits for each of the first 16/36 knob types (00: disabled, 01: CC, 10: 14 bits, 11: NRPN)
	uint32_t knob_message_types_2; //< 32 bits to save two bits for each of the following 16 knob types (17-32/36) (00: disabled, 01: CC, 10: 14 bits, 11: NRPN)
	uint8_t knob_message_types_3; //< 8 bits to save two bits for each of the last 4/36 knob types (00: disabled, 01: CC, 10: 14 bits, 11: NRPN)
	uint8_t led_color_index[NUM_LEDS]; //< Integer value indicating the color
} mode_settings_t;

typedef struct {
	uint16_t progd_flag;
	int8_t last_known_mode_index; //< The saved mode index
	uint8_t brightness; //< Brightness of the LEDs
} global_settings_t;

typedef struct {
	global_settings_t global_settings;
	mode_settings_t mode_settings[NUM_TEMPLATES];
} settings_t;

typedef struct {
	uint8_t dummy; //< To occupy address 0
	settings_t settings;
} eevars_t;

extern eevars_t EEMEM eevars;
extern global_settings_t global_settings;
extern mode_settings_t mode_settings;
extern settings_t settings;

/* 
Initialize the settings. 
	reset_to_factory_defaults: set to true to reset the EEPROM to factory defaults */
void Settings_Init(bool reset_to_factory_defaults);

/* 
Retrieves mode settings from the EEPROM. 
	mode_index: the index of the requested mode */
mode_settings_t Settings_GetModeSettings(uint8_t mode_index);

/* 
Generates Ableton settings. 
	cc_channel: the channel on which Ableton operates */
mode_settings_t Settings_GetAbletonModeSettings(uint8_t cc_channel);

/* 
Retrieves the global settings from the EEPROM */
global_settings_t Settings_GetGlobalSettings();

/* 
Saves mode settings to the EEPROM
		mode_index: the mode to overwrite
		mode_settings: the settings to save */
void Settings_Save_Mode_Settings(unsigned int mode_index, mode_settings_t mode_settings);

/* 
Saves the last selected mode index to the EEPROM
	mode_index: The mode index 
 */
void Settings_SaveLastKnownModeIndex(uint8_t mode_index);

/* 
Retrieve the last selected mode index from the EEPROM
 */
uint8_t Settings_GetLastKnownModeIndex();

/* 
Decompresses the knob type from the knob_message_types vars
*/
uint8_t Settings_GetKnobType(mode_settings_t *settings, uint32_t knob_index);

/*
Sets the knob type into the settings using one 64 bit unsigned int and one 8 bit
*/
void Settings_SetKnobType(mode_settings_t *settings, uint32_t knob_index, uint32_t value);

/*
Checks whether the EEPROM needs updating by comparing the value in the EEPROM with PROGD_FLAG
*/
bool Settings_EEPROM_is_programmed();

#endif /* SETTINGS_H_ */