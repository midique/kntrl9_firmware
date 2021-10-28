/*
 * Mode_Ableton_Identifying.c
 *
 * Created: 28.10.2021 14:00:35
 *  Author: Koen
 */ 

#include "Mode_Ableton_Identifying.h"

void mode_ableton_identifying_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	// Received an Ableton begin sysex message (exactly what we were waiting for!)
	if(memcmp(ptrBuffer, PREFIX_TEMPLATE_SYSEX, sysex_message_length - 1) == 0)
	{
		// Send template back for script to initialize
		uint8_t error = SendSysex(LIVE_MIDI_CHANNEL, PREFIX_TEMPLATE_SYSEX, 9);
		
		//// Switch to Ableton mode
		//Mode_Update(ptrKntrl9);
		
		if(error != ENDPOINT_RWSTREAM_NoError)
		{
			LedManager_Set_Color(0, 0, 255, 0, 0, false);
		}
	}
}