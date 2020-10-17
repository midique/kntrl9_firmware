/*
 * Modes.h
 *
 * Created: 8/1/2020 07:23:47
 *  Author: Koen
 */ 


#ifndef MODES_H_
#define MODES_H_

#define MODE_INDEX_MANUAL_1 1
#define MODE_INDEX_MANUAL_2 2
#define MODE_INDEX_MANUAL_3 3
#define MODE_INDEX_MANUAL_4 4
#define MODE_INDEX_ABLETON 5

#include "../Channel.h"
#include "../Knobs.h"
#include "../Button.h"
#include "Mode_Ableton.h"
#include "Mode_Manual.h"
#include <stdbool.h>

extern uint8_t enabled_modes;

extern uint8_t current_mode;

uint8_t selected_mode_index;

extern uint8_t mode_index;

extern void (*_mode_handle_knob)(knob_t *, bool, uint16_t);
extern void (*_mode_handle_button_press)(button_t);
extern void (*_mode_handle_button_release)(button_t);
extern void (*_mode_handle_sysex)(uint8_t*);

void Mode_Init(uint8_t mode);
void Handle_Sysex(uint8_t *ptrBuffer);
void Mode_Switch(uint8_t mode);
void Mode_Handle_Knob(knob_t *ptrKnob, bool shift_pressed, uint16_t value);
void Mode_Handle_Button_Press(button_t button, bool shift_pressed);
void Mode_Handle_Button_Release(button_t button, bool shift_pressed);
void Mode_Handle_Sysex(uint8_t* sysex_buffer);
void Mode_Move_Index(int8_t direction);

#endif /* MODES_H_ */