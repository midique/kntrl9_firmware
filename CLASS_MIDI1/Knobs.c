/*
 * Knobs.cpp
 *
 * Created: 20/04/2020 15:34:28
 *  Author: Koen
 */ 

#include "Knobs.h"

void Knob_Set_Address(knob_t *knob, uint8_t channel_number, uint8_t control_number)
{
	knob->midi_channel_number = channel_number;
	knob->midi_control_number = control_number;
}

////uint16_t OLD_UpdateKnobValue(knob_t *knob, uint16_t value, uint16_t max)
////{
	////// subtract the last reading:
	////knob->value_history_total -= knob->value_history[knob->history_index];
////
	////// read from the potentiometer:
	////knob->value_history[knob->history_index] = value;
////
	////// add the reading to the total:
	////knob->value_history_total += knob->value_history[knob->history_index];
	////
	////// advance to the next position in the array:
	////knob->history_index++;
////
	////// if we're at the end of the array...
	////if (knob->history_index >= HISTORY_SIZE)
	////{
		////// ...wrap around to the beginning:
		////knob->history_index = 0;
	////}
////
	////// calculate the average:
	////knob->value_average = knob->value_history_total / HISTORY_SIZE;
	////
	////int16_t diff = knob->value_average - knob->previous_value_average;
	////
	////if(diff >= DIFF_THRESHOLD || diff <= -DIFF_THRESHOLD)
	////{
		////knob->has_changed = true;
		////// Update the previous average to compare with the next round
		////knob->previous_value_average = knob->value_average;
	////}
	////else
	////{
		////knob->has_changed = false;
	////}
////
	////// TODO Return moving average
	//////return (uint16_t)(result * (max / 1024.0));
	////return value;
	//////return knob->value_average;
////}

uint16_t UpdateKnobValue(knob_t *knob, uint16_t value, uint16_t max)
{
	int16_t diff = value - knob->last_read_value;
	
	if(diff >= DIFF_THRESHOLD || diff <= -DIFF_THRESHOLD)
	{
		knob->has_changed = true;
		// Update the previous value
		knob->last_read_value = value;
	}
	else
	{
		knob->has_changed = false;
	}

	return value;
}

