/*
 * Button.c
 *
 * Created: 7/11/2020 14:43:10
 *  Author: Koen
 */ 

#include "Button.h"
#include "HAL/HAL.h"
#include <util/delay.h>

void Button_Init(button_t* ptrButtons)
{
	// Hardware is already set up in the HAL_Init()
	//ptrButtons[0].address = BUTTON_PIN_L;
	ptrButtons[0].address = PIND5;
	
	ptrButtons[0].type = LEFT_BUTTON_INDEX;
	
	//ptrButtons[1].address = BUTTON_PIN_R;
	ptrButtons[1].address = PIND6;
	ptrButtons[1].type = RIGHT_BUTTON_INDEX;

	//ptrButtons[2].address = BUTTON_PIN_S;
	ptrButtons[2].address = PIND4;
	ptrButtons[2].ptrSettings = NULL;
	ptrButtons[2].type = SHIFT_BUTTON_INDEX;
	
	// Setup the ports as input
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		// Set some default values
		ptrButtons[i].count = 0;
		ptrButtons[i].event_flag = false;
		
		ptrButtons[i].current_state = Button_Read(ptrButtons[i]);
		ptrButtons[i].last_state = ptrButtons[i].current_state == BUTTON_STATE_PRESSED ? BUTTON_STATE_RELEASED : BUTTON_STATE_PRESSED;
	}
}

void Button_Apply_Settings(kntrl9_t *ptrKntrl9)
{
	/*
		for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
		{
			//ptrKntrl9->buttons[button_index].ptrSettings = &(ptrKntrl9->mode_settings.button_settings[button_index]);
		}
	*/
	
	// TODO The idea was to use a pointer to settings (see above). That somehow doesn't work. See if that can be fixed and remove this.
	for(uint8_t button_index = 0; button_index < NUM_BUTTONS; button_index++)
	{
		ptrKntrl9->buttons[button_index].midi_channel = ptrKntrl9->mode_settings.button_settings[button_index].cc_channel;
		ptrKntrl9->buttons[button_index].midi_cc_identifier = ptrKntrl9->mode_settings.button_settings[button_index].cc_id;
	}
}

bool Button_All_Buttons_Down(button_t* ptrButtons)
{
	return ptrButtons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED 
		&& ptrButtons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED
		&& ptrButtons[LEFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED;
}

uint8_t Button_Read(button_t button)
{
	return HAL_ReadButton(button.address);
}

static inline void Button_Update_State(button_t* button)
{
	// Read value
	uint8_t new_state = Button_Read(*button);
	
	// Check if button acquired a new different state
	if (new_state != button->current_state) 
	{
		// Button state is about to be changed, increase counter
		button->count++;
		
		if (button->count >= 4) 
		{
			// The button has not bounced for four checks, change state
			button->current_state = new_state;
			button->count = 0;
			button->event_flag = true;
		}
	} 
	else 
	{
		// Reset counter
		button->count = 0;
	}
}

bool Button_Shift_Is_Pressed(button_t *ptrButtons)
{
	Button_Update_State(&ptrButtons[SHIFT_BUTTON_INDEX]);
	
	return ptrButtons[SHIFT_BUTTON_INDEX].current_state == BUTTON_STATE_PRESSED;
}

void Button_Update_States(button_t* ptrButtons)
{
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		Button_Update_State(&ptrButtons[i]);
	}
}

/* Tests all buttons and displays a light when pressed */
void Button_Test(button_t *ptrButtons)
{
	for(;;)
	{
		for(int i = 0; i < NUM_BUTTONS; i++)
		{
			if(Button_Read(ptrButtons[i]))
			{
				LedManager_Set_Color(0, i, 128, 0, 0, true);
			}
			else
			{
				LedManager_Set_Color(0, i, 0, 0, 0, true);
			}
		}
	}
}