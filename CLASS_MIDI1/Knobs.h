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

// The diff that triggers a knob change (+/-)
#define DIFF_THRESHOLD 2

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include <stdbool.h>
#include "KNTRL9.h"

void Knobs_Init(void);
uint16_t knob_read();
void setKnobAddress(knob_t *knob, uint8_t channel_number, uint8_t control_number);
uint16_t GetKnobValue(knob_t *knob, uint8_t row_index, uint8_t track_index, uint16_t max);
uint16_t GetLinearValue(uint16_t logaritmic_value, uint16_t max);

#endif /* KNOBS_H_ */