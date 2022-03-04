#ifndef _KNTRL9_H_
#define _KNTRL9_H_

	#define HISTORY_SIZE 1

	#include "Settings/Settings.h"

	// TODO put button_t, knob_t and track_t in corresponding header files, without causing circular references.

	typedef struct
	{
		uint8_t address; /**< The HW address of the button. */
		uint8_t count;  /**< The number of times a button value change was registered (for debouncing purposes). */
		uint8_t current_state; /**< The current state: BUTTON_STATE_RELEASED or BUTTON_STATE_PRESSED. */
		uint8_t last_state; /**< The previous state: BUTTON_STATE_RELEASED or BUTTON_STATE_PRESSED. */
		knob_settings_t *ptrSettings; /**< Pointer to the MIDI settings of this button */
		int8_t midi_cc_identifier; /**< The attached MIDI CC identifier for the MIDI message fired when button is released (or -1 when no MIDI CC event). */
		uint8_t midi_channel; /**< The attached MIDI CC channel, fired when button is released. */
		bool event_flag; /**< Flag to indicate some event happened and action should be taken. */
		uint8_t type; /**< Type of button: RIGHT_BUTTON_INDEX, LEFT_BUTTON_INDEX, SHIFT_BUTTON_INDEX. */
		uint16_t last_sent_value; /**< The last value that was sent over MIDI. */
	} button_t;

	typedef struct
	{
		uint16_t last_read_value; /**< The last read (raw) value from the ADC */
	
		uint8_t value_history_index;
		uint16_t value_history[HISTORY_SIZE];
		uint16_t value_history_sum; /**< The sum of all values in the array */
		uint8_t value_history_size; /**< The active size of the array. 0 means there are no (current) values in the array (for instance when the device is reset) */
		uint16_t value_average;
		uint16_t previous_value_average;
		
		knob_settings_t *ptrKnobSettings;
			
		bool has_changed;
		
		uint16_t last_sent_value; /**< The last sent value */
	
		// The MIDI channel number (0-15 = 1-16)
		// uint8_t midi_channel_number;
	
		// The MIDI control number for CC (0-127)
		//uint8_t midi_control_number;
	
		uint8_t midi_message_type;
	} knob_t;

	typedef struct
	{
		// The number of the track (0-NUM_TRACKS-1)
		uint8_t track_number;
		// The knobs on this track
		knob_t knobs[NUM_ROWS];
	} track_t;

	typedef struct
	{
		track_t tracks[NUM_TRACKS];
		button_t buttons[NUM_BUTTONS];
		global_settings_t global_settings;
		mode_settings_t mode_settings;
		uint8_t selected_mode; //< The selected mode index (user selected, not active yet)
		uint8_t mode; //< The currently active mode
		int8_t template_index; //< The currently active template for manual mode
		int8_t selected_template_index; //< The selected template for manual mode
		uint8_t state;
	} kntrl9_t;

#endif