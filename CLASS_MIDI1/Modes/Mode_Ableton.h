/*
 * Mode_Ableton.h
 *
 * Created: 8/1/2020 07:37:13
 *  Author: Koen
 */ 


#ifndef MODE_ABLETON_H_
#define MODE_ABLETON_H_

#include "../MIDI.h"
#include "../Knobs.h"
#include "../Button.h"

void mode_ableton_handle_knob(knob_t *, bool, uint16_t);
void mode_ableton_handle_button_press(button_t);
void mode_ableton_handle_button_release(button_t);
void mode_ableton_handle_sysex(uint8_t* ptrBuffer);
void mode_ableton_init();

#endif /* MODE_ABLETON_H_ */