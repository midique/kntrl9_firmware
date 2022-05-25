/*
 * Mode_ModeSelection.h
 *
 * Created: 28.10.2021 14:37:59
 *  Author: Koen
 */ 


#ifndef MODE_MODESELECTION_H_
#define MODE_MODESELECTION_H_

#include "../MIDI.h"
#include "../Knobs.h"
#include "../Button.h"

void mode_modeselection_handle_knob(kntrl9_t *ptrKntrl9, knob_t *ptrKnob, uint16_t val);
void mode_modeselection_button_press(kntrl9_t *ptrKntrl9, button_t *ptrButton);
void mode_modeselection_button_release(kntrl9_t *ptrKntrl9, button_t *ptrButton);
void mode_modeselection_handle_sysex(kntrl9_t *, uint8_t*);
void mode_modeselection_handle_cc(kntrl9_t *, uint8_t, uint8_t, uint8_t, uint8_t);
void mode_modeselection_init(kntrl9_t *ptrKntrl9);
void Mode_Set_Template(kntrl9_t *ptrKntrl9, uint8_t template_index);

#endif /* MODE_MODESELECTION_H_ */