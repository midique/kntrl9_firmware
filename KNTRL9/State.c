/*
 * State.c
 *
 * Created: 8/1/2020 07:10:07
 *  Author: Koen
 */ 

#include "State.h"

void State_Init(kntrl9_t *ptrKntrl9)
{
	ptrKntrl9->state = STATE_BOOTING;
}