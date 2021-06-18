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
	for(uint8_t track_index = 0; track_index < NUM_TRACKS; track_index++)
	{
		ptrKntrl9->tracks[track_index].track_number = track_index;

		for (uint8_t b = 0; b < 3; b++)
		{
			// Load the knob settings from the current mode settings into the knobs
			// TODO : Save memory by retrieving the settings on value change instead of assigning them on mode update (but test performance first).
			uint8_t button_index = (track_index * 3) + b;
			ptrKntrl9->tracks[track_index].knobs[b].midi_control_number = ptrKntrl9->mode_settings.knob_settings[button_index].cc_id;
			ptrKntrl9->tracks[track_index].knobs[b].midi_channel_number = ptrKntrl9->mode_settings.knob_settings[button_index].cc_channel;
			ptrKntrl9->tracks[track_index].knobs[b].midi_message_type = Settings_GetBit(ptrKntrl9->mode_settings.knob_message_types, button_index);
			ptrKntrl9->tracks[track_index].knobs[b].history_index = 0;
		}
		
		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			ptrKntrl9->tracks[track_index].knobs[0].value_history[j] = 0;
			ptrKntrl9->tracks[track_index].knobs[1].value_history[j] = 0;
			ptrKntrl9->tracks[track_index].knobs[2].value_history[j] = 0;
		}
	}
}

