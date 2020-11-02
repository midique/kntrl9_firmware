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

#include "KNTRL9.h"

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

uint8_t enabled_modes = MODE_CALIBRATE | MODE_MANUAL | MODE_TEST;
uint8_t current_mode_index = 0;

uint8_t blinkCounter = 0;

// Keeps track of the USB task
uint8_t usbCounter = 0;

uint8_t	mode_index = 0;

uint8_t lastCommand = 0;

#define PRINTDEBUGSHIZZLE false

global_settings_t global_settings;
mode_settings_t mode_settings;

button_t buttons[NUM_BUTTONS];

// Timer0 will go off every 16ms
ISR(TIMER0_OVF_vect)
{
	sent = false;
		
	// Call these every 16ms
	MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
	USB_USBTask();
	
	blink = !blink;
	
	Leds_Handle(16);
	
	Button_Update_States(buttons);
}

/** Main program entry point. This routine contains the overall program flow, including initial
*  setup of all components and the main program loop.
*/
int main(void)
{	
	// Setup ATMEGA hardware settings, like watchdog etc.
	SetupHardware();
	
	// Initializes the LED library
	Leds_Init();
	
	// Initializes the MIDI library
	MIDI_Init();
	
	// For now, this actually just sets the current state to BOOTING. 
	State_Init();

	// Initializes the push buttons
	Button_Init(buttons);
	
	GlobalInterruptEnable();

	for(;;)
	{
		Leds_PlayIntro();
		LogMessage("Loop beginning...");
		// Plays the intro to indicate that the device was turned on or reset.
		
		LogMessage("Loading settings...");
		// Update variables with values from EEPROM
		mode_settings = Settings_GetModeSettings(current_mode_index);
		global_settings = Settings_GetGlobalSettings();

		// TODO : Should this go to Mode_Init?? Or only load global settings and separately mode_settings.
		//Settings_Load(&mode_settings, &global_settings, current_mode_index);
		
		state = STATE_NORMAL;

		LogMessage("Mode_Init...");

		// Switches to given mode, which will load all functions for that given load. 
		Mode_Init(current_mode_index);
		
		LogMessage("Tracks init...");
		Track_Init(&tracks, mode_settings);
		LogMessage("Tracks initialized...");
		
		while(!reset)
		{
			switch(state)
			{
				case STATE_BOOTING:
					CheckButtonsDown();
					break;
				case STATE_NORMAL:
					RunNormally();
					break;
				case STATE_ENTER_CALIBRATION:
					EnterCalibration();
					break;
				case STATE_CALIBRATION:
					Calibrate();
					break;
			}
		}
		
		#if ENABLE_DEBUG_LIGHTS
		LedManager_Blink_Async(0, 0, 127, 2, 500);
		#endif
		
		reset = false;
	}
}

void CheckButtonsDown()
{
	if(buttons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED && buttons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED)
	{
		state = STATE_ENTER_CALIBRATION;
	}
	else
	{
		state = STATE_NORMAL;
	}
}

void EnterCalibration()
{
	// Check buttons until released.
	CheckButtons();
}

void Calibrate()
{
	HandleMIDI();

	//CalibrateLeds(tracks, &color_ratio);
	
	if(buttons[SHIFT_BUTTON_INDEX].event_flag)
	{
		buttons[SHIFT_BUTTON_INDEX].event_flag = false;
		//EEPROM_UpdateColorRatio(&color_ratio);
		state = STATE_NORMAL;
		reset = true;
	}

	// Keep-alive blink
	//LedBlink();
}

void RunNormally()
{
	CheckFaderMovement();
	CheckButtons();
	HandleMIDI();
}

void HandleButtonRelease(button_t button)
{
	switch(state)
	{
		case STATE_ENTER_CALIBRATION:
			if(buttons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_RELEASED && buttons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_RELEASED)
			{
				state = STATE_CALIBRATION;
			}
			break;
		case STATE_NORMAL:
			Mode_Handle_Button_Release(button);
			break;
	}
}

void HandleButtonPress(button_t button)
{
	switch(state)
	{
		case STATE_BOOTING:
			if(buttons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED && buttons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED)
			{
				state = STATE_ENTER_CALIBRATION;
			}
			else
			{
				LedManager_Blink_Async(255, 255, 255, 1, 200);
		
				state = STATE_NORMAL;
			}
			break;
		case STATE_NORMAL:
			Mode_Handle_Button_Press(button);
			break;
	}
}

void CheckButtons()
{
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		if(buttons[i].event_flag)
		{
			if(buttons[i].current_state == BUTTON_STATE_PRESSED)
			{
				buttons[i].last_state = BUTTON_STATE_PRESSED;
				HandleButtonPress(buttons[i]);
			}
			else if(buttons[i].current_state == BUTTON_STATE_RELEASED)
			{
				buttons[i].last_state = BUTTON_STATE_RELEASED;
				HandleButtonRelease(buttons[i]);
			}
			
			buttons[i].event_flag = false;
		}
	}
}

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

/** Configures the board hardware and chip peripherals for the demo's functionality. */
void SetupHardware(void)
{
	/* Disable watchdog if enabled by bootloader/fuses */
	MCUSR &= ~(1 << WDRF);
	wdt_disable();

	/* Disable clock division */
	clock_prescale_set(clock_div_1);
	
	/* Timer 0 clock = I/O clock / 1024 = 0,064 milliseconds */
	TCCR0B = (1<<CS02)|(1<<CS00);
	
	/* Clear overflow flag */
	TIFR0 = 1<<TOV0;
	
	/* Enable Overflow Interrupt */
	TIMSK0 = 1<<TOIE0;
	
	Knobs_Init();
	USB_Init();
}

/** Checks for changes in the position of the board joystick, sending MIDI events to the host upon each change. */
void CheckFaderMovement(void)
{
	for (uint8_t i = 0; i < NUM_TRACKS; i++)
	{
		HandleKnob(&tracks[i].knobs[0], i, buttons[2]);
		HandleKnob(&tracks[i].knobs[1], i, buttons[2]);
		HandleKnob(&tracks[i].knobs[2], i, buttons[2]);
	}
}

void HandleKnob(knob_t *ptrKnob, uint8_t index, button_t shiftButton)
{
	// Read the value at the analog input with a max of MAX_CC_VALUE (since we have a 10 bit ADC)
	uint16_t val = GetKnobValue(ptrKnob, 1024);
	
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
