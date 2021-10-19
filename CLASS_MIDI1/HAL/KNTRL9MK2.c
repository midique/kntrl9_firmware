/*
 * KNTRL9MK2.c
 *
 * Created: 6/14/2021 4:08:03 PM
 *  Author: Koen
 */ 

#include "KNTRL9MK2.h"

uint8_t HAL_GetMultiplexerAddress(uint8_t track_index, uint8_t row_index)
{
	if(track_index == 8) return MUX_ADDR_4;
	
	switch(row_index)
	{
		case 0:
		return MUX_ADDR_0;
		case 1:
		return MUX_ADDR_1;
		case 2:
		return MUX_ADDR_2;
		case 3:
		return MUX_ADDR_3;
	}
	
	return MUX_ADDR_0;
}

uint8_t HAL_GetMultiplexSelectInput(uint8_t track_index, uint8_t row_index)
{
	// adc_address is an abbreviation of the actual addresses:
	// The bits will be shifted to the right position. For example, 0b111 becomes 0b00001110
	// So, bit 3 is 3, bit 2 is 2, bit 1 is 1
	// This corresponds to the addresses PD1, PD2 and PD3
	
	// Master track (8) runs on one multiplexer
	if (track_index == 8)
	{
		switch(row_index)		
		{
			case 0:
				return Y3;
			case 1:
				return Y5;
			case 2:
				return Y6;
			case 3:
				return Y7;
		}
	}
	
	// The other multiplexer input selections depend on the track index (0-8)
	uint8_t adc_address;
	
	switch(track_index)
	{
		case 0:
		adc_address = Y3;
		break;
		case 1:
		adc_address = Y0;
		break;
		case 2:
		adc_address = Y1;
		break;
		case 3:
		adc_address = Y2;
		break;
		case 4:
		adc_address = Y4;
		break;
		case 5:
		adc_address = Y6;
		break;
		case 6:
		adc_address = Y7;
		break;
		case 7:
		adc_address = Y5;
		break;
		default:
		adc_address = Y3;
	}
	
	return adc_address;
}

bool HAL_ReadButton(uint8_t address)
{
	return (PIND & (1 << address)) == 0;
}

void HAL_InitButtons(void)
{
	// Button left:		XCK1/PD5
	// Button right:	ADC9/PD6
	// Button shift:	ADC8/PD4
	
	// Set ports to input
	DDRD &= ~(1 << PORTD4);
	DDRD &= ~(1 << PORTD5);
	DDRD &= ~(1 << PORTD6);
}

void HAL_InitKnobs(void)
{
	// The knobs are connected as follows:
	// Faders level: PF0/ADC0
	// Masters level: PF1/ADC1
	// Knobs row 0: PB4/ADC11
	// Knobs row 1: PB6/ADC13
	// Knobs row 2: PB5/ADC12
	
	// Configure PORT F bit 0-1 as an input
	DDRF = 0b00000000;
	
	// Configure PORT B bit 0-2 as an input
	DDRB = 0b00000000;
	
	// Selector pins:
	// S0: PD1
	// S1: PD2
	// S2: PD3
	// Configure PORT D bit 1-3 as outputs
	DDRD |= 0b1110;
	
	// Disable pull up, if any.
	// TODO if this is not necessary anymore, remove it
	//// PORTD = 0b00000000;

	// Enable the ADC and set the prescaler (last 3 bits) to 16
	ADCSRA = (1 << ADEN) | 0b100;
	
	// High speed on
	ADCSRB |= 1 << ADHSM;
	
	// Enable Analog Comparator Control Interrupts
	// TODO : Why do we need this again?
	ACSR |= 1 << ACIE;

	// ACD bit in ACSR is 0 (comparator enable)
	// Disable Analog Comparator Control
	ACSR = 0 << ACD;
	
	// MUX bits in ADMUX set properly
	// correct AREF selected
	// ADC pin set as input
	// internal pull up resistors are deselected
}

uint16_t HAL_ReadValue(uint8_t track_index, uint8_t row_index)
{
	// Set multiplexer chip select value
	PORTD = HAL_GetMultiplexSelectInput(track_index, row_index);
	
	// Read from correct multiplexer chip
	ADMUX = HAL_GetMultiplexerAddress(track_index, row_index);

	_delay_ms(0.3);

	// Read value
	// Start conversion
	ADCSRA |= 1 << ADSC;

	//TODO figure out waiting time > asm volatile ("nop");
	_delay_ms(0.3);
	
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1);
	
	return ADC;
}

/** Configures the board hardware and chip peripherals. */
void HAL_Init(void)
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
	
	HAL_InitKnobs();
	HAL_InitButtons();
}
