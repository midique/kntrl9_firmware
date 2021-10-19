/*
 * KNTRL9MK2.h
 *
 * Created: 6/14/2021 11:58:14 AM
 *  Author: Koen
 */ 


#ifndef HAL_H_
#define HAL_H_

#define MUX_ADDR_0 0b100011; // ADC11
#define MUX_ADDR_1 0b100100; // ADC12
#define MUX_ADDR_2 0b100101; // ADC13
#define MUX_ADDR_3 0b000000; // ADC0
#define MUX_ADDR_MASTER 0b000001; // ADC1

#define Y0 0b00000000
#define Y1 0b00000001
#define Y2 0b00000010
#define Y3 0b00000011
#define Y4 0b00000100
#define Y5 0b00000101
#define Y6 0b00000110
#define Y7 0b00000111

#include <stdint.h>
#include <avr/builtins.h>
#include <avr/io.h>
#include <avr/wdt.h>
#include <avr/power.h>
#include <avr/interrupt.h>
#include <util/delay.h>

void HAL_Init(void);
uint16_t HAL_ReadValue(uint8_t track_index, uint8_t row_index);

#endif /* HAL_H_ */