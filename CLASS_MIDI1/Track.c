/*
* Track.c
*
* Created: 23/04/2020 14:28:16
*  Author: Koen
*/
#include "Track.h"

void Track_Init(kntrl9_t *ptrKntrl9)
{
	for(uint8_t track_index = 0; track_index < NUM_TRACKS; track_index++)
	{
		track_t track;
		
		track.track_number = track_index;
		ptrKntrl9->tracks[track_index] = track;
	}
	
	Track_Apply_Settings(ptrKntrl9);
}

void Track_Apply_Settings(kntrl9_t *ptrKntrl9)
{
	//for (uint8_t b = 0; b < NUM_ROWS; b++)
	//{
		//for(uint8_t track_index = 0; track_index < NUM_TRACKS; track_index++)
		//{
			//
		//}
	//}

	for(uint8_t track_index = 0; track_index < NUM_TRACKS; track_index++)
	{
		ptrKntrl9->tracks[track_index].track_number = track_index;

		for (uint8_t row_index = 0; row_index < NUM_ROWS; row_index++)
		{
			// Load the knob settings from the current mode settings into the knobs
			// TODO : Save memory by retrieving the settings on value change instead of assigning them on mode update (but test performance first).
			uint8_t knob_index = (row_index * NUM_ROWS) + track_index;
			ptrKntrl9->tracks[track_index].knobs[row_index].ptrKnobSettings = &(ptrKntrl9->mode_settings.knob_settings[knob_index]);
			ptrKntrl9->tracks[track_index].knobs[row_index].midi_message_type = Settings_GetKnobType(&(ptrKntrl9->mode_settings), knob_index);
			ptrKntrl9->tracks[track_index].knobs[row_index].value_history_index = 0;
			
			for(int j = 0; j < HISTORY_SIZE; j++)
			{
				ptrKntrl9->tracks[track_index].knobs[row_index].value_history[j] = 0;
			}
		}
	}
}

