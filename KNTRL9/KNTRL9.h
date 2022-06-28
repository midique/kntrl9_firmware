#ifndef _KNTRL9_H_
#define _KNTRL9_H_

	#define HISTORY_SIZE 1 /**< The size of the history that will be tracked per knob. If this value is > 1, a moving average will be used over this amount of values. When this value is 1, the values will be sent directly. WATCH OUT. This is for each knob! */

	#include "Settings/Settings.h"

	// TODO put button_t, knob_t and track_t in corresponding header files, without causing circular references.

	typedef struct
	{
		uint8_t address; /**< The HW address of the button. */
		uint8_t count;  /**< The number of times a button value change was registered (for debouncing purposes). */
		uint8_t current_state : 1; /**< The current state: BUTTON_STATE_RELEASED or BUTTON_STATE_PRESSED. */
		uint8_t last_state : 1; /**< The previous state: BUTTON_STATE_RELEASED or BUTTON_STATE_PRESSED. */
		knob_settings_t *ptrSettings; /**< Pointer to the MIDI settings of this button */
		int8_t midi_cc_identifier : 7; /**< The attached MIDI CC identifier for the MIDI message fired when button is released (or -1 when no MIDI CC event). */
		uint8_t midi_channel : 7; /**< The attached MIDI CC channel, fired when button is released. */
		bool event_flag : 1; /**< Flag to indicate some event happened and action should be taken. */
		uint8_t type : 2; /**< Type of button: RIGHT_BUTTON_INDEX, LEFT_BUTTON_INDEX, SHIFT_BUTTON_INDEX. */
		uint16_t last_sent_value : 7; /**< The last value that was sent over MIDI. */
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
			
		bool has_changed : 1;
		
		uint16_t last_sent_value : 14; /**< The last sent value */
		uint8_t midi_message_type : 2;
	} knob_t;

	typedef struct
	{
		knob_t knobs[NUM_KNOBS];
		button_t buttons[NUM_BUTTONS];
		global_settings_t global_settings;
		mode_settings_t mode_settings;
		uint8_t selected_state : 4; //< The selected mode index (user selected, not active yet)
		uint8_t machine_state : 4; //< The currently active state
		int8_t template_index; //< The currently active template for manual mode
		int8_t selected_template_index; //< The selected template for manual mode
		uint8_t state;
		int8_t live_channel;
		uint16_t timer;
		bool ableton_active; //< Indicates whether Ableton is active and can be used/selected
		uint8_t ableton_color_indexes[NUM_LEDS];
	} kntrl9_t;

#endif