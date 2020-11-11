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
	DDRD = 0b00101111;
	// Disable pull up, if any.
	PORTD = 0b00000000;

	// Enable the ADC and set the prescaler (last 3 bits) to 16
	ADCSRA = (1 << ADEN) | 0b100;
	
	// High speed on
	ADCSRB |= 1 << ADHSM;
	
	// ACD bit in ACSR is 0 (comparator enable)
	// Disable Analog Comparator Control
	ACSR = 0 << ACD;
		
	// Enable Analog Comparator Control Interrupts
	ACSR |= 1 << ACIE;

	// MUX bits in ADMUX set properly
	// correct AREF selected
	// ADC pin set as input
	// internal pull up resistors are deselected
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

void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number)
{
	knob->midi_channel_number = channel_number;
	knob->midi_control_number = control_number;
}

uint16_t GetKnobValue(knob_t *knob, uint16_t max)
{
	// Select ADC pin
	PORTD = knob->adc_address;

	// Select multiplexer
	ADMUX = knob->mux_address;

	_delay_ms(0.3);

	// Read value
	// Start conversion
	ADCSRA |= 1 << ADSC;

	//TODO figure out waiting time > asm volatile ("nop");
	_delay_ms(0.3);
	
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1);
	
	// subtract the last reading:
	knob->value_history_total -= knob->value_history[knob->history_index];
	
	uint16_t result = ADC; 
	
	// read from the potentiometer:
	knob->value_history[knob->history_index] = result;
	
	// add the reading to the total:
	knob->value_history_total += knob->value_history[knob->history_index];
	
	// advance to the next position in the array:
	knob->history_index++;

	// if we're at the end of the array...
	if (knob->history_index >= HISTORY_SIZE)
	{
		// ...wrap around to the beginning:
		knob->history_index = 0;
	}

	// calculate the average:
	knob->value_average = knob->value_history_total / HISTORY_SIZE;
	
	int16_t diff = knob->value_average - knob->previous_value_average;
	
	if(diff >= DIFF_THRESHOLD || diff <= -DIFF_THRESHOLD)
	{
		knob->has_changed = true;
		// Update the previous average to compare with the next round
		knob->previous_value_average = knob->value_average;
	}
	else
	{
		knob->has_changed = false;
	}

	// TODO Return average	
	//return (uint16_t)(result * (max / 1024.0));
	return result;
	//return knob->value_average;
}
