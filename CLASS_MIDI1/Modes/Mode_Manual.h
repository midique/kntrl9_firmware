/*
 * Mode_Manual.h
 *
 * Created: 8/1/2020 08:57:53
 *  Author: Koen
 */ 


#ifndef MODE_MANUAL_H_
#define MODE_MANUAL_H_

#include "../MIDI.h"
#include "../Knobs.h"
#include "../Button.h"

void mode_manual_handle_knob(knob_t *, bool, uint16_t);
void mode_manual_handle_button_press(button_t);
void mode_manual_handle_button_release(button_t);
void mode_manual_handle_sysex(uint8_t* ptrBuffer);
void mode_manual_init(uint8_t mode_index);

#endif /* MODE_MANUAL_H_ */