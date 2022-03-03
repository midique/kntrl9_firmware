/*
 * Knobs.h
 *
 * Created: 20/04/2020 15:32:50
 *  Author: Koen
 */ 

#ifndef KNOBS_H_
#define KNOBS_H_

#define MAX_VALUE   127
#define LED_PIN     6

#define FADERS_INDEX 3
#define MASTER_INDEX 4

// The diff that triggers a knob change (+/-)
#define KNOB_DIFF_THRESHOLD 5

// The diff that is considered an outlier
#define KNOB_DIFF_OUTLIER 20

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdbool.h>
#include "KNTRL9.h"
#include "HAL/KNTRL9MK2.h"

void Knobs_Init(void);
uint16_t knob_read();
void Knob_Set_Address(knob_t *knob, uint8_t channel_number, uint8_t control_number);
void Knob_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(knob_t*, uint16_t));


#endif /* KNOBS_H_ */