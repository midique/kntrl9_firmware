/*
* Knobs.cpp
*
* Created: 20/04/2020 15:34:28
*  Author: Koen
*/

#include "Knobs.h"

/* Initializes the knobs and sets all values to real world values so that the average can be calculated. */
void Knobs_Init(kntrl9_t *ptrKntrl9)
{
	Knobs_Apply_Settings(ptrKntrl9);

	int8_t multiplexer_select;
	
	// there are 5 multiplexers
	for (uint8_t mi = 0; mi < NUM_MULTIPLEXERS; mi++)
	{
		// Read from correct multiplexer chip
		HAL_SetMultiplexer(mi);

		// Fill the value history with actual values
		// Go through each multiplexer input
		for (uint8_t si = 0; si < 8; si++)
		{
			if (mi == MASTER_INDEX && si > 3) break;

			multiplexer_select = HAL_GetMultiplexerSelect(mi, si);
			
			if(multiplexer_select >= 0)
			{
				// Get the corresponding knob for this hardware address
				knob_t *ptrKnob = HAL_GetKnob(ptrKntrl9, mi, multiplexer_select);

				ptrKnob->has_changed = false;
				
				// Fill the array with new values
				for (uint8_t i = 0; i < HISTORY_SIZE; i++)
				{
					ptrKnob->value_history[i] = HAL_AnalogReadD(multiplexer_select);
				}
			}
		}
	}
}

/* Reset the whole knob value array with the same value */
void Knob_ResetReadings(knob_t *ptrKnob, uint16_t newValue)
{
	// The size of the array is now 1
	ptrKnob->value_history_size = 1;
	
	// Point to the first item
	ptrKnob->value_history_index = 0;
	
	ptrKnob->value_history[ptrKnob->value_history_index] = newValue;

	// Fill the array with the new values
	for (uint8_t i = 0; i < HISTORY_SIZE; i++)
	{
		ptrKnob->value_history[i] = newValue;
	}
	
	ptrKnob->last_read_value = newValue;
	ptrKnob->value_history_sum = HISTORY_SIZE * newValue;
	ptrKnob->previous_value_average = newValue;
	ptrKnob->value_average = newValue;
}

void Knobs_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(kntrl9_t*, knob_t*, uint16_t))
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
				
				// Get the corresponding knob for this hardware address
				knob_t *ptrKnob = HAL_GetKnob(ptrKntrl9, mi, multiplexer_select);
				ptrKnob->has_changed = false;
				
				if(HISTORY_SIZE == 1)
				{
					int16_t diff = newValue - ptrKnob->last_read_value;
					
					if(diff >= KNOB_DIFF_THRESHOLD || diff <= -KNOB_DIFF_THRESHOLD)
					{
						ptrKnob->has_changed = true;
						
						// Update the previous value to compare with the next round
						ptrKnob->last_read_value = newValue;
						
						// callback to handle knob value
						callback(ptrKntrl9, ptrKnob, newValue);
					}
				}
				else
				{
					int16_t diff_with_last = ptrKnob->last_read_value - newValue;

					// If the new value is an outlier (a big difference with the last value), immediately use value and reset the array.
					if(diff_with_last >= KNOB_DIFF_OUTLIER || diff_with_last <= -KNOB_DIFF_OUTLIER)
					{
						ptrKnob->has_changed = true;
						
						// Callback with the new value
						callback(ptrKntrl9, ptrKnob, newValue);
						
						// Reset the reading so we don't screw up the average
						Knob_ResetReadings(ptrKnob, newValue);
					}
					else
					{
						// Otherwise use smooth operation moving average
						
						// subtract the last reading:
						ptrKnob->value_history_sum -= ptrKnob->value_history[ptrKnob->value_history_index];

						ptrKnob->value_history[ptrKnob->value_history_index] = newValue;

						// add the reading to the total:
						ptrKnob->value_history_sum += ptrKnob->value_history[ptrKnob->value_history_index];

						// advance to the next position in the array:
						ptrKnob->value_history_index++;

						// if we're at the end of the array...
						if (ptrKnob->value_history_index >= HISTORY_SIZE)
						{
							// ...wrap around to the beginning:
							ptrKnob->value_history_index = 0;
						}

						// calculate the average:
						ptrKnob->value_average = ptrKnob->value_history_sum / HISTORY_SIZE;
						
						int16_t diff_with_average = ptrKnob->value_average - ptrKnob->previous_value_average;

						if(diff_with_average >= KNOB_DIFF_THRESHOLD || diff_with_average <= -KNOB_DIFF_THRESHOLD)
						{
							ptrKnob->has_changed = true;
							// Update the previous average to compare with the next round
							ptrKnob->previous_value_average = ptrKnob->value_average;
							
							// callback to handle knob value
							callback(ptrKntrl9, ptrKnob, ptrKnob->value_average);
						}
					}
				}
			}
		}
	}
}

void Knobs_Apply_Settings(kntrl9_t *ptrKntrl9)
{
	for (uint8_t knob_index = 0; knob_index < NUM_KNOBS; knob_index++)
	{
		// Load the knob settings from the current mode settings into the knobs
		// TODO : Save memory by retrieving the settings on value change instead of assigning them on mode update (but test performance first).
		ptrKntrl9->knobs[knob_index].ptrKnobSettings = &(ptrKntrl9->mode_settings.knob_settings[knob_index]);
		ptrKntrl9->knobs[knob_index].midi_message_type = Settings_GetKnobType(&(ptrKntrl9->mode_settings), knob_index);
		ptrKntrl9->knobs[knob_index].value_history_index = 0;
		
		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			ptrKntrl9->knobs[knob_index].value_history[j] = 0;
		}
	}
}