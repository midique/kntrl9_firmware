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
#include "Settings/Settings.h"

bool sent = false;
bool blink = true;
bool reset = false;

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

uint8_t PREFIX_TEMPLATE_SYSEX[9] = {240, 14, 11, 11, 4, 17, 119, 8, 0xF7};
uint8_t SYSEX_IDENTITY_REQUEST[6] = {240, 126, 0, 6, 1, 247};
uint8_t SYSEX_IDENTITY_RESPONSE[10] = {240, 126, 0, 6, 2, 0xE, 0xB, 0xB, 0x4, 247};

uint8_t sysex_message_length = 0;

uint8_t enabled_modes = MODE_MANUAL | MODE_TEST;

uint8_t blinkCounter = 0;

// Keeps track of the USB task
uint8_t usbCounter = 0;

uint8_t lastCommand = 0;

#define PRINTDEBUGSHIZZLE false

kntrl9_t kntrl9;

//Timer0 will go off every 16ms
ISR(TIMER0_OVF_vect)
{
	sent = false;
	
	// Call these every 16ms
	MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
	USB_USBTask();
	
	blink = !blink;
	
	Leds_Handle(16);
	
	Button_Update_States(kntrl9.buttons);
}

/** Main program entry point. This routine contains the overall program flow, including initial
*  setup of all components and the main program loop.
*/
int main(void)
{
	// Setup ATMEGA hardware settings, like watchdog, I/O etc.
	HAL_Init();
	
	USB_Init();

	// Initializes the LED library
	Leds_Init();
	
	// Initializes the MIDI library
	MIDI_Init();
	
	// For now, this actually just sets the current state to BOOTING.
	State_Init();
	
	Settings_Init();
	
	kntrl9.active_mode_index = 0;
	kntrl9.selected_mode_index = 0;
	kntrl9.selecting_mode = false;

	// Initializes the push buttons
	Button_Init(kntrl9.buttons);

	GlobalInterruptEnable();
	
	for(;;)
	{
		// Uncomment to test the push buttons
		//Button_Test(buttons);
		
		// Plays the intro to indicate that the device was turned on or reset.
		Leds_PlayIntro();
		
		// Update variables with values from EEPROM
		kntrl9.mode_settings = Settings_GetModeSettings(2);
		kntrl9.global_settings = Settings_GetGlobalSettings();

		kntrl9.state = STATE_NORMAL;

		// Switches to current mode, which will load all functions for that mode.
		Mode_Init(&kntrl9);
		
		// Initializes the tracks (will set the correct MIDI CC channels etc.)
		Track_Init(&kntrl9);
		
		while(!reset)
		{
			RunNormally(&kntrl9);
		}
		
		// Obviously, reset was set, reset it to false
		reset = false;
	}
}

void RunNormally(kntrl9_t *ptrKntrl9)
{
	//CheckFaderMovement(ptrKntrl9);
	CheckButtons(ptrKntrl9);
	//HandleMIDI(ptrKntrl9);
}

void HandleButtonRelease(kntrl9_t *ptrKntrl9, button_t button)
{
	switch(ptrKntrl9->state)
	{
		case STATE_NORMAL:
		Mode_Handle_Button_Release(ptrKntrl9, button);
		break;
	}
}

void HandleButtonPress(kntrl9_t *ptrKntrl9, button_t button)
{
	switch(ptrKntrl9->state)
	{
		case STATE_NORMAL:
		Mode_Handle_Button_Press(ptrKntrl9, button);
		break;
	}
}

void CheckButtons(kntrl9_t *ptrKntrl9)
{
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		if(ptrKntrl9->buttons[i].event_flag)
		{
			if(ptrKntrl9->buttons[i].current_state == BUTTON_STATE_PRESSED)
			{
				ptrKntrl9->buttons[i].last_state = BUTTON_STATE_PRESSED;
				HandleButtonPress(ptrKntrl9, ptrKntrl9->buttons[i]);
			}
			else if(ptrKntrl9->buttons[i].current_state == BUTTON_STATE_RELEASED)
			{
				ptrKntrl9->buttons[i].last_state = BUTTON_STATE_RELEASED;
				HandleButtonRelease(ptrKntrl9, ptrKntrl9->buttons[i]);
			}
			
			ptrKntrl9->buttons[i].event_flag = false;
		}
	}
}


/** This method has a nasty bug that resets the whole device. Do not use unless you fix this. */
void LogMessage(char* string)
{
	if(PRINTDEBUGSHIZZLE)
	{
		int length = 0;
		for (int i = 1; string[i] != '\0'; i++)
		{
			// TODO there must be a better way but screw it
			length = i;
		}
		
		uint8_t message[2 + (length * 2) + 1];
		message[0] = 0xF0; //< SYSEX start
		message[1] = 0x78; //< Indicates a log message
		
		for (int i = 0; i <= length; i++)
		{
			// Split byte into two (LSB, MSB) to fit it into MIDI messages
			message[(i*2)+2] = (string[i] & 0xF0) >> 4;
			message[(i*2)+3] = (string[i] & 0x0F);
		}

		message[2 + (length * 2)] = 0xF7; //< SYSEX end
		
		SendSysex(0, message, sizeof(message)/sizeof(uint8_t));
	}
}

/** Checks for changes in the position of the board joystick, sending MIDI events to the host upon each change. */
void CheckFaderMovement(kntrl9_t *ptrKntrl9)
{
	for (uint8_t track_index = 0; track_index < NUM_TRACKS; track_index++)
	{
		HandleKnob(&(ptrKntrl9->tracks[track_index].knobs[0]), 0, track_index);
		HandleKnob(&(ptrKntrl9->tracks[track_index].knobs[1]), 1, track_index);
		HandleKnob(&(ptrKntrl9->tracks[track_index].knobs[2]), 2, track_index);
	}
}

void HandleKnob(knob_t *ptrKnob, uint8_t row_index, uint8_t track_index)
{
	// Read the value at the analog input with a max of MAX_CC_VALUE (since we have a 10 bit ADC)
	uint16_t val = GetKnobValue(ptrKnob, row_index, track_index, 1024);
	
	if(ptrKnob->has_changed)
	{
		Mode_Handle_Knob(ptrKnob, val);

		ptrKnob->has_changed = false;
	}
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
