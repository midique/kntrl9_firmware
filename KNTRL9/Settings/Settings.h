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

/* Change this to update to a new EEPROM version (resetting all data!) */
#define PROGD_FLAG 40
/* The firmware version (update on every release!) */
#define FIRMWARE_VERSION 1
/* Or YOLO and set this to true to update the EEPROM on EVERY BOOT! Only use when desperate! */
#define ALWAYS_UPDATE_EEPROM false
/* The amount of templates (since, at time of writing, every mode holds about 124 bytes, take the amount of memory into account!) */
#define NUM_TEMPLATES 5
/* The amount of user selectable modes */
#define NUM_SELECTABLE_MODES 2

/* The number of knobs and faders. */
#define NUM_KNOBS 9*4
/* LED SETTINGS */
#define NUM_LEDS 9
/* The index of the first LED */
#define LED_START_CC_IDENTIFIER 41
/* The number of push buttons */
#define NUM_BUTTONS 3

/* The max CC value for faders in Ableton */
#define MODE_ABLETON_MAX_FADER_VALUE 0x6b
/* MIDI SETTINGS */
/* The MIDI CC channel that is reserved for Ableton use only (0-based) */
#define MIDI_VIRTUAL_CABLE 0

#define STATE_MANUAL_INIT 1
#define STATE_ABLETON_INIT 2
#define STATE_SELECTION_INIT 4
#define STATE_SELECTION 8

#define STATE_MANUAL 16
#define STATE_ABLETON 32
#define STATE_ABLETON_EXIT 64
#define STATE_ABLETON_RECONNECT 128

#define MIDI_MESSAGE_TYPE_DISABLED 0
#define MIDI_MESSAGE_TYPE_CC 1
#define MIDI_MESSAGE_TYPE_CC_14_BIT 2
#define MIDI_MESSAGE_TYPE_NRPN 3

#define SETTINGS_READ_MODE_NORMAL 0
#define SETTINGS_READ_MODE_MSB 1
#define SETTINGS_READ_MODE_LSB 2

/* For debugging purposes. Set to false before release. */
#define ENABLE_DEBUG_LIGHTS true

#define SETTINGS_SYSEX_SIZE sizeof(settings_t) + 2

/* Knob settings contain the CC options for a knob */
typedef struct {
	uint8_t val1;
	uint8_t val2;
	uint8_t val3;
	uint8_t val4;
} knob_settings_t;

// TODO: Channel number can be cut in half when using nibbles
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
	uint16_t firmware_version;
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

void Settings_Init(bool reset_to_factory_defaults);

mode_settings_t Settings_GetModeSettings(uint8_t mode_index);
uint8_t* Settings_Dump(uint8_t read_mode);
mode_settings_t Settings_GetAbletonModeSettings(uint8_t cc_channel);

global_settings_t Settings_GetGlobalSettings();
void Settings_Save_Mode_Settings(unsigned int, mode_settings_t);

uint8_t Settings_GetKnobType(mode_settings_t *settings, uint32_t knob_index);
void Settings_SetKnobType(mode_settings_t *settings, uint32_t knob_index, uint32_t value);
void Settings_SaveLastKnownModeIndex(uint8_t mode_index);
uint8_t Settings_GetLastKnownModeIndex();

bool Settings_EEPROM_is_programmed();

void Settings_StartDFUMode();

#endif /* SETTINGS_H_ */