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

void mode_ableton_handle_knob(kntrl9_t *, knob_t *, uint16_t);
void mode_ableton_handle_button_press(kntrl9_t *, button_t*);
void mode_ableton_handle_button_release(kntrl9_t *, button_t*);
void mode_ableton_handle_sysex(kntrl9_t *, uint8_t*);
void mode_ableton_handle_cc(kntrl9_t *, uint8_t, uint8_t, uint8_t, uint8_t);
void mode_ableton_init(kntrl9_t *);

#endif /* MODE_ABLETON_H_ */