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
  in an action of contract, negligence or other tortuous action,
  arising out of or in connection with the use or performance of
  this software.
*/

/** \file
 *
 *  Header file for MIDI.c.
 */

#ifndef _MIDI_H_
#define _MIDI_H_

#define NUM_LEDS 9
#define LIVE_CHANNEL 8

		/* Includes: */
		#include <avr/io.h>
		#include <avr/wdt.h>
		#include <avr/power.h>
		#include <avr/interrupt.h>
		#include <stdbool.h>
		#include <string.h>

		#include "Descriptors.h"
		#include "Knobs.h"
		#include "Channel.h"

		#include <LUFA/Drivers/Board/LEDs.h>
		#include <LUFA/Drivers/Board/Joystick.h>
		#include <LUFA/Drivers/Board/Buttons.h>
		#include <LUFA/Drivers/USB/USB.h>
		#include <LUFA/Platform/Platform.h>
		
		enum Debug_Leds_t {
			DEBUG_LED_PACKAGE_RECEIVED = 0,
			DEBUG_LED_SYSEX_RECEIVED = 1,
			DEBUG_LED_ABLETON_TEMPLATE_RECEIVED = 2,
			DEBUG_LED_ABLETON_TEMPLATE_SENT = 3,
			DEBUG_LED_ABLETON_ID_REQUEST_RECEIVED = 4,
			DEBUG_LED_ABLETON_ID_REQUEST_SENT = 5,
		};

	/* Constants: */
	//Got 0x7f 0x0 0x20 0x4 0x29 0x2 0x11 0x7 0x77
	//Want 0x7f 0x0 0x20 0x29 0x2 0x11 0x77 0x8 0x7f 0x0 0x7f
		// TODO make const
		//								   (240, 0, 32, 41, 2, 17, 119, 8,            247)
		uint8_t prefix_template_sysex[9] = {240, 0, 32, 41, 2, 17, 119, LIVE_CHANNEL, 0xF7};
		uint8_t SYSEX_IDENTITY_REQUEST[6] = {240, 126, 0, 6, 1, 247};
		uint8_t SYSEX_IDENTITY_RESPONSE[6] = {240, 126, 0, 6, 2, 247};
		

	/* Function Prototypes: */
		void SetupHardware(void);
		void CheckFaderMovement(void);
		uint8_t GetAverageValue(uint8_t measurements);
		void HandleKnob(knob_t *knob, uint8_t index);
		void SendCC(uint8_t channel, uint8_t control_number, uint16_t val);
		uint8_t SendSysex(uint8_t channel, uint8_t *sysex, uint8_t length);

		void EVENT_USB_Device_Connect(void);
		void EVENT_USB_Device_Disconnect(void);
		void EVENT_USB_Device_ConfigurationChanged(void);
		void EVENT_USB_Device_ControlRequest(void);
		
		void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number);
		void HandleSysex(uint8_t *sysexEvent, uint8_t size);
		void setChannelColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b);
		
		void SendFullByteInTwoCCMessages(uint8_t channel, uint8_t identifier, uint8_t theByte);
		void LogMessage(char string[]);

#endif

