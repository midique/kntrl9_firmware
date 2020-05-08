/*
 * functions.h
 *
 * Created: 06/05/2020 12:55:08
 *  Author: Koen
 */ 


#ifndef FUNCTIONS_H_
#define FUNCTIONS_H_

#include <stdbool.h>
#include <stdint.h>

enum CC_log_t {
	CC_LOG_STRING = 0xB8,
	CC_LOG_SYSEX = 0xB3,
	CC_LOG_OTHER = 0xB0,
	};

bool compareMidiMessage(uint8_t *a, uint8_t *b, int n);


#endif /* FUNCTIONS_H_ */