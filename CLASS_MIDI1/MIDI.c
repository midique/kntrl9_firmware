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
#include "light_ws2812.h"
#include "functions.h"

struct cRGB led[NUM_LEDS];

bool sent = false;
uint8_t lastCommand = 0;

#define PRINTDEBUGSHIZZLE false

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

	for(uint8_t i = 0; i < 9; i++)
	{
		led[i].r = 0;
		led[i].g = 0;
		led[i].b = 0;
	}
	
	
	ws2812_setleds(led, 9);

	setChannelColor(0, 0, 0, 255, 0);

	for (;;)
	{
		CheckFaderMovement();

		uint8_t Bytes[SYSEX_BUFFER_SIZE];
		
		uint16_t BytesProcessed = 0;
		uint8_t errorCode = 0;
		
		// USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, uint8_t *Bytes, uint16_t bufferSize, uint8_t *errorCode, uint16_t *bBytesProcessed
		if (MIDI_ReceiveMIDIBytes(&KNTRL9_MIDI_Interface, Bytes, 3, &errorCode, &BytesProcessed))
		{
			LogMessage("Midi received");
			setChannelColor(0, 0, 0, 255, 0);
			
			if ((Bytes[0] & 0xF0) == 0xF0)
			{
				setChannelColor(0, 1, 0, 255, 0);
				LogMessage("Bytes processed:");
				SendCC(1, 1, BytesProcessed);
				
				for (int i = 0; i < BytesProcessed; i++)
				{
					SendFullByteInTwoCCMessages(CC_LOG_SYSEX, i, Bytes[i]);
				}
				
				HandleSysex(Bytes, BytesProcessed);
			}
			else
			{
				setChannelColor(0, 1, 255, 0, 0);
				/*LogMessage("Here all bytes:");

				for (int i = 0; i < SYSEX_BUFFER_SIZE; i++)
				{
				SendFullByteInTwoCCMessages(0x00, Bytes[i]);
				}*/
			}
		}
		else if(errorCode > 0)
		{
			LogMessage("Received error Code");
			SendFullByteInTwoCCMessages(CC_LOG_OTHER, 0xEE, errorCode);
			
			LogMessage("Bytes processed:");
			SendCC(1, 1, BytesProcessed);
			for (int i = 0; i < BytesProcessed; i++)
			{
				SendFullByteInTwoCCMessages(CC_LOG_SYSEX, i, Bytes[i]);
			}
			
			for(int i = 0; i < errorCode; i++)
			{
				setChannelColor(0, i, 255, 0, 0);
			}
		}

		MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
		USB_USBTask();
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

void HandleSysex(uint8_t *sysexEvent, uint8_t size)
{
	LogMessage("Handling sysex:");

	//SendCC(15, 0xBA, size);
	SendSysex(0, prefix_template_sysex, sizeof(prefix_template_sysex) / sizeof(uint8_t));

	// Second byte is command
	switch(sysexEvent[1])
	{
		case 1:
		LogMessage("Update knob");
		
		// Send best test confirmation
		SendCC(128, sysexEvent[3], sysexEvent[4]);
		// Update knob address
		// <0xF0 | channel> <0x20 | column> <row> <address>
		setKnobAddress(&channels[sysexEvent[3]-1].knobs[sysexEvent[2]-1], sysexEvent[4], sysexEvent[5]);
		break;
		case 2:
		LogMessage("set Channel color");
		
		// <0xF0 | channel> <0x20 | column> <| column> <red> <green> <blue>
		// The channel will later be used to set the color of a certain bank only. It is ignored for now.
		setChannelColor((sysexEvent[2] & 0xF0) >> 4, sysexEvent[2] & 0x0F, sysexEvent[3], sysexEvent[4], sysexEvent[5]);
		break;
		case 3:
		LogMessage("reset!");
		for(int i=0; i < NUM_LEDS; i++)
		{
			setChannelColor(0, i, 0, 0, 0);
		}
		break;
		default:
		if(memcmp(sysexEvent, prefix_template_sysex, size - 1))
		{
			setChannelColor(0, DEBUG_LED_ABLETON_TEMPLATE_RECEIVED, 0, 255, 0);
			uint8_t error = SendSysex(LIVE_CHANNEL, prefix_template_sysex, 9);
			
			if(error == ENDPOINT_RWSTREAM_NoError)
			{
				setChannelColor(0, DEBUG_LED_ABLETON_TEMPLATE_SENT, 0, 255, 0);
				LogMessage("No error sending Ableton template sysex");
			}
			else
			{
				setChannelColor(0, DEBUG_LED_ABLETON_TEMPLATE_SENT, 255, 0, 0);
				LogMessage("ERROR sending Ableton template sysex");
				SendFullByteInTwoCCMessages(CC_LOG_OTHER, 0xee, error);
			}
		}
		else if(memcmp(sysexEvent, SYSEX_IDENTITY_REQUEST, size - 1))
		{
			setChannelColor(0, DEBUG_LED_ABLETON_ID_REQUEST_RECEIVED, 0, 255, 0);
			uint8_t error = SendSysex(LIVE_CHANNEL, SYSEX_IDENTITY_RESPONSE, 6);
			
			if(error == ENDPOINT_RWSTREAM_NoError)
			{
				setChannelColor(0, DEBUG_LED_ABLETON_ID_REQUEST_SENT, 0, 255, 0);
				LogMessage("No error sending Ableton identity response sysex");
			}
			else
			{
				setChannelColor(0, DEBUG_LED_ABLETON_ID_REQUEST_SENT, 255, 0, 0);
				LogMessage("ERROR sending Ableton identity response sysex");
				SendFullByteInTwoCCMessages(CC_LOG_OTHER, 0xee, error);
			}
		}
		else
		{
			setChannelColor(0, DEBUG_LED_ABLETON_ID_REQUEST_RECEIVED, 255, 0, 0);

			LogMessage("Unrecognized SYSEX");
		}
	}
}

void setChannelColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b)
{
	// All LEDs on in full brightness is 9 x 52.5mA = 472,5?mA. We want to keep it under 300mA. So, for now, we'll just half it.
	// It's recommended to make this into something smarter but in this phase this will suffice.
	uint8_t factor = 2;
	
	ch = 8 - ch;
	led[ch].r = r / factor;
	led[ch].g = g / factor;
	led[ch].b = b / factor;
	
	ws2812_setleds(led, 9);
}

void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number)
{
	knob->midi_channel_number = channel_number;
	knob->midi_control_number = control_number;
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
		HandleKnob(&channels[i].knobs[0], i);
		HandleKnob(&channels[i].knobs[1], i);
		HandleKnob(&channels[i].knobs[2], i);
	}
}

void HandleKnob(knob_t *ptrKnob, uint8_t index)
{
	// Read the value at the analog input
	uint16_t val = GetValue(ptrKnob, 128);
	
	if(ptrKnob->has_changed)
	{
		SendCC(ptrKnob->midi_channel_number, ptrKnob->midi_control_number, val);
		ptrKnob->has_changed = false;
	}
}

void SendCC(uint8_t channel, uint8_t control_number, uint16_t val)
{
	MIDI_EventPacket_t MIDIEvent = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		control_number,
		val > 127 ? 127 : val,
	};

	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent);
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
}

uint8_t SendSysex(uint8_t channel, uint8_t *sysex, uint8_t length)
{
	struct cRGB previousColor = led[7];

	setChannelColor(0, 7, 255, 255, 255);
	
	uint16_t bytesWritten = 0;
	uint8_t error = MIDI_Device_SendSysex(&KNTRL9_MIDI_Interface, sysex, length, NULL);
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	for (int i = 0; i < error; i++)
	{
		setChannelColor(0, i, 255, 0, 0);
	}
	
	setChannelColor(0, 7, 0, 0, 0);

	//led[7] = previousColor;
	//ws2812_setleds(led, 9);
	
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
		SendCC(channel, identifier, (theByte & 0xF0) >> 4);
		SendCC(channel, identifier, (theByte & 0x0F));
	}
}


//
//if (MIDI_ReceiveMIDIBytes(&KNTRL9_MIDI_Interface, ReceivedMIDIEvent, SYSEX_BUFFER_SIZE, &errorCode, &BytesProcessed))
//{
//setChannelColor(0, 0, 0, 255, 0);
//SendCC(15, 0xEE, errorCode);
//SendCC(15, 0xCC, BytesProcessed);
//
//for (int i = 0; i < BytesProcessed; i++)
//{
//SendCC(3, i, (ReceivedMIDIEvent[i] & 0xF0) >> 4);
//SendCC(3, i, (ReceivedMIDIEvent[i] & 0x0F));
//}
//
//if((ReceivedMIDIEvent[0] & 0xF0) == 0xF0)
//{
//setChannelColor(0, 1, 0, 255, 0);
//HandleSysex(ReceivedMIDIEvent, BytesProcessed - 1);
//}
//else
//{
//setChannelColor(0, 1, 255, 0, 0);
//setChannelColor(0, BytesProcessed, 0, 0, 255);
//}
//
////if ((ReceivedMIDIEvent[1] & 0xF0) == 0xF0)
////{
////// GREEN
////setChannelColor(0, 1, 0, 255, 0);
////
////}
//}