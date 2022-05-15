/*
LUFA Library
Copyright (C) Dean Camera, 2017.

dean [at] fourwalledcubicle [dot] com
www.lufa-lib.org
*/

/*
Copyright 2017  Dean Camera (dean [at] fourwalledcubicle [dot] com)

Permission to use, copy, modify, distribute, and sell this
software and its documentation for any purpose is hereby granted
without fee, provided that the above copyright notice appear in
all copies and that both that the copyright notice and this
permission notice and warranty disclaimer appear in supporting
documentation, and that the name of the author not be used in
advertising or publicity pertaining to distribution of the
software without specific, written prior permission.

The author disclaims all warranties with regard to this
software, including all implied warranties of merchantability
and fitness.  In no event shall the author be liable for any
special, indirect or consequential damages or any damages
whatsoever resulting from loss of use, data or profits, whether
in an action of contract, negligence or other tortious action,
arising out of or in connection with the use or performance of
this software.
*/

/** \file
*
*  Main source file for the MIDI demo. This file contains the main tasks of
*  the demo and is responsible for the initial application hardware configuration.

*/

#include "Main.h"
#include "HAL/HAL.h"
#include "Settings/Settings.h"

bool sent = false;
bool blink = true;
bool reset = false;
bool shutdown = false;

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
0x7E  Non-Realtime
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
0x7E  Non-Realtime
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
	FIRMWARE_VERSION, /*< Version number */
	0x00, /*< Version number (v2: ignored) */
	0x00, /*< Version number (v3: ignored) */
	0x00, /*< Version number (v4: ignored) */
	0xF7
};
	
uint8_t SYSEX_GOODBYE_MESSAGE[13] = {240, SYSEX_MANUFACTURER_ID_0, SYSEX_MANUFACTURER_ID_1, SYSEX_MANUFACTURER_ID_2, SYSEX_PRODUCT_ID,  'G', 'O', 'O', 'D', 'B', 'Y', 'E', 247};
	
uint8_t sysex_message_length = 0;

bool introduction_played = false;

uint8_t enabled_modes = STATE_MANUAL;

uint8_t blinkCounter = 0;

// Keeps track of the USB task
uint8_t usbCounter = 0;

uint8_t lastCommand = 0;

void (*ccHandler)(kntrl9_t*, uint8_t, uint8_t, uint8_t, uint8_t);
void (*sysexHandler)(kntrl9_t *, uint8_t*);
void (*timerHandler)(kntrl9_t *);

#define PRINTDEBUGSHIZZLE false

kntrl9_t kntrl9;

//Timer0 will go off every 16ms
ISR(TIMER0_OVF_vect)
{
	if (!shutdown)
	{
		sent = false;
	
		// Call these every 16ms
		MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
		USB_USBTask();
	
		blink = !blink;
	
		Leds_Handle(16);
	
		Button_Update_States(kntrl9.buttons);
		
		if (timerHandler != NULL) timerHandler(&kntrl9);
	}
}

/** Main program entry point. This routine contains the overall program flow, including initial
*  setup of all components and the main program loop.
*/
int main(void)
{
	GlobalInterruptDisable();

	// Setup ATMEGA hardware settings, like watchdog, I/O etc.
	HAL_Init();
	
	USB_Init();
	
	// Initializes the LED library
	Leds_Init();
	
	// Initializes the MIDI library
	MIDI_Init();
	
	// For now, this actually just sets the current state to BOOTING.
	State_Init();
	
	// Loads the settings from the EEPROM. If the argument is true, will first overwrite the settings with the factory defaults.
	Settings_Init(Button_All_Buttons_Down(kntrl9.buttons));
	
	timerHandler = NULL;
	ccHandler = NULL;
	sysexHandler = NULL;
	
	kntrl9.machine_state = STATE_MANUAL_INIT;
	kntrl9.selected_state = STATE_MANUAL_INIT;
	kntrl9.live_channel = -1; /*< Live channel not known yet. */

	// Initializes the push buttons
	Button_Init(kntrl9.buttons);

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
		
		while(!reset && !shutdown)
		{
			RunNormally(&kntrl9);
		}
		
		// Reset might be set, reset it to false
		reset = false;
		
		if (shutdown) break;
	}
}

/*
Handles sysex commands. Handles mode-agnostic sysex commands first, then (also) calls the current mode's handle_sysex method.
TODO Should maybe move elsewhere.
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
		ptrKntrl9->live_channel = ptrBuffer[6];

		// Update the channel in the sysex to send back
		LIVE_TEMPLATE_SYSEX[6] = (uint8_t)ptrKntrl9->live_channel;

		// Send template back for script to initialize
		uint8_t error = MIDI_SendSysex(ptrKntrl9->live_channel, LIVE_TEMPLATE_SYSEX, 8);
			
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
					// knob settings are formed using 5 bytes: 
					ms.knob_settings[i].val1 = ptrBuffer[data_offset + (i * 5)];
					ms.knob_settings[i].val2 = ptrBuffer[data_offset + (i * 5) + 1];
					ms.knob_settings[i].val3 = ptrBuffer[data_offset + (i * 5) + 2];
					ms.knob_settings[i].val4 = ptrBuffer[data_offset + (i * 5) + 3];
				
					// Type is saved differently (to save EEPROM memory).
					uint8_t message_type = ptrBuffer[data_offset + (i * 5) + 4];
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
		case 0x72:
			// Goodbye
			kntrl9.machine_state = STATE_ABLETON_EXIT;
			break;
		case 0x71:
			// Dump info
			//settings_bytes = Settings_Dump(SETTINGS_READ_MODE_MSB);
			//settings_bytes = MIDI_CreateSysex()
			
			MIDI_DumpSettings(SETTINGS_READ_MODE_MSB);
			MIDI_DumpSettings(SETTINGS_READ_MODE_LSB);
			
			//settings_bytes = Settings_Dump(SETTINGS_READ_MODE_LSB, 0, sizeof(settings_t));
			//MIDI_SendSysex(0, settings_bytes, sizeof(settings_t));
			
			//// Cut into chunks of SYSEX_OUT_BUFFER_SIZE bytes each
			//for(uint32_t i = 0; i < sizeof(settings_t); i+=SYSEX_OUT_BUFFER_SIZE-6)
			//{
				//uint32_t bytesLeft = sizeof(settings_t) - i;
				//
				//if(bytesLeft > SYSEX_OUT_BUFFER_SIZE)
				//{
					//settings_bytes = Settings_Dump(SETTINGS_READ_MODE_MSB, i, SYSEX_OUT_BUFFER_SIZE);
					//MIDI_SendSysex(0, settings_bytes, SYSEX_OUT_BUFFER_SIZE);
					//settings_bytes = Settings_Dump(SETTINGS_READ_MODE_LSB, i, SYSEX_OUT_BUFFER_SIZE);
					//MIDI_SendSysex(0, settings_bytes, SYSEX_OUT_BUFFER_SIZE);
				//}
				//else
				//{
					// settings_bytes = Settings_Dump(SETTINGS_READ_MODE_MSB, i, bytesLeft);
					//settings_bytes = Settings_Dump(SETTINGS_READ_MODE_LSB, i, bytesLeft);
					//MIDI_SendSysex(0, settings_bytes, bytesLeft);
				//}
			//}

			//MIDI_SendSysex(0, (uint8_t*)Settings_Dump(SETTINGS_READ_MODE_LSB), sizeof(settings_t));
			//MIDI_SendIdentityResponse();
			
			//settings_lsb = Settings_GetSettings(SETTINGS_READ_MODE_LSB);			
			break;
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

void Handle_CC(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
	if (ccHandler != NULL)
	{
		ccHandler(ptrKntrl9, ev, data1, data2, data3);
	}
}

void RunNormally(kntrl9_t *ptrKntrl9)
{
	switch (ptrKntrl9->machine_state)
	{
		case STATE_MANUAL_INIT:
			mode_manual_init(ptrKntrl9);
			
			if(!introduction_played && false)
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
			
			ptrKntrl9->mode_settings = Settings_GetAbletonModeSettings(ptrKntrl9->live_channel);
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
			CheckButtons(ptrKntrl9, mode_modeselection_button_press, mode_modeselection_button_release);
			break;
	}
	
	MIDI_HandleMIDI(ptrKntrl9, Handle_CC, Handle_Sysex);
}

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

void StartDFUMode()
{
	LedManager_Blink(16, 16, 16, 2, 50);

	shutdown = true;
	
	cli();
	// disable watchdog, if enabled
	// disable all peripherals
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	USB_Disable();

	UDCON = 1;
	USBCON = (1<<FRZCLK);  // disable USB
	UCSR1B = 0;
	_delay_ms(5);
	EIMSK = 0; PCICR = 0; SPCR = 0; ACSR = 0; EECR = 0; ADCSRA = 0;
	TIMSK0 = 0; TIMSK1 = 0; TIMSK3 = 0; TIMSK4 = 0; UCSR1B = 0; TWCR = 0;
	DDRB = 0; DDRC = 0; DDRD = 0; DDRE = 0; DDRF = 0; TWCR = 0;
	PORTB = 0; PORTC = 0; PORTD = 0; PORTE = 0; PORTF = 0;
		
	
	LedManager_Blink(16, 16, 16, 2, 50);
	
	// Set 1st LED to red to indicate DFU mode
	LedManager_Set_Color(0, 0, 0, 128, 0, true);
	
	// Jump to DFU
	// 0x3F00 WORD = 0x7000 BYTE
	//asm volatile("jmp 0x7000");
	asm volatile("jmp 0x7000");
}

void CheckFaderMovement(kntrl9_t *ptrKntrl9, void (*callback)(kntrl9_t *, knob_t *, uint16_t))
{
	Knobs_ReadValues(ptrKntrl9, callback);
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

void LedBlink()
{
	if(blink)
	{
		LedManager_Set_Color(0, 7, 255, 255, 255, false);
	}
	else
	{
		LedManager_Set_Color(0, 7, 0, 0, 0, false);
	}
}
