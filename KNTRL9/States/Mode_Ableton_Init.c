/*
 * Mode_Ableton_Identifying.c
 *
 * Created: 28.10.2021 14:00:35
 *  Author: Koen
 */ 

#include "Mode_Ableton_Init.h"

void mode_ableton_init_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
}

void mode_ableton_init_handle_timer(kntrl9_t *ptrKntrl9)
{
	ptrKntrl9->timer++;
	
	if (ptrKntrl9->timer > 40) // After 620 ms
	{
		// No in time response happened. Move back to manual mode.
		ptrKntrl9->timer = 0;
		ptrKntrl9->machine_state = STATE_MANUAL_INIT;
	}
}
			
