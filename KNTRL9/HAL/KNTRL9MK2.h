/*
 * KNTRL9MK2.h
 *
 * Created: 6/14/2021 11:58:14 AM
 *  Author: Koen
	This is the HAL for the KNTRL9 MK2 using the ATMEGA32U4.
 
	The KNTRL9 MK2 Setup is as follows:
	
	Button left:	XCK1/PD5
	Button right:	ADC9/PD6
	Button shift:	ADC8/PD4
	
	Multiplexer 0 / MUX_ADDR_0 (top rotary knobs):		ADC11/PB4
	Multiplexer 1 / MUX_ADDR_1 (middle rotary knobs):	ADC12/PB5
	Multiplexer 2 / MUX_ADDR_2 (bottom rotary knobs):	ADC13/PB6
	Multiplexer 3 / MUX_ADDR_3 (sliders):				ADC0/PF0
	Multiplexer 4 / MUX_ADDR_4 (master channel):		ADC1/PF1
	
	For a full overview, please refer to the technical drawings in Fusion 360. 
 */ 


#ifndef HAL_H_
#define HAL_H_

#include <stdbool.h>

#define NUM_MULTIPLEXERS 5

#define MAX_ADC_VALUE 1023.0

// The delay after ADC conversion
#define ADC_DELAY 0.2
// Time to wait for the multiplexer
#define MULTIPLEXER_DELAY 0.2

// Old delay values
//#define MULTIPLEXER_DELAY 0.4
//#define ADC_DELAY 0.5

// The addresses of the buttons inputs on PORTD
#define BUTTON_PORT_L PORTD5 // XCK1/PD5
#define BUTTON_PORT_R PORTD6 // ADC9/PD6
#define BUTTON_PORT_S PORTD4 // ADC8/PD4

// TODO : This seems double
#define BUTTON_PIN_L PIND5 // XCK1/PD5
#define BUTTON_PIN_R PIND6 // ADC9/PD6
#define BUTTON_PIN_S PIND4 // ADC8/PD4

// The input addresses to read the current ADC value from the multiplexers 
// ADMUX: REFS1 REFS0 ADLAR MUX4 MUX3 MUX2 MUX1 MUX0
// See table Table 24-4 of the ATMEGA32U4 data sheet
// REFS1 REFS0 ADLAR MUX4 MUX3 MUX2 MUX1 MUX0
// REFS0 and REFS1 to 0 to use AREF
#define MUX_ADDR_ROTARY_0 0b00000101 // ADC13/PB6
#define MUX5_ADDR_ROTARY_0 1
#define MUX_ADDR_ROTARY_1 0b00000011 // ADC11/PB4
#define MUX5_ADDR_ROTARY_1 1
#define MUX_ADDR_ROTARY_2 0b00000100 // ADC12/PB5
#define MUX5_ADDR_ROTARY_2 1
#define MUX_ADDR_FADERS 0b00000000 // ADC0/PF0
#define MUX5_ADDR_FADERS 0
#define MUX_ADDR_MASTER 0b00000001 // ADC1/PF1
#define MUX5_ADDR_MASTER 0

#define FADERS_INDEX 3
#define MASTER_INDEX 4

// The values that are sent to the multiplexers over the PORTD data register (PD0-PD2/S0-S2) to select the multiplexer input
#define Y0 0b000
#define Y1 0b001
#define Y2 0b010
#define Y3 0b011
#define Y4 0b100
#define Y5 0b101
#define Y6 0b110
#define Y7 0b111

// Serial stuff
#define BAUD 31250
#define BRC ((F_CPU/16/BAUD)-1)

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "../KNTRL9.h"

/**
 * Initializes the hardware layer. Sets up the ports etc.
 */
void HAL_Init();

/**
 * Sends one single char to the USART buffer.
 */
void HAL_USART_Transmit(unsigned char data);

/**
 * Read the value from the given address (PORTD). This method should be reworked (caller should be address-agnostic)
 */
bool HAL_ReadButton(uint8_t address);

/**
 * Returns the knob_t object for the given multiplexer and input index
 */
knob_t *HAL_GetKnob(kntrl9_t *ptrKntrl9, uint8_t multiplexer_index, uint8_t input_index);

/*
 * Reads a value from the ADC on port D given the index of the pin
 */
uint16_t HAL_AnalogReadD(uint8_t select_index);

/*
 * Reads a value from the ADC on port D using the last selected index
 */
uint16_t HAL_AnalogQuickReadD();

/*
 * Gets the Select address of the multiplexer given the multiplexer index and the select index. This is only different for the 
 * master channel. Usually this is select_index.
 */
int8_t HAL_GetMultiplexerSelect(uint8_t multiplexer_index, uint8_t select_index);

/*
 * Returns whether the USB cable is connected to a computer
 */
bool HAL_USBIsConnected();

/*
 * Sets the correct multiplexer to read from.
 */
void HAL_SetMultiplexer(uint8_t multiplexer_index);

/*
 * Prepares the device to jump to DFU mode by switching off all peripherals 
 */
void HAL_PrepareDFUMode();

/*
 * Actually jumps to the DFU address
 */
void HAL_StartDFUMode();

#endif /* HAL_H_ */