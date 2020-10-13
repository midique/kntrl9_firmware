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

void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number)
{
	knob->midi_channel_number = channel_number;
	knob->midi_control_number = control_number;
}

uint16_t GetLinearValue(uint16_t logaritmic_value, uint16_t max)
{
	uint8_t percentage = (((double)logaritmic_value / (double)max)) * 100.0;
	uint8_t new_percentage;
	
	if(percentage <= 1)
	{
		new_percentage = percentage * 5;
	}
	else if(percentage <= 3)
	{
		new_percentage = 10 + 10 * (percentage - 1) / 2;
	}
	else if(percentage <= 7)
	{
		new_percentage = 20 + 10 * (percentage - 3) / 4;
	}
	else if(percentage <= 11)
	{
		new_percentage = 30 + 10 * (percentage - 7) / 4;
	}
	else if(percentage <= 15)
	{
		new_percentage = 40 + 10 * (percentage - 11) / 4;
	}
	else if(percentage <= 23)		
	{
		new_percentage = 50 + 10 * (percentage - 15) / 8;
	}
	else if (percentage <= 40)
	{
		new_percentage = 60 + 10 * (percentage - 23) / 17;
	}
	else if(percentage <= 65)
	{
		new_percentage = 70 + 10 * (percentage - 40) / 25;
	}
	else if(percentage <= 88)
	{
		new_percentage = 80 + 10 * (percentage - 65) / 23;
	}
	else
	{
		new_percentage = 90 + 10 * (percentage - 88) / 12;
	}
	
	return new_percentage / 100.0 * max;
}

uint16_t GetKnobValue(knob_t *knob, uint16_t max)
{
	// Select ADC pin
	PORTD = knob->adc_address;

	// Select multiplexer
	ADMUX = knob->mux_address; // | (1 << REFS0);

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
	
	uint16_t result = ADC; // * (max / 1024.0);
	
#if TAPER == TAPER_A
	//result = GetLinearValue(result, 1024);
#endif
	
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
	
	// return value
	return (uint16_t)(result * (max / 1024.0));
	//return knob->value_average;
}
