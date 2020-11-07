/*
 * Track.h
 *
 * Created: 23/04/2020 13:36:01
 *  Author: Koen
 */ 


#ifndef TRACK_H_
#define TRACK_H_


#include <stdint.h>
#include <stdbool.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "Settings/Settings.h"
#include "Knobs.h"

typedef struct
		{
			// The number of the track (0-NUM_TRACKS-1)
			uint8_t number;
			// The knobs on this track
			knob_t knobs[3];
		} track_t;
		
track_t tracks[NUM_TRACKS];
		
void Track_Init(track_t* ptrTracks, mode_settings_t mode_settings);
uint8_t Track_GetADCAddress(uint8_t track_number);
uint8_t Track_GetMasterAddress(uint8_t track_number);
void Track_Select(track_t *track);

#endif /* TRACK_H_ */