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

#include "MIDI.h"


bool sent = false;
uint8_t lastCommand = 0;

channel_t channels[NUM_CHANNELS];

/** LUFA MIDI Class driver interface configuration and state information. This structure is
 *  passed to all MIDI Class driver functions, so that multiple instances of the same class
 *  within a device can be differentiated from one another.
 */
USB_ClassInfo_MIDI_Device_t KNTRL9_MIDI_Interface =
	{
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


ISR(TIMER0_OVF_vect)
{
	sent = false;
}

/** Main program entry point. This routine contains the overall program flow, including initial
 *  setup of all components and the main program loop.
 */
int main(void)
{
	SetupChannels(channels);
	SetupHardware();

	GlobalInterruptEnable();

	for (;;)
	{
		CheckFaderMovement();

		/*MIDI_EventPacket_t ReceivedMIDIEvent;
		while (MIDI_Device_ReceiveEventPacket(&KNTRL9_MIDI_Interface, &ReceivedMIDIEvent))
		{
			if ((ReceivedMIDIEvent.Event == MIDI_EVENT(0, MIDI_COMMAND_NOTE_ON)) && (ReceivedMIDIEvent.Data3 > 0))
			LEDs_SetAllLEDs(ReceivedMIDIEvent.Data2 > 64 ? LEDS_LED1 : LEDS_LED2);
			else
			LEDs_SetAllLEDs(LEDS_NO_LEDS);
		}*/

		MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
		USB_USBTask();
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
	
	/* Timer clock = I/O clock / 1024 */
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
		HandleKnob(&channels[i].fader, i);
		HandleKnob(&channels[i].top, i);
		HandleKnob(&channels[i].bottom, i);
	}
}

void HandleKnob(knob_t *ptrKnob, uint8_t index)
{
	// Read the value at the analog input
	uint16_t val = GetValue(ptrKnob, 127.0);
		
	if(channels[index].fader.has_changed)
	{
		SendCC(val, index);
		channels[index].fader.has_changed = false;
	}
}

void SendCC(uint16_t val, uint8_t channel)
{
	MIDI_EventPacket_t MIDIEvent =  {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE,
		channel,
		val > 127 ? 127 : val,
	};

	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent);
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
}

uint8_t GetAverageValue(uint8_t measurements)
{
	uint16_t result = 0;
	
	for(uint8_t i = 0; i < measurements; i++)
	{
		result += knob_read() * 128.0 / 1024.0;
	}
	
	return result / (double) measurements;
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

