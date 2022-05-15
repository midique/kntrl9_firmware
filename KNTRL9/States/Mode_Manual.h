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

void mode_manual_handle_knob(kntrl9_t *, knob_t *, uint16_t);
void mode_manual_handle_button_press(kntrl9_t *, button_t *);
void mode_manual_handle_button_release(kntrl9_t *, button_t *);
void mode_manual_handle_sysex(kntrl9_t *, uint8_t*);
void mode_manual_handle_cc(kntrl9_t *, uint8_t, uint8_t, uint8_t, uint8_t);
void mode_manual_init(kntrl9_t *);

#endif /* MODE_MANUAL_H_ */