/*
 * Knobs.cpp
 *
 * Created: 20/04/2020 15:34:28
 *  Author: Koen
 */ 

#include "Knobs.h"


void Knobs_Init(void)
{
	// Configure PORT D bit 0-5 to an output
	DDRD = 0b00111111;

	// Enable the ADC and set the prescaler (last 3 bits) to 16
	ADCSRA = (1 << ADEN) | 0b100;
	
	// High speed on
	ADCSRB |= 1 << ADHSM;
	
	// Enable Analog Comparator Control Interrupts
	ACSR |= 1 << ACIE;
	
	// Disable Analog Comparator Control
	ACSR = 1 << ACD;
}

uint16_t knob_read()
{
	// Start conversion
	ADCSRA |= 1 << ADSC;
	
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1)
	{
	}
	
	// Conversion is done. Read 10 bit value.
	uint8_t lowADC = ADCL;

	return (ADCH << 8) | lowADC;
}

// Set the multiplexers channel
void knob_set(uint8_t channel, uint8_t address)
{
	// TODO: When using AVCC with capacitor, | 1 << REFS0 (6)

	switch(channel)
	{
		case 1: //76543210
		PORTD = 0b00001100;
		break;
		case 2:
		PORTD = 0b00000000;
		break;
		case 3:
		PORTD = 0b00000100;
		break;
		case 4:
		PORTD = 0b00001000;
		break;
		case 5:
		PORTD = 0b00100000;
		break;
		case 6:
		PORTD = 0b00101000;
		break;
		case 7:
		PORTD = 0b00101100;
		break;
		case 8:
		PORTD = 0b00100100;
		break;
	}
}