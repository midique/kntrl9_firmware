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
#include "LedManager.h"
#include "Settings/Settings.h"
#include "Knobs.h"
#include "Button.h"
#include "KNTRL9.h"

void Track_Init(kntrl9_t* kntrl9);
void Track_Select(track_t *track);
void Track_Apply_Settings(kntrl9_t *ptrKntrl9);

#endif /* TRACK_H_ */