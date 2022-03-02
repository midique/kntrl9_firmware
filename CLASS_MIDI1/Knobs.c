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

void Knob_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(knob_t*, uint16_t))
{
	int8_t multiplexer_select;
	
	// there are 5 multiplexers
	for (uint8_t mi = 0; mi < NUM_MULTIPLEXERS; mi++)
	{
		// Read from correct multiplexer chip
		HAL_SetMultiplexer(mi);
		
		// Go through each multiplexer input
		for (uint8_t si = 0; si < 8; si++)
		{
			if (mi == MASTER_INDEX && si > 3) break;

			multiplexer_select = HAL_GetMultiplexerSelect(mi, si);
			
			if(multiplexer_select >= 0)
			{
				uint16_t newValue = HAL_AnalogReadD(multiplexer_select);
				
				knob_t *ptrKnob = HAL_GetKnob(ptrKntrl9, mi, multiplexer_select);
				ptrKnob->has_changed = false;
				
				if(HISTORY_SIZE == 1)
				{
					// TODO either remove this
					int16_t diff = newValue - ptrKnob->last_read_value;
					
					if(diff >= KNOB_DIFF_THRESHOLD || diff <= -KNOB_DIFF_THRESHOLD)
					{
						ptrKnob->has_changed = true;
						
						// Update the previous value to compare with the next round
						ptrKnob->last_read_value = newValue;
						
						// callback to handle knob value
						callback(ptrKnob, newValue);
					}
				}
				else
				{
					// TODO Or this
					// subtract the last reading:
					ptrKnob->value_history_total -= ptrKnob->value_history[ptrKnob->history_index];

					ptrKnob->value_history[ptrKnob->history_index] = newValue;

					// add the reading to the total:
					ptrKnob->value_history_total += ptrKnob->value_history[ptrKnob->history_index];

					// advance to the next position in the array:
					ptrKnob->history_index++;

					// if we're at the end of the array...
					if (ptrKnob->history_index >= HISTORY_SIZE)
					{
						// ...wrap around to the beginning:
						ptrKnob->history_index = 0;
					}

					// calculate the average:
					ptrKnob->value_average = ptrKnob->value_history_total / HISTORY_SIZE;
					
					int16_t diff = ptrKnob->value_average - ptrKnob->previous_value_average;

					if(diff >= KNOB_DIFF_THRESHOLD || diff <= -KNOB_DIFF_THRESHOLD)
					{
						ptrKnob->has_changed = true;
						// Update the previous average to compare with the next round
						ptrKnob->previous_value_average = ptrKnob->value_average;
						
						// callback to handle knob value
						callback(ptrKnob, ptrKnob->value_average);
					}
				}
			}
		}
	}
}