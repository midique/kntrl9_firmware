/*
 * State.h
 *
 * Created: 8/1/2020 07:10:19
 *  Author: Koen
 */ 


#ifndef STATE_H_
#define STATE_H_

#include <stdint.h>

#define STATE_NORMAL 0
#define STATE_CALIBRATION 1
#define STATE_ENTER_CALIBRATION 2
#define STATE_BOOTING 3

uint8_t state;

void State_Init();

#endif /* STATE_H_ */