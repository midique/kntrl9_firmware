/*
The main C file for the KNTRL9 MIDI Controller

IMPORTANT TO THE READER:

This file is due for refactoring. This is not being done because there currently is a feature stop before the first release. 

Some parts might seem out of place here and there but this will be taken care of in the next release. For instance, some parts are MIDI related and should move
to the MIDI.h/MIDI.c files etc. 

*/

#include "Main.h"
#include "HAL/HAL.h"
#include "Settings/Settings.h"

/* Indicates that the device is going to shutdown */
bool shutdown = false;

/* Indicates a possible MIDI bank change */
bool possible_bank_change = false;

/* The MIDI bank number to change to if possible_bank_change == true */
uint8_t bank_change = 0;

/* The LUFA MIDI device */
USB_ClassInfo_MIDI_Device_t KNTRL9_MIDI_Interface =	{
	.Config =
	{
		.StreamingInterfaceNumber = INTERFACE_ID_AudioStream,
		.DataINEndpoint           =
		{
			.Address          = MIDI_STREAM_IN_EPADDR,
			.Size             = MIDI_STREAM_EPSIZE,
			.Banks            = 1,
		},
		.DataOUTEndpoint          =
		{
			.Address          = MIDI_STREAM_OUT_EPADDR,
			.Size             = MIDI_STREAM_EPSIZE,
			.Banks            = 1,
		},
	},
};

/* The Ableton live template sysex message */
uint8_t LIVE_TEMPLATE_SYSEX[8] = 
{	
	0xF0,
	SYSEX_MANUFACTURER_ID_0, /*< Manufacturer ID */
	SYSEX_MANUFACTURER_ID_1, /*< Manufacturer ID */
	SYSEX_MANUFACTURER_ID_2, /*< Manufacturer ID */
	SYSEX_PRODUCT_ID, /*< Model number */
	0x66, /*< Live template */
	0x00, /*< Live MIDI CC Channel (still undetermined) */
	0xF7
};
	
/*
SYSEX IDENTITY REQUEST
0xF0  SysEx
0x7E  Non-real time
0x7F  The SysEx channel. Could be from 0x00 to 0x7F.
		Here we set it to "disregard channel".
0x06  Sub-ID -- General Information
0x01  Sub-ID2 -- Identity Request
0xF7  End of SysEx
*/
uint8_t SYSEX_IDENTITY_REQUEST[6] = 
{
	0xF0, /*< Start Sysex */
	0x7E, /*< Non real-time */
	0x00, /*< Sysex Channel */
	0x06, /*< General Information */
	0x01, /*< Identity request */
	0xF7  /*< Start Sysex */
};
	
/*
SYSEX IDENTITY RESPONSE
0xF0  SysEx
0x7E  Non-real time
0x7F  The SysEx channel. Could be from 0x00 to 0x7F. Here we set it to "disregard channel".
0x06  Sub-ID -- General Information
0x02  Sub-ID2 -- Identity Reply
0xID  Manufacturer's ID
0xf1  The f1 and f2 bytes make up the family code. Each
0xf2  manufacturer assigns different family codes to his products.
0xp1  The p1 and p2 bytes make up the model number. Each
0xp2  manufacturer assigns different model numbers to his products.
0xv1  The v1, v2, v3 and v4 bytes make up the version number.
0xv2
0xv3
0xv4
0xF7  End of SysEx
*/	
uint8_t SYSEX_IDENTITY_RESPONSE[16] = 
{
	0xF0, /*< Start Sysex */
	0x7E, /*< Non real-time */
	0x00, /*< Sysex Channel */
	0x06, /*< General Information */
	0x02, /*< Identity reply */
	SYSEX_MANUFACTURER_ID_0, /*< Manufacturer ID */
	SYSEX_MANUFACTURER_ID_1, /*< Manufacturer ID */
	SYSEX_MANUFACTURER_ID_2, /*< Manufacturer ID */
	SYSEX_PRODUCT_ID, /*< Model number */
	0x00, /*< Model number */
	0x00, /*< Model number */
	FIRMWARE_VERSION_MAJOR, /*< Version number major */
	FIRMWARE_VERSION_MINOR, /*< Version number minor */
	0x00, /*< Version number (v3: ignored) */
	0x00, /*< Version number (v4: ignored) */
	0xF7
};

/* The goodbye message to indicate that the host DAW is ending the Ableton session (but might still continue as a  */
uint8_t SYSEX_GOODBYE_MESSAGE[13] = {240, SYSEX_MANUFACTURER_ID_0, SYSEX_MANUFACTURER_ID_1, SYSEX_MANUFACTURER_ID_2, SYSEX_PRODUCT_ID,  'G', 'O', 'O', 'D', 'B', 'Y', 'E', 247};
	
uint8_t sysex_message_length = 0;

// Keeps track if the LED introduction was played
bool introduction_played = false;

uint8_t enabled_modes = STATE_MANUAL;

uint8_t blinkCounter = 0;

// Keeps track of the USB task
uint8_t usbCounter = 0;

uint8_t lastCommand = 0;

// The function pointer types for the three handlers 
void (*ccHandler)(kntrl9_t*, uint8_t, uint8_t, uint8_t, uint8_t);
void (*sysexHandler)(kntrl9_t *, uint8_t*);
void (*timerHandler)(kntrl9_t *);

/* The kntrl9 struct with all important information about the current session. */
kntrl9_t kntrl9;

/*
Timer0 will go off every 16ms
*/
ISR(TIMER0_OVF_vect)
{
	if (!shutdown)
	{
		// Call these every 16ms
		MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
		USB_USBTask();
	
		Button_Update_States(kntrl9.buttons);
		
		if (timerHandler != NULL) timerHandler(&kntrl9);
	}
}

/* This function reads all buttons and checks their state
	ptrKntrl9: the pointer to the kntrl9 struct 
	OnButtonPress: pointer to the function to handle button press
	OnButtonRelease: pointer to the function to handle button release
*/
void CheckButtons(kntrl9_t *ptrKntrl9, void (*OnButtonPress)(kntrl9_t *, button_t*), void (*OnButtonRelease)(kntrl9_t *, button_t*))
{
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		if(ptrKntrl9->buttons[i].event_flag)
		{
			// A change in button state was detected
			
			if(ptrKntrl9->buttons[i].current_state == BUTTON_STATE_PRESSED)
			{
				// The new state is pressed
				ptrKntrl9->buttons[i].last_state = BUTTON_STATE_PRESSED;
				
				if(ptrKntrl9->buttons[i].type == SHIFT_BUTTON_INDEX)
				{
					// Shift was just pressed. enable selecting_mode mode.
					ptrKntrl9->machine_state = STATE_SELECTION_INIT;
				}
				else
				{
					OnButtonPress(ptrKntrl9, &(ptrKntrl9->buttons[i]));
				}
			}
			else if(ptrKntrl9->buttons[i].current_state == BUTTON_STATE_RELEASED)
			{
				ptrKntrl9->buttons[i].last_state = BUTTON_STATE_RELEASED;
				OnButtonRelease(ptrKntrl9, &(ptrKntrl9->buttons[i]));
			}
			
			ptrKntrl9->buttons[i].event_flag = false;
		}
	}
}

/* Resets the device into DFU mode */
void StartDFUMode()
{
	LedManager_Blink(16, 16, 16, 2, 50);

	shutdown = true;
	
	GlobalInterruptDisable();
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	USB_Disable();
	
	HAL_PrepareDFUMode();

	LedManager_Blink(16, 16, 16, 2, 50);
	
	// Set 1st LED to green to indicate DFU mode
	LedManager_Set_Color(0, 0, 0, 128, 0, true);

	HAL_StartDFUMode();
}

/* Check all faders and knobs
	ptrKntrl9: pointer to the kntrl9 struct
	callback: The callback to call when a knob is changed
 */
void CheckFaderMovement(kntrl9_t *ptrKntrl9, void (*callback)(kntrl9_t *, knob_t *, uint16_t))
{
	Knobs_ReadValues(ptrKntrl9, callback);
}

/*
Handles sysex commands. Handles mode-agnostic sysex commands first, then (also) calls the current mode's handle_sysex method.
TODO Should move elsewhere.
*/
void Handle_Sysex(kntrl9_t *ptrKntrl9, uint8_t *ptrBuffer, uint32_t sysex_message_length)
{
	// Received Identity request
	if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
	{
		MIDI_SendIdentityResponse();
		return;
	}
	
	if (ptrBuffer[1] != SYSEX_MANUFACTURER_ID_0 || ptrBuffer[2] != SYSEX_MANUFACTURER_ID_1 || ptrBuffer[3] != SYSEX_MANUFACTURER_ID_2 || ptrBuffer[4] != SYSEX_PRODUCT_ID) return;
	
	// *** LIVE_TEMPLATE
	// Received the Ableton template with the channel
	if(memcmp(ptrBuffer, LIVE_TEMPLATE_SYSEX, 6) == 0)
	{
		// Update the channel in the sysex to send back
		LIVE_TEMPLATE_SYSEX[6] = (uint8_t)LIVE_CHANNEL;

		// Send template back for script to initialize
		uint8_t error = MIDI_SendSysex(LIVE_TEMPLATE_SYSEX, 8);
			
		if(error != ENDPOINT_RWSTREAM_NoError)
		{
			LedManager_Set_Color(0, 0, 255, 0, 0, false);
		}
		else
		{
			// This mode initializes Ableton by handling the live template
			ptrKntrl9->machine_state = STATE_ABLETON_INIT;
		}
		
		return;
	}
	
	uint8_t command = ptrBuffer[5];
	uint8_t data_offset = 6;
	
	switch(command)
	{
		case 0x20:
			// Set single channel color
			// <0xF0 | virtcable> <0x20 | column> <red> <green> <blue>
			// Example: Set 1 to green a bit: F0 21 00 22 00 F7
			// The channel will later be used to set the color of a certain bank only. It is ignored for now.
			LedManager_Set_Color(0, ptrBuffer[data_offset] & 0x0F, ptrBuffer[data_offset + 1] * 2, ptrBuffer[data_offset + 2] * 2, ptrBuffer[data_offset + 3] * 2, false);
			break;
		case 0x21:
			// Set all led colors by index based on Ableton's color scheme
			for(uint8_t i = 0; i < NUM_LEDS; i++)
			{
				LedManager_Set_AbletonColorIndex(0, i, ptrBuffer[data_offset + i], false);
				
				// Save this data in memory for later (when the user switches mode/state)
				ptrKntrl9->ableton_color_indexes[i] = ptrBuffer[data_offset + i];
			}
			break;
		case 0x22:
			// Set all led colors by index based on the default color scheme
			for(uint8_t i = 0; i < NUM_LEDS; i++)
			{
				LedManager_Set_ColorIndex(0, i, ptrBuffer[data_offset + i], false);
			}
			break;
		case 0x23:
			// Reset LEDs
			LedManager_ResetAll(0);
			break;
		case 0x24:
			{
				// Set all LEDs
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
					LedManager_Set_Color(0, i, ptrBuffer[i * 3 + data_offset] * 2, ptrBuffer[i * 3 + data_offset + 1] * 2, ptrBuffer[i * 3 + data_offset + 2] * 2, false);
				}
			}
			break;
		case 0x50:
		case 0x51:
		case 0x52:
		case 0x53:
		case 0x54:
			{
				// Update template
				// <0xF0 | virtcable> <manufacturer code> * 3 <0x50 | bank/template/mode> <led color code> * 9 (<cc channel> <cc id> <val1> <val2> <knob type> * 36) <0xF7>
				// led color codes: see readme
				// knob types: 
				// 0 disabled
				// 1 CC
				// 2 CC 14 bit
				// 3 NRPN
				// Example to test: F0 40 27 0 7f 7f 28 7F 0 7F 29 120 120 120 30 7F 7F 7F 31 7F 7F 7F 32 7F 7F 7F 33 7F 7F 7F 34 7F 7F 7F 35 7F 7F 7F 0 1 1 0 3 1 2 0 6 1 3 0 9 1 4 0 12 1 5 0 15 1 6 0 18 1 7 0 21 1 8 0 24 1 9 0 1 1 10 0 4 1 11 0 7 1 12 0 10 1 13 0 13 1 14 0 16 1 15 0 19 1 16 0 22 1 17 0 25 1 18 0 2 1 18 0 5 1 18 0 8 1 18 0 11 1 18 0 14 1 18 0 17 1 18 0 20 1 18 0 23 1 18 0 26 1 19 0 F7
				uint8_t template_index = (command & 0x0F) % NUM_TEMPLATES;
			
				Mode_Set_Template(ptrKntrl9, template_index);
			
				// Get the current mode_settings using the channel as mode index
				mode_settings_t ms = Settings_GetModeSettings(template_index);
			
				// Read data from the MIDI SYSEX command
				// The order should always be the same. The first NUM_LEDS chunks (of 3 bytes each) are for the LEDs
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					// Double each color value (MIDI values are 7 bits, LedManager_Set_Color accepts an 8 bit value)
					// Save into the mode settings
					ms.led_color_index[i] = ptrBuffer[i + data_offset];
				
					// Uncomment this to directly show the new color, not recommended but useful for testing.
					LedManager_Set_ColorIndex(0, i, ms.led_color_index[i], false);
				}
			
				data_offset += NUM_LEDS;

				for(uint8_t i = 0; i < NUM_KNOBS; i++)
				{
					// knob settings are formed using 6 bytes:
					ms.knob_settings[i].val1 = ptrBuffer[data_offset + (i * 6)];
					ms.knob_settings[i].val2 = ptrBuffer[data_offset + (i * 6) + 1];
					ms.knob_settings[i].valMin = ptrBuffer[data_offset + (i * 6) + 2];
					ms.knob_settings[i].valMax = ptrBuffer[data_offset + (i * 6) + 3];
					ms.knob_settings[i].channel = ptrBuffer[data_offset + (i * 6) + 4];
					
					// Type is saved differently (to save EEPROM memory).
					uint8_t message_type = ptrBuffer[data_offset + (i * 6) + 5];
					Settings_SetKnobType(&ms, i, message_type);
				}

				// Write to EEPROM at location
				Settings_Save_Mode_Settings(template_index, ms);

				// Load the new template by resetting the mode
				if(ptrKntrl9->machine_state == STATE_ABLETON) ptrKntrl9->machine_state = STATE_ABLETON_INIT;
				if(ptrKntrl9->machine_state == STATE_MANUAL) ptrKntrl9->machine_state = STATE_MANUAL_INIT;

				// Blink to indicate that she settings have been saved successfully
				LedManager_Blink(127, 127, 127, 2, 100);
			}
			break;
		case 0x60:
			// DFU boot mode
			// TODO CONFIRM
			StartDFUMode();
			break;
		case 0x70:
			// Send firmware version
			MIDI_DumpFirmwareVersion(FIRMWARE_VERSION_MAJOR, FIRMWARE_VERSION_MINOR);
			break;
		case 0x71:
			// Dump all settings
			// Dump most significant bits first
			MIDI_DumpSettings(SETTINGS_READ_MODE_MSB);
			// Dump least significant bit
			MIDI_DumpSettings(SETTINGS_READ_MODE_LSB);
			break;
		case 0x72:
			// Goodbye
			kntrl9.machine_state = STATE_ABLETON_EXIT;
			break;
		////case 0x73:
			////// Dump mode settings
			////uint8_t template_index = (command & 0x0F) % NUM_TEMPLATES;
			////
			////uint16_t size = sizeof(mode_settings_t);
			////uint8_t *ptrModeSettings = &eevars.settings.mode_settings[template_index];
////
			////// Dump most significant bits first
			////MIDI_DumpEEPRomObject(SETTINGS_READ_MODE_MSB, ptrModeSettings, size);
			////// Dump least significant bit
			////MIDI_DumpEEPRomObject(SETTINGS_READ_MODE_LSB, ptrModeSettings, size);
			////break;
		default:
			// Received an identity request from Ableton. This means we should send a response and start Ableton mode
			if (sysexHandler != NULL)
			{
				sysexHandler(ptrKntrl9, sysex_buffer);
			}
			break;
	}
	
	sysex_message_length = 0;
}

/* Method to handle CC messages from the host
	ptrKntrl9: Pointer to the kntrl9 struct
	ev: the event byte
	data1: first CC data byte
	data2: second CC data byte
	data3: third CC data byte
*/
void Handle_CC(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	//MSB Control Change 0, value 0
	//LSB Control Change 32, value 0
	if (possible_bank_change)
	{
		if (data1 == 0xB0 && data2 == 0x20 && data3 == 0)
		{
			if (bank_change == 5)
			{
				ptrKntrl9->machine_state = STATE_ABLETON_RECONNECT;
			}
			else
			{
				ptrKntrl9->selected_template_index = bank_change;
				ptrKntrl9->template_index = bank_change;
				ptrKntrl9->machine_state = STATE_MANUAL_INIT;
			}
		}
		else
		{
			ccHandler(ptrKntrl9, ev, 0xB0, 0, 0);
			ccHandler(ptrKntrl9, ev, data1, data2, data3);
		}
		
		possible_bank_change = false;
	}
	else if (data1 == 0xB0 && data2 == 0 && data3 <= 5)
	{
		possible_bank_change = true;
		bank_change = data3;
	}
	else if (ccHandler != NULL)
	{
		ccHandler(ptrKntrl9, ev, data1, data2, data3);
	}
}

/* Run the normal program, acting as a midi controller, using a state machine. */
void RunNormally(kntrl9_t *ptrKntrl9)
{
	// Using state machine
	switch (ptrKntrl9->machine_state)
	{
		case STATE_MANUAL_INIT:
			mode_manual_init(ptrKntrl9);
			
			if(!introduction_played)
			{
				Leds_FadeToSettingColors(30, 1, &(kntrl9.mode_settings));
				introduction_played = true;
			}
			else
			{
				Leds_DisplaySettings(&(kntrl9.mode_settings));
			}
			
			// Apply the settings for this mode to the knobs
			Knobs_Apply_Settings(ptrKntrl9);
		
			// Apply the settings for this mode to the buttons
			Button_Apply_Settings(ptrKntrl9->buttons, ptrKntrl9->mode_settings);
			
			timerHandler = NULL;
			ccHandler = mode_manual_handle_cc;
			sysexHandler = mode_manual_handle_sysex;
			
			ptrKntrl9->machine_state = STATE_MANUAL;
			break;
			
		case STATE_ABLETON_RECONNECT:
			// Reconnect to existing Ableton session
			
			// Retrieve LED colors from memory
			for(uint8_t i = 0; i < NUM_LEDS; i++)
			{
				LedManager_Set_AbletonColorIndex(0, i, ptrKntrl9->ableton_color_indexes[i], false);
			}
			
			// TODO: In case something changed in Ableton, get the LED values from there as well?
			ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings(LIVE_CHANNEL);
			Button_Apply_Settings(ptrKntrl9->buttons, kntrl9.mode_settings);
			
			timerHandler = NULL;
			ccHandler = mode_ableton_handle_cc;
			sysexHandler = mode_ableton_handle_sysex;
			ptrKntrl9->ableton_active = true;
			ptrKntrl9->selected_template_index = 5;
			ptrKntrl9->machine_state = STATE_ABLETON;
			break;
		case STATE_ABLETON_INIT:
			// Set a timer handler for timeout
			mode_ableton_init(ptrKntrl9);
			timerHandler = NULL;
			ccHandler = mode_ableton_handle_cc;
			sysexHandler = mode_ableton_handle_sysex;
			ptrKntrl9->selected_template_index = 5;
			ptrKntrl9->ableton_active = true;
			ptrKntrl9->machine_state = STATE_ABLETON;
			break;
		case STATE_ABLETON_EXIT:
			// Remove Ableton state
			ptrKntrl9->selected_template_index = Settings_GetLastKnownModeIndex();
			ptrKntrl9->template_index = ptrKntrl9->selected_template_index;
			ptrKntrl9->ableton_active = false;
			ptrKntrl9->machine_state = STATE_MANUAL_INIT;
			break;
		case STATE_SELECTION_INIT:
			mode_modeselection_init(ptrKntrl9);
			
			timerHandler = NULL;
			ccHandler = mode_modeselection_handle_cc;
			sysexHandler = mode_modeselection_handle_sysex;
			
			ptrKntrl9->machine_state = STATE_SELECTION;
			break;
		case STATE_MANUAL:
			CheckFaderMovement(ptrKntrl9, mode_manual_handle_knob);
			CheckButtons(ptrKntrl9, mode_manual_handle_button_press, mode_manual_handle_button_release);
			break;
		case STATE_ABLETON:
			CheckFaderMovement(ptrKntrl9, mode_ableton_handle_knob);
			CheckButtons(ptrKntrl9, mode_ableton_handle_button_press, mode_ableton_handle_button_release);
			break;
		case STATE_SELECTION:
			CheckFaderMovement(ptrKntrl9, mode_modeselection_handle_knob);
			CheckButtons(ptrKntrl9, mode_modeselection_button_press, mode_modeselection_button_release);
			break;
	}
	
	MIDI_HandleMIDI(ptrKntrl9, Handle_CC, Handle_Sysex);
}

/** Event handler for the library USB Connection event. */
void EVENT_USB_Device_Connect(void)
{
}

/** Event handler for the library USB Disconnection event. */
void EVENT_USB_Device_Disconnect(void)
{
}

/** Event handler for the library USB Configuration Changed event. */
void EVENT_USB_Device_ConfigurationChanged(void)
{
	bool ConfigSuccess = true;

	ConfigSuccess &= MIDI_Device_ConfigureEndpoints(&KNTRL9_MIDI_Interface);
}

/** Event handler for the library USB Control Request reception event. */
void EVENT_USB_Device_ControlRequest(void)
{
	MIDI_Device_ProcessControlRequest(&KNTRL9_MIDI_Interface);
}

/*
Main program entry point. This routine contains the overall program flow, including initial
setup of all components and the main program loop.
*/
int main(void)
{
	GlobalInterruptDisable();

	// Setup ATMEGA hardware settings, like watchdog, I/O etc.
	HAL_Init();
	
	USB_Init();
	
	// Initializes the push buttons
	Button_Init(kntrl9.buttons);

	// Loads the settings from the EEPROM. If the argument is true, will first overwrite the settings with the factory defaults.
	Settings_Init(Button_All_Buttons_Down(kntrl9.buttons));
	
	// Initializes the LED library
	Leds_Init(kntrl9.global_settings.brightness);
	
	// Initializes the MIDI library
	MIDI_Init();
	
	// For now, this actually just sets the current state to BOOTING.
	State_Init();
	
	timerHandler = NULL;
	ccHandler = NULL;
	sysexHandler = NULL;
	
	kntrl9.machine_state = STATE_MANUAL_INIT;
	kntrl9.selected_state = STATE_MANUAL_INIT;
	//kntrl9.live_channel = -1; /*< Live channel not known yet. */

	GlobalInterruptEnable();
	
	for (;;)
	{
		// Uncomment to test the push buttons
		//Button_Test();

		kntrl9.global_settings = Settings_GetGlobalSettings();
		kntrl9.mode_settings = Settings_GetModeSettings(kntrl9.machine_state);
		kntrl9.state = STATE_NORMAL;

		// Plays the intro to indicate that the device was turned on or reset.
		Leds_PlayIntro(20, 1);
		
		// Initializes the tracks (will set the correct MIDI CC channels etc.)
		Knobs_Init(&kntrl9);
		
		while(!shutdown)
		{
			RunNormally(&kntrl9);
		}
		
		if (shutdown) break;
	}
}