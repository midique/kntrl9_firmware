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
//#include "LedManager.h"
//#include "Modes/Modes.h"

#define PROGD_FLAG 0xb000
#define ALWAYS_UPDATE_EEPROM false
#define NUM_MODES 5

#define MAX_CC_VALUE 0b11111111111111

#define NUM_CHANNELS 9

/* The MIDI CC channel that is reserved for Ableton use only */
#define LIVE_CHANNEL 8

/* LED SETTINGS */
#define NUM_LEDS 9

#define NUM_BUTTONS 3

/* MIDI SETTINGS */
#define LIVE_MIDI_CHANNEL 8
#define MIDI_VIRTUAL_CABLE 0

#define MODE_ABLETON 1
#define MODE_MANUAL 2
#define MODE_CALIBRATE 4
#define MODE_TEST 8
#define MODE_INITIAL 16

#define ENABLE_DEBUG_LIGHTS false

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
	knob_settings_t knob_settings[NUM_CHANNELS * 3];
	uint16_t led_color[NUM_LEDS]; //< A compressed RGB value (8 bit, 256 colors)
} mode_settings_t;

typedef struct {
	uint16_t progd_flag;
	color_ratio_t color_ratio;
	uint8_t mode;
	int8_t mode_index;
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

/* Functions */
void ReadColorRatio(color_ratio_t *color_ratio);
void EEPROM_UpdateColorRatio(color_ratio_t *color_ratio);
void CheckEEPROMValues();
void Settings_Update(mode_settings_t *mode_settings, global_settings_t *global_settings);
void CreateDefaultSettings();
void SaveSettings(uint8_t _mode_index);
bool EEPROM_is_programmed();

/*
	Returns default mode settings for a given channel
*/
mode_settings_t Settings_Create_Channel_Mode_Settings(uint8_t channel);

void Settings_Load_Mode_Settings(mode_settings_t *mode_settings);
void Settings_Save_Mode_Settings(uint8_t mode_index, mode_settings_t mode_settings);

#endif /* SETTINGS_H_ */