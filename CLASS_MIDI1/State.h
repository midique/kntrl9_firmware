/*
 * State.h
 *
 * Created: 8/1/2020 07:10:19
 *  Author: Koen
 */ 


#ifndef STATE_H_
#define STATE_H_

#include <stdint.h>
#include "KNTRL9.h"

#define STATE_NORMAL 0
#define STATE_BOOTING 1
#define STATE_IDENTIFYING 2

void State_Init();

#endif /* STATE_H_ */