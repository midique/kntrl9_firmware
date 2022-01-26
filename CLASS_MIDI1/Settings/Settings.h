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
#define PROGD_FLAG 22
/* Or YOLO and set this to true to update the EEPROM on EVERY BOOT! Only use when desperate! */
#define ALWAYS_UPDATE_EEPROM false
/* The amount of templates (since, at time of writing, every mode holds about 124 bytes, take the amount of memory into account!) */
#define NUM_TEMPLATES 5
/* The amount of user selectable modes */
#define NUM_SELECTABLE_MODES 2

/* The number of tracks. A track is a unit containing an LED, three knobs and a fader. */
#define NUM_TRACKS 9
/* The number of rows (including knobs and faders, excluding LEDs) */
#define NUM_ROWS 4
/* LED SETTINGS */
#define NUM_LEDS 9
/* The number of push buttons */
#define NUM_BUTTONS 3

/* MIDI SETTINGS */
/* The MIDI CC channel that is reserved for Ableton use only */
#define LIVE_MIDI_CHANNEL 8
#define MIDI_VIRTUAL_CABLE 0

#define MODE_MANUAL_INIT 1
#define MODE_ABLETON_INIT 2
#define MODE_SELECTION_INIT 4
#define MODE_SELECTION 8
#define MODE_IDENTIFYING_ABLETON 16

#define MODE_MANUAL 32
#define MODE_ABLETON 64

#define MIDI_MESSAGE_TYPE_DISABLED 0
#define MIDI_MESSAGE_TYPE_CC 1
#define MIDI_MESSAGE_TYPE_CC_14_BIT 2
#define MIDI_MESSAGE_TYPE_NRPN 3

/* For debugging purposes. Set to false before release. */
#define ENABLE_DEBUG_LIGHTS true

/* Knob settings contain the CC options for a knob */
typedef struct {
	uint8_t cc_id;
	uint8_t cc_channel;
	uint8_t val1;
	uint8_t val2;
} knob_settings_t;

// TODO: Channel number can be cut in half when using nibbles
typedef struct {
	knob_settings_t knob_settings[NUM_TRACKS * NUM_ROWS];
	knob_settings_t button_settings[NUM_BUTTONS]; //< Settings for the two push buttons (except the shift button)
	uint64_t knob_message_types_1; //< 64 bits to save two bits for each of the first 32/36 knob types (00: disabled, 01: CC, 10: 14 bits, 11: NRPN)
	uint8_t knob_message_types_2; //< 8 bits to save two bits for each of the last 4/36 knob types (00: disabled, 01: CC, 10: 14 bits, 11: NRPN)
	uint8_t led_color_index[NUM_LEDS]; //< Integer value indicating the color
} mode_settings_t;

typedef struct {
	uint16_t progd_flag;
	int8_t last_known_mode_index; //< The saved mode index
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

void Settings_Init(bool reset_to_factory_defaults);

mode_settings_t Settings_GetModeSettings(uint8_t mode_index);
mode_settings_t Settings_GetAbletonModeSettings();

global_settings_t Settings_GetGlobalSettings();
void Settings_Save_Mode_Settings(unsigned int, mode_settings_t);

uint8_t Settings_GetKnobType(mode_settings_t *settings, uint8_t knob_index);
void Settings_SetKnobType(mode_settings_t *settings, uint8_t knob_index, uint8_t value);

bool Settings_EEPROM_is_programmed();

void Settings_StartDFUMode();

#endif /* SETTINGS_H_ */