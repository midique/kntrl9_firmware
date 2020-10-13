/*
 * Button.c
 *
 * Created: 7/11/2020 14:43:10
 *  Author: Koen
 */ 

#include "Button.h"

void Button_Init(button_t* ptrButtons)
{
	ptrButtons[0].address = PINB6;
	ptrButtons[0].port = 'B';
	ptrButtons[0].midi_cc_identifier = LEFT_BUTTON_CC_IDENTIFIER;
	ptrButtons[0].type = LEFT_BUTTON_INDEX;
	
	ptrButtons[1].address = PINB5;
	ptrButtons[1].port = 'B';
	ptrButtons[1].midi_cc_identifier = RIGHT_BUTTON_CC_IDENTIFIER;
	ptrButtons[1].type = RIGHT_BUTTON_INDEX;
	
	ptrButtons[2].address = PIND4;
	ptrButtons[2].midi_cc_identifier = -1;
	ptrButtons[2].port = 'D';
	ptrButtons[2].type = SHIFT_BUTTON_INDEX;
	
	// Setup the ports as input
	for(uint8_t i = 0; i < NUM_BUTTONS; i++)
	{
		// Set some default values
		ptrButtons[i].count = 0;
		ptrButtons[i].midi_channel = LIVE_MIDI_CHANNEL;
		ptrButtons[i].event_flag = false;

		// Set the buttons as input
		switch(ptrButtons[i].port)
		{
			case 'D':
				DDRD &= ~(1 << ptrButtons[i].address);
				break;
			default:
				DDRB &= ~(1 << ptrButtons[i].address);
				break;
		}
			
		ptrButtons[i].current_state = Button_Read(ptrButtons[i]);
		ptrButtons[i].last_state = ptrButtons[i].current_state == BUTTON_STATE_PRESSED ? BUTTON_STATE_RELEASED : BUTTON_STATE_PRESSED;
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
	switch(button.port)
	{
		case 'D':
			return (PIND & (1 << button.address)) == 0 ? BUTTON_STATE_PRESSED : BUTTON_STATE_RELEASED;
		default:
			return (PINB & (1 << button.address)) == 0 ? BUTTON_STATE_PRESSED : BUTTON_STATE_RELEASED;
	}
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