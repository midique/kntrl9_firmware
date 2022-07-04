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
				
				Knobs_ResetReadings(ptrKnob, HAL_AnalogReadD(multiplexer_select));
			}
		}
	}
}

/* Reset the whole knob value array with the same value */
void Knobs_ResetReadings(knob_t *ptrKnob, float newValue)
{
	// The size of the array is now 1
	ptrKnob->value_history_size = 1;
	ptrKnob->last_read_value = newValue;
	ptrKnob->value_history_sum = (uint32_t)HISTORY_SIZE * (uint32_t)newValue;
	ptrKnob->previous_value_average = newValue;
	ptrKnob->value_average = newValue;
}

/* Performs HISTORY_SIZE readings and returns the average. This is not a moving average but the readings have proved to be fast enough to do it like this. */
float Knobs_GetValueAverage(knob_t *ptrKnob, uint16_t newValue)
{
	ptrKnob->value_history_sum = newValue;
							
	for (uint8_t i = 1; i < HISTORY_SIZE; i++)
	{
		ptrKnob->value_history_sum += HAL_AnalogQuickReadD();
	}
							
	return ptrKnob->value_history_sum / (float)HISTORY_SIZE;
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
					int16_t diff = newValue - ptrKnob->previous_value_average;
					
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
					int16_t diff_with_last = ptrKnob->previous_value_average - newValue;

					// If the new value is an outlier (a big difference with the last value), immediately use value and reset the array.
					if(diff_with_last >= KNOB_DIFF_OUTLIER || diff_with_last <= -KNOB_DIFF_OUTLIER)
					{
						ptrKnob->has_changed = true;
						
						// Callback with the new value
						callback(ptrKntrl9, ptrKnob, newValue);
						
						// Reset the reading so we don't screw up the average
						// EDIT : do not do this as this costs too much time. This will sort itself out.
						// Knobs_ResetReadings(ptrKnob, Knobs_GetValueAverage(ptrKnob, newValue));

						// Just update the previous average to compare with the next round
						ptrKnob->previous_value_average = newValue;
					}
					else if(diff_with_last != 0)
					{
						// calculate the average:
						ptrKnob->value_average = Knobs_GetValueAverage(ptrKnob, newValue);

						// calculate the diff with the last average
						float diff_with_average = ptrKnob->value_average - ptrKnob->previous_value_average;

						if(diff_with_average >= KNOB_MOVING_AVERAGE_DIFF_THRESHOLD || diff_with_average <= -KNOB_MOVING_AVERAGE_DIFF_THRESHOLD)
						{
							ptrKnob->has_changed = true;
							// callback to handle knob value
							callback(ptrKntrl9, ptrKnob, ptrKnob->value_average);
							// Update the previous average to compare with the next round
							ptrKnob->previous_value_average = ptrKnob->value_average;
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
	}
}