/*
 * Mode_Ableton_Identifying.h
 *
 * Created: 28.10.2021 14:00:50
 *  Author: Koen
 */ 


#ifndef MODE_ABLETON_IDENTIFYING_H_
#define MODE_ABLETON_IDENTIFYING_H_

#include "../MIDI.h"
#include "../Knobs.h"
#include "../Button.h"

void mode_ableton_init_handle_sysex(kntrl9_t *, uint8_t*);
void mode_ableton_init_handle_timer(kntrl9_t *);

#endif /* MODE_ABLETON_IDENTIFYING_H_ */