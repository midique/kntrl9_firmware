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
#include "../Main.h"
#include "../Knobs.h"
#include "../Button.h"
#include "../Settings/Settings.h"
#include "Mode_Ableton.h"
#include "Mode_Manual.h"
#include "Mode_Ableton_Identifying.h"
#include "Mode_ModeSelection.h"
#include <stdbool.h>

extern uint8_t enabled_modes;

#endif /* MODES_H_ */