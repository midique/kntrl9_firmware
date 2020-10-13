/*
 * Button.h
 *
 * Created: 7/11/2020 14:41:21
 *  Author: Koen
 */ 


#ifndef BUTTON_H_
#define BUTTON_H_

#define BUTTON_STATE_RELEASED 0
#define BUTTON_STATE_PRESSED 1

#include <stdint.h>
#include <stdbool.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/power.h>
#include <avr/interrupt.h>

#include "Settings.h"

#define SHIFT_BUTTON_INDEX 2
#define RIGHT_BUTTON_INDEX 1
#define LEFT_BUTTON_INDEX 0

#define LEFT_BUTTON_CC_IDENTIFIER 69
#define RIGHT_BUTTON_CC_IDENTIFIER 70

typedef struct
{
	uint8_t address;
	uint8_t count;
	uint8_t current_state;
	uint8_t last_state;
	int8_t midi_cc_identifier;
	uint8_t midi_channel;
	char port;
	bool event_flag;
	uint8_t type;
} button_t;

/*
	Returns the new state, based on the current state of the button and whether it is currently pressed.
*/
uint8_t GetNewState(bool isPressed, button_t *button);
uint8_t Button_Read(button_t button);
void Button_Init(button_t* ptrButtons);
bool Button_All_Buttons_Down(button_t *ptrButtons);
bool Button_Shift_Is_Pressed(button_t *ptrButtons);
/*
Updates the state of all buttons
button_t* ptrButtons: pointer to the list of buttons
*/
void Button_Update_States(button_t* ptrButtons);

#endif /* BUTTON_H_ */