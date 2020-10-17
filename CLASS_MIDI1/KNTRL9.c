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


color_ratio_t color_ratio = { .red = 1.0, .green = 1.0, .blue = 1.0 };
color_ratio_t default_color_ratio = { .red=1.0, .green=1.0, .blue=1.0 };
color_ratio_t color_ratio_eeprom =
{
	.red = 1.0,
	.green = 1.0,
	.blue = 1.0
};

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
uint8_t current_mode = MODE_INITIAL;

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
	SetupHardware();
	
	Leds_Init();

	MIDI_Init();

	State_Init();

	GlobalInterruptEnable();

	for(;;)
	{
		Leds_PlayIntro();
		
		// Initialize variables from memory
		Settings_Update(&mode_settings, &global_settings);
		
		Channels_Init(channels, &mode_settings);
		
		Mode_Init(global_settings.mode);	
		
		Button_Init(buttons);

		if(Button_All_Buttons_Down(buttons))
		{
			CreateDefaultSettings();
			Leds_Blink_All_Start(128, 0, 128, 3, 100);
		}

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

	CalibrateLeds(channels, &color_ratio);
	
	if(buttons[SHIFT_BUTTON_INDEX].event_flag)
	{
		buttons[SHIFT_BUTTON_INDEX].event_flag = false;
		EEPROM_UpdateColorRatio(&color_ratio);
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
#if ENABLE_DEBUG_LIGHTS	
	Leds_Blink_All_Start(128, 128, 0, 1, 400);
#endif

	switch(state)
	{
		case STATE_ENTER_CALIBRATION:
			if(buttons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_RELEASED && buttons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_RELEASED)
			{
				state = STATE_CALIBRATION;
			}
			break;
		case STATE_NORMAL:
			Mode_Handle_Button_Release(button, Button_Shift_Is_Pressed(buttons));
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
				state = STATE_NORMAL;
			}
			break;
		case STATE_NORMAL:
			Mode_Handle_Button_Press(button, Button_Shift_Is_Pressed(buttons));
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

void LogMessage(char string[])
{
	if(PRINTDEBUGSHIZZLE)
	{
		for (int i = 0; string[i] != 0; i++)
		{
			SendFullByteInTwoCCMessages(CC_LOG_STRING, 0xB0, string[i]);
		}
		
		SendFullByteInTwoCCMessages(CC_LOG_STRING, 0xB0, '\n');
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
	for (uint8_t i = 0; i < NUM_CHANNELS; i++)
	{
		HandleKnob(&channels[i].knobs[0], i, buttons[2]);
		HandleKnob(&channels[i].knobs[1], i, buttons[2]);
		HandleKnob(&channels[i].knobs[2], i, buttons[2]);
	}
}

void HandleKnob(knob_t *ptrKnob, uint8_t index, button_t shiftButton)
{
	// Read the value at the analog input with a max of MAX_CC_VALUE
	uint16_t val = GetKnobValue(ptrKnob, MAX_CC_VALUE);
	
	if(ptrKnob->has_changed)
	{
		bool shift_pressed = shiftButton.current_state == BUTTON_STATE_PRESSED && ptrKnob->shift_midi_control_number >= 0;
		
		Mode_Handle_Knob(ptrKnob, shift_pressed, val);

		ptrKnob->has_changed = false;
	}
}

/**
Sends a sysex command over a virtual cable
virtual_cable: The virtual cable to use (0-7)
sysex: pointer to a sysex message array
length: length of the sysex message array
*/
uint8_t SendSysex(uint8_t virtual_cable, uint8_t *sysex, uint8_t length)
{
	uint8_t error = MIDI_Device_SendSysex(&KNTRL9_MIDI_Interface, sysex, length, NULL);
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	for (int i = 0; i < error; i++)
	{
		LedManager_Set_Color(0, i, 255, 0, 0, color_ratio, false);
	}
	
	LedManager_Set_Color(0, 7, 0, 0, 0, color_ratio, false);
	
	return error;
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

void SendFullByteInTwoCCMessages(uint8_t channel, uint8_t identifier, uint8_t theByte)
{
	if(PRINTDEBUGSHIZZLE)
	{
		SendCC(channel, identifier, (theByte & 0xF0) >> 4, true);
		SendCC(channel, identifier, (theByte & 0x0F), true);
	}
}

void LedBlink()
{
	if(blink)
	{
		LedManager_Set_Color(0, 7, 255, 255, 255, default_color_ratio, false);
	}
	else
	{
		LedManager_Set_Color(0, 7, 0, 0, 0, default_color_ratio, false);
	}
}
