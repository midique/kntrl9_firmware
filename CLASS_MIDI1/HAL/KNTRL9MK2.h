/*
 * KNTRL9MK2.h
 *
 * Created: 6/14/2021 11:58:14 AM
 *  Author: Koen
	The KNTRL9 MK2 Setup is as follows:
	
	Button left:	XCK1/PD5
	Button right:	ADC9/PD6
	Button shift:	ADC8/PD4
	
	Multiplexer 0 / MUX_ADDR_0 (top rotary knobs):		ADC11/PB4
	Multiplexer 1 / MUX_ADDR_1 (middle rotary knobs):	ADC12/PB5
	Multiplexer 2 / MUX_ADDR_2 (bottom rotary knobs):	ADC13/PB6
	Multiplexer 3 / MUX_ADDR_3 (sliders):				ADC0/PF0
	Multiplexer 4 / MUX_ADDR_4 (master channel):		ADC1/PF1
 */ 


#ifndef HAL_H_
#define HAL_H_

#include <stdbool.h>

// The addresses of the buttons inputs on PORTD
#define BUTTON_PORT_L PORTD5; // XCK1/PD5
#define BUTTON_PORT_R PORTD6; // ADC9/PD6
#define BUTTON_PORT_S PORTD4; // ADC8/PD4

// TODO : This seems double
#define BUTTON_PIN_L PIND5; // XCK1/PD5
#define BUTTON_PIN_R PIND6; // ADC9/PD6
#define BUTTON_PIN_S PIND4; // ADC8/PD4

// The input addresses to read the current ADC value from the multiplexers 
// ADMUX: REFS1 REFS0 ADLAR MUX4 MUX3 MUX2 MUX1 MUX0
// See table Table 24-4 of the ATMEGA32U4 data sheet
#define MUX_ADDR_0 0b00100011; // ADC11/PB4
#define MUX_ADDR_1 0b00100100; // ADC12/PB5
#define MUX_ADDR_2 0b00100101; // ADC13/PB6
#define MUX_ADDR_3 0b00000000; // ADC0/PF0
#define MUX_ADDR_4 0b00000001; // ADC1/PF1

// The values that are sent to the multiplexers over the PORTD data register (PD0-PD2/S0-S2) to select the multiplexer input
#define Y0 0b00000000
#define Y1 0b00000001
#define Y2 0b00000010
#define Y3 0b00000011
#define Y4 0b00000100
#define Y5 0b00000101
#define Y6 0b00000110
#define Y7 0b00000111

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>

void HAL_Init(void);
uint16_t HAL_ReadValue(uint8_t track_index, uint8_t row_index);
bool HAL_ReadButton(uint8_t address);

#endif /* HAL_H_ */