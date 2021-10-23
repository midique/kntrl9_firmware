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

/* Change this to update to a new EEPROM version */
#define PROGD_FLAG 0x0011
/* Or YOLO and set this to true to update the EEPROM at EVERY BOOT! Only use when desperate! */
#define ALWAYS_UPDATE_EEPROM false
/* The amount of modes (since, at time of writing, every mode holds about 124 bytes, take the amount of memory into account!) */
#define NUM_MODES 5
/* The number of tracks. A track is a unit containing an LED, two knobs and a fader. */
#define NUM_TRACKS 9
/* The MIDI CC channel that is reserved for Ableton use only */
#define LIVE_CHANNEL 8
/* The number of rows (including knobs and faders) */
#define NUM_ROWS 4
/* LED SETTINGS */
#define NUM_LEDS 9
/* The number of knobs. */
#define NUM_KNOBS NUM_TRACKS * NUM_ROWS

#define NUM_BUTTONS 3

/* MIDI SETTINGS */
#define LIVE_MIDI_CHANNEL 8
#define MIDI_VIRTUAL_CABLE 0

#define MODE_ABLETON 1
#define MODE_MANUAL 2
#define MODE_TEST 8
#define MODE_INITIAL 16

#define ABLETON_MODE_INDEX 5

#define MIDI_MESSAGE_TYPE_CC 0
#define MIDI_MESSAGE_TYPE_CC_14_BIT 1

/* For debugging purposes. Set to false before release. */
#define ENABLE_DEBUG_LIGHTS true

/* TODO: Seen that there will be only one model of the KNTRL9, this may just as well be removed since it doesn't help */
typedef struct
{
	double red;
	double green;
	double blue;
} color_ratio_t;

/* Knob settings contain the CC options for a knob */
typedef struct {
	uint8_t cc_id;
	uint8_t cc_channel;
	uint8_t val1;
	uint8_t val2;
} knob_settings_t;

// TODO: Channel number can be cut in half when using nibbles
typedef struct {
	knob_settings_t knob_settings[NUM_TRACKS * 3];
	knob_settings_t button_settings[NUM_BUTTONS - 1]; //< Settings for the two push buttons (except the shift button)
	unsigned long knob_message_types; //< 32 bits to save 27 boolean modes (will be expanded later)
	uint16_t led_color[NUM_LEDS]; //< A compressed RGB value (16 bit)
} mode_settings_t;

typedef struct {
	uint16_t progd_flag;
	int8_t last_known_mode_index; //< The saved mode index
} global_settings_t;

typedef struct {
	global_settings_t global_settings;
	mode_settings_t mode_settings[NUM_MODES];
} settings_t;

typedef struct {
	uint8_t dummy; // To occupy address 0
	settings_t settings;
} eevars_t;

extern eevars_t EEMEM eevars;
extern global_settings_t global_settings;
extern mode_settings_t mode_settings;

void Settings_Init();

mode_settings_t Settings_GetModeSettings(uint8_t mode_index);
mode_settings_t Settings_GetAbletonModeSettings();

global_settings_t Settings_GetGlobalSettings();
void Settings_Save_Mode_Settings(unsigned int, mode_settings_t);

bool Settings_GetBit(unsigned long source, uint8_t bit_index);
void Settings_SetBit(unsigned long *source, uint8_t bit_index, bool value);

bool Settings_EEPROM_is_programmed();

#endif /* SETTINGS_H_ */