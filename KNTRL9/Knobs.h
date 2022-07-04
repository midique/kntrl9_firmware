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

#define HISTORY_SIZE 12 /**< The size of the history that will be tracked per knob. If this value is > 1, a moving average will be used over this amount of values. When this value is 1, the values will be sent directly. */

// The diff that triggers a knob change (+/-) when using "moving" average
#define KNOB_MOVING_AVERAGE_DIFF_THRESHOLD 2.8

// The diff that triggers a knob change (+/-) - OLD PCB: 6, NEW PCB: 3
#define KNOB_DIFF_THRESHOLD 3

// The diff that is considered an outlier
#define KNOB_DIFF_OUTLIER 30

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

void Knobs_Init(kntrl9_t *ptrKntrl9);
void Knobs_Set_Address(knob_t *knob, uint8_t channel_number, uint8_t control_number);
void Knobs_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(kntrl9_t*, knob_t*, uint16_t));
void Knobs_Apply_Settings(kntrl9_t *ptrKntrl9);
void Knobs_ResetReadings(knob_t *ptrKnob, float newValue);

#endif /* KNOBS_H_ */