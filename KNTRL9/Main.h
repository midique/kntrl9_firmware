/*
* KNTRL9MK2.h
*
* Created: 6/14/2021 11:58:14 AM
*  Author: Koen
* This file uses small parts of the LUFA Library, Copyright (C) Dean Camera, 2017.

dean [at] fourwalledcubicle [dot] com
www.lufa-lib.org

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

#ifndef _MAIN_H_
#define _MAIN_H_

/* Includes: */
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <stdbool.h>
#include <string.h>

#include "KNTRL9.h"
#include "MIDI.h"
#include "Descriptors.h"
#include "Knobs.h"
#include "Button.h"
#include "Settings/Settings.h"
#include "State.h"
#include "functions.h"
#include "LedManager.h"
#include "States/Modes.h"
#include "HAL/KNTRL9MK2.h"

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

#endif

