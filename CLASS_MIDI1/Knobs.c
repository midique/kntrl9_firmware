/*
 * Knobs.cpp
 *
 * Created: 20/04/2020 15:34:28
 *  Author: Koen
 */ 

#include "Knobs.h"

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

	// TODO: Just return ADC
	return (ADCH << 8) | lowADC;
}

void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number)
{
	knob->midi_channel_number = 3;
	knob->midi_control_number = control_number;
}

uint16_t GetKnobValue(knob_t *knob, uint8_t row_index, uint8_t track_index, uint16_t max)
{
	// subtract the last reading:
	knob->value_history_total -= knob->value_history[knob->history_index];

	uint16_t result = HAL_ReadValue(track_index, row_index);
	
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

	// TODO Return moving average	
	//return (uint16_t)(result * (max / 1024.0));
	return result;
	//return knob->value_average;
}
