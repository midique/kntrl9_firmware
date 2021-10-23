/*
 * Modes.h
 *
 * Created: 8/1/2020 07:23:47
 *  Author: Koen
 */ 


#ifndef MODES_H_
#define MODES_H_

#define MODE_INDEX_MANUAL_0 0
#define MODE_INDEX_MANUAL_1 1
#define MODE_INDEX_MANUAL_2 2
#define MODE_INDEX_MANUAL_3 3
#define MODE_INDEX_MANUAL_4 4
#define MODE_INDEX_ABLETON 5

#include "../Track.h"
#include "../Knobs.h"
#include "../Button.h"
#include "../Settings/Settings.h"
#include "Mode_Ableton.h"
#include "Mode_Manual.h"
#include <stdbool.h>

extern uint8_t enabled_modes;

extern void (*_mode_handle_knob)(knob_t *, uint16_t);
extern void (*_mode_handle_button_press)(button_t);
extern void (*_mode_handle_button_release)(button_t);
extern void (*_mode_handle_sysex)(kntrl9_t *, uint8_t*);
extern void (*_mode_handle_cc)(kntrl9_t *, uint8_t, uint8_t, uint8_t, uint8_t);

void Mode_Init(kntrl9_t *ptrKntrl9);
void Handle_Sysex(uint8_t *ptrBuffer);
void Mode_Handle_Knob(knob_t *ptrKnob, uint16_t value);
void Mode_Handle_Button_Press(kntrl9_t *ptrKntrl9, button_t button);
void Mode_Handle_Button_Release(kntrl9_t *ptrKntrl9, button_t button);
void Mode_Handle_Sysex(kntrl9_t *ptrKntrl9, uint8_t *ptrBuffer);
void Mode_Move_Index(kntrl9_t *ptrKntrl9, int8_t direction);
void Mode_Handle_CC(kntrl9_t *ptrKntrl9, uint8_t ev, uint8_t data1, uint8_t data2, uint8_t data3);

#endif /* MODES_H_ */