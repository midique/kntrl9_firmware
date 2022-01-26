/*
 * Mode_ModeSelection.c
 *
 * Created: 28.10.2021 14:38:11
 *  Author: Koen
 */ 

#include "Mode_ModeSelection.h"

void Mode_ModeSelection_DisplaySelection(kntrl9_t *ptrKntrl9)
{
	if (ptrKntrl9->selected_mode == MODE_ABLETON_INIT)
	{
		// Update LED
		LedManager_Set_Color(0, 5, 0, 128, 128, true);
	}
	else
	{
		// Update LED
		LedManager_Set_Color(0, ptrKntrl9->selected_template_index, 128, 128, 0, true);
	}
}

/** Moves the mode index but does not update the mode */
void Mode_Modeselection_Move_Index(kntrl9_t *ptrKntrl9, int8_t direction)
{
	// TODO This can be done smarter
	if (ptrKntrl9->selected_mode == MODE_MANUAL_INIT)
	{
		ptrKntrl9->selected_template_index += direction;
		
		if (ptrKntrl9->selected_template_index >= NUM_TEMPLATES || ptrKntrl9->selected_template_index < 0)
		{
			ptrKntrl9->selected_template_index = 0;
			
			if ((enabled_modes & MODE_ABLETON_INIT) == MODE_ABLETON_INIT)
			{
				ptrKntrl9->selected_mode = MODE_ABLETON_INIT;
			}
		}
	}
	else
	{
		ptrKntrl9->selected_mode = MODE_MANUAL_INIT;
		if (direction < 0)
		{
			ptrKntrl9->selected_template_index = NUM_TEMPLATES - 1;
		}
		else
		{
			ptrKntrl9->selected_template_index = 0;
		}
	}
	
	Mode_ModeSelection_DisplaySelection(ptrKntrl9);
}

/** Sets the mode to the given index and moves to this mode */
void Mode_Set_Template(kntrl9_t *ptrKntrl9, uint8_t template_index)
{
	// This always is a manual mode (cannot switch to Ableton mode using this method)
	ptrKntrl9->selected_mode = MODE_MANUAL_INIT;
	ptrKntrl9->selected_template_index = template_index % NUM_TEMPLATES;
	ptrKntrl9->mode = ptrKntrl9->selected_mode;
}

void mode_modeselection_button_press(kntrl9_t *ptrKntrl9, button_t button)
{
	// Nothing
}

void mode_modeselection_button_release(kntrl9_t *ptrKntrl9, button_t button)
{
	if(button.type == SHIFT_BUTTON_INDEX)
	{
		// Update the mode, using the new selected mode index.
		ptrKntrl9->mode = ptrKntrl9->selected_mode;
		ptrKntrl9->template_index = ptrKntrl9->selected_template_index;
	}
	else
	{
		// Shift button is pressed while one of the other buttons is released. This select mode index.
		switch(button.type)
		{
			case LEFT_BUTTON_INDEX:
			Mode_Modeselection_Move_Index(ptrKntrl9, -1);
			break;
			case RIGHT_BUTTON_INDEX:
			Mode_Modeselection_Move_Index(ptrKntrl9, 1);
			break;
		}
	}
}

void mode_modeselection_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	// Received an identity request from Ableton. This means we should send a response and start Ableton mode
	if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
	{
		if(MIDI_SendIdentityResponse())
		{
			// Add Ableton to the enabled modes
			enabled_modes |= MODE_ABLETON_INIT;
		}
	}
}

void mode_modeselection_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
}

void mode_modeselection_init(kntrl9_t *ptrKntrl9)
{
	Mode_ModeSelection_DisplaySelection(ptrKntrl9);
}