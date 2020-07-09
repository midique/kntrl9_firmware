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
bool blink = true;

// RGB ratio
float led_color_ratio_red = 4.1;
float led_color_ratio_green = 10.6;
float led_color_ratio_blue = 1;
float led_color_ratio_total = led_color_ratio_blue + led_color_ratio_green + led_color_ratio_red;

uint8_t secondCounter = 0;

uint8_t lastCommand = 0;

#define PRINTDEBUGSHIZZLE false

channel_t channels[NUM_CHANNELS];

uint8_t sysex_buffer[SYSEX_BUFFER_SIZE];
uint8_t sysex_message_length = 0;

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

// Timer0 will go off every 16ms
ISR(TIMER0_OVF_vect)
{
	sent = false;
	
	secondCounter++;
	
	// Call these every 16ms
	MIDI_Device_USBTask(&KNTRL9_MIDI_Interface);
	USB_USBTask();
			
	if(secondCounter >= 62)
	{
		// After 16*62, 992ms have passed
		blink = !blink;
		secondCounter = 0;
	}
}

/** Main program entry point. This routine contains the overall program flow, including initial
*  setup of all components and the main program loop.
*/
int main(void)
{
	SetupChannels(channels);
	SetupHardware();
	
	GlobalInterruptEnable();

	ws2812_setleds(led, 9);

	PlayIntro();

	for (;;)
	{
		// Keep-alive blink
		Blink();
		
		CheckFaderMovement();
		
		uint8_t errorCode = 0;
		MIDI_EventPacket_t Event;
		
		// USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, uint8_t *Bytes, uint16_t bufferSize, uint8_t *errorCode, uint16_t *bBytesProcessed
		if (MIDI_Device_ReceiveEventPacket(&KNTRL9_MIDI_Interface, &Event))
		{
			// The first nibble is the cable number, second is Code Index Number. We'll ignore the cable number for now (assuming always 0). We'll also shift it 4 bits to the right because it then matches the macros.
			
			switch ((Event.Event & 0x0F) << 4)
			{
				case MIDI_COMMAND_SYSEX_START_3BYTE:
					sysex_buffer[sysex_message_length] = Event.Data1;
					sysex_buffer[sysex_message_length + 1] = Event.Data2;
					sysex_buffer[sysex_message_length + 2] = Event.Data3;
					
					sysex_message_length += 3;

					break;
			
				case MIDI_COMMAND_SYSEX_END_1BYTE:
					sysex_buffer[sysex_message_length] = Event.Data1;
					
					sysex_message_length += 1;
					
					HandleSysex();
					break;
			
				case MIDI_COMMAND_SYSEX_END_2BYTE:
					sysex_buffer[sysex_message_length] = Event.Data1;
					sysex_buffer[sysex_message_length + 1] = Event.Data2;
					
					sysex_message_length += 2;
					
					HandleSysex();
					break;
			
				case MIDI_COMMAND_SYSEX_3BYTE:
				case MIDI_COMMAND_SYSEX_END_3BYTE:
					sysex_buffer[sysex_message_length] = Event.Data1;
					sysex_buffer[sysex_message_length + 1] = Event.Data2;
					sysex_buffer[sysex_message_length + 2] = Event.Data3;
					
					sysex_message_length += 3;

					HandleSysex();
					break;
			}
		}
	}
}

void PlayIntro()
{
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		led[i].r = 0;
		led[i].g = 0;
		led[i].b = 0;
	}

	ws2812_setleds(led, 9);

	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			if(l == i)
			{
				led[8-l].r = 128;
				led[8-l].g = 128;
				led[8-l].b = 128;
			}
			else
			{
				led[8-l].r = 0;
				led[8-l].g = 0;
				led[8-l].b = 0;
			}
		}
		ws2812_setleds(led, 9);
		Delay_MS(50);
	}
	
	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			if(l == i)
			{
				led[l].r = 128;
				led[l].g = 128;
				led[l].b = 128;
			}
			else
			{
				led[l].r = 0;
				led[l].g = 0;
				led[l].b = 0;
			}
		}
		ws2812_setleds(led, 9);
		Delay_MS(50);
	}	
	
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		led[8-i].r = 0;
		led[8-i].g = 0;
		led[8-i].b = 0;
		ws2812_setleds(led, 9);
		Delay_MS(5);
	}	
}

void Blink()
{
	if(blink)
	{
		setChannelColor(0, 7, 255, 255, 255);
	}
	else
	{
		setChannelColor(0, 7, 0, 0, 0);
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

void HandleSysex()
{
	//setChannelColor(0, (sysex_buffer[1] & 0xF0) >> 4, 128, 0, 128);
		
	// Second byte is SYSEX command
	switch(sysex_buffer[1] & 0xF0)
	{
		case 0x10:
			// Update knob address
			//  SYSEX  CHANNEL COMMAND  COLUMN   ROW   ADDRESS
			// <0xF0 | channel> <0x10 | column> <row> <address>
			setKnobAddress(&channels[sysex_buffer[2]-1].knobs[sysex_buffer[1]-1], sysex_buffer[3], sysex_buffer[4]);
			break;
		case 0x20:
			// Set channel color
			// <0xF0 | channel> <0x20 | column> <red> <green> <blue>
			// The channel will later be used to set the color of a certain bank only. It is ignored for now.
			setChannelColor((sysex_buffer[0] & 0xF0) >> 4, sysex_buffer[1] & 0x0F, sysex_buffer[2], sysex_buffer[3], sysex_buffer[4]);
			//setChannelColor(0, sysex_buffer[2] & 0x0F, sysex_buffer[3], sysex_buffer[4], sysex_buffer[5]);
			break;
		case 0x30:
			// Reset LEDs
			for(int i=0; i < NUM_LEDS; i++)
			{
				setChannelColor(0, i, 0, 0, 0);
			}
			break;
		default:
			if(memcmp(sysex_buffer, PREFIX_TEMPLATE_SYSEX, sysex_message_length - 1) == 0)
			{
				// KNTRL 9 Ableton MIDI remote script template request
				uint8_t error = SendSysex(LIVE_CHANNEL, PREFIX_TEMPLATE_SYSEX, 9);
				
				if(error != ENDPOINT_RWSTREAM_NoError)
				{
					setChannelColor(0, 0, 255, 0, 0);
				}
			}
			else if(memcmp(sysex_buffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
			{
				if(!SendIdentityResponse())
				{
					setChannelColor(0, 1, 255, 0, 0);
				}
			}
			else
			{
				// Received unknown SYSEX
				setChannelColor(0, 2, 255, 0, 0);
			}
	}
	
	sysex_message_length = 0;
}

bool SendIdentityResponse()
{
	return SendSysex(0, SYSEX_IDENTITY_RESPONSE, 10) == ENDPOINT_RWSTREAM_NoError;
}

void setChannelColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b)
{
	// All LEDs on in full brightness is 9 x 52.5mA = 472,5?mA. We want to keep it under 300mA. So, for now, we'll just half it.
	// It's recommended to make this into something smarter but in this phase this will suffice.
	uint8_t factor = 2;
	
	// Next thing to take into account is color ratio
	
	
	
	ch = 8 - ch;
	led[ch].r = r / factor * (led_color_ratio_red;
	led[ch].g = g / factor * led_color_ratio_green;
	led[ch].b = b / factor * led_color_ratio_blue;
	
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

uint8_t SendSysex(uint8_t virtual_cable, uint8_t *sysex, uint8_t length)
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