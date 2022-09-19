/*
* Mode_ModeSelection.c
*
* Created: 28.10.2021 14:38:11
*  Author: Koen
*/

#include "Mode_ModeSelection.h"

void mode_modeselection_handle_knob(kntrl9_t *ptrKntrl9, knob_t *ptrKnob, uint16_t val)
{
	//if (ptrKnob == &(ptrKntrl9->knobs[0]))
	//{
		////LedManager_Display_Number(val, val, val, val, 10);
		//LedManager_SetBrightness(val / 8.0);
		//// Todo save brightness to EEPROM
	//}
}

void Mode_ModeSelection_DisplaySelection(kntrl9_t *ptrKntrl9)
{
	if (ptrKntrl9->selected_state == STATE_ABLETON_INIT || ptrKntrl9->selected_state == STATE_ABLETON_RECONNECT)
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
	uint8_t modes_total = NUM_TEMPLATES + ptrKntrl9->ableton_active;
	
	ptrKntrl9->selected_template_index += direction;
	
	// If we have reached the end, set back to position 0
	if (ptrKntrl9->selected_template_index >= modes_total)
	{
		ptrKntrl9->selected_template_index = 0;
	}
	else if(ptrKntrl9->selected_template_index < 0)
	{
		ptrKntrl9->selected_template_index = modes_total-1;
	}
	
	switch(ptrKntrl9->selected_template_index)
	{
		case 0:
		case 1:
		case 2:
		case 3:
		case 4:
			ptrKntrl9->selected_state = STATE_MANUAL_INIT;
			break;
		case 5:
			// It's safe to assume that Ableton was active before, just reconnect
			ptrKntrl9->selected_state = STATE_ABLETON_RECONNECT;
			break;
	}

	Mode_ModeSelection_DisplaySelection(ptrKntrl9);
}

/** Sets the mode to the given index and moves to this mode */
void Mode_Set_Template(kntrl9_t *ptrKntrl9, uint8_t template_index)
{
	// This always is a manual mode (cannot switch to Ableton mode using this method)
	ptrKntrl9->selected_state = STATE_MANUAL_INIT;
	ptrKntrl9->selected_template_index = template_index % NUM_TEMPLATES;
	ptrKntrl9->machine_state = ptrKntrl9->selected_state;
	Settings_SaveLastKnownModeIndex(ptrKntrl9->selected_template_index);
}

void mode_modeselection_button_press(kntrl9_t *ptrKntrl9, button_t *button)
{
	// Nothing
}

void mode_modeselection_button_release(kntrl9_t *ptrKntrl9, button_t *button)
{
	if(button->type == SHIFT_BUTTON_INDEX)
	{
		// Shift is released. Update the mode, using the new selected mode index.
		ptrKntrl9->machine_state = ptrKntrl9->selected_state;
		ptrKntrl9->template_index = ptrKntrl9->selected_template_index;
		
		if(ptrKntrl9->template_index < NUM_TEMPLATES)
		{
			Settings_SaveLastKnownModeIndex(ptrKntrl9->template_index);
		}
	}
	else
	{
		// Shift button is pressed while one of the other buttons is released. This select mode index.
		if(button->type == LEFT_BUTTON_INDEX)
		{
			Mode_Modeselection_Move_Index(ptrKntrl9, -1);
		}
		if(button->type == RIGHT_BUTTON_INDEX)
		{
			Mode_Modeselection_Move_Index(ptrKntrl9, 1);
		}
	}
}

void mode_modeselection_handle_sysex(kntrl9_t *ptrKntrl9, uint8_t* ptrBuffer)
{
	if(memcmp(ptrBuffer, SYSEX_IDENTITY_REQUEST, sysex_message_length - 1) == 0)
	{
		// Received an identity request from Ableton. This means we should send a response and start Ableton mode
		if(MIDI_SendIdentityResponse())
		{
			// Add Ableton to the enabled modes
			enabled_modes |= STATE_ABLETON_INIT;
		}
	}
}

void mode_modeselection_handle_cc(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3)
{
}

void mode_modeselection_init(kntrl9_t *ptrKntrl9)
{
	Mode_Modeselection_Move_Index(ptrKntrl9, 0);
	
	Mode_ModeSelection_DisplaySelection(ptrKntrl9);
}