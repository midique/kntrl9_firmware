/*
 * Leds.h
 *
 * Created: 7/18/2020 20:11:02
 *  Author: Koen
 */ 


#ifndef LEDS_KOEN_H_
#define LEDS_KOEN_H_

#include "light_ws2812.h"
#include "Settings.h"
#include <LUFA/Platform/Platform.h>

struct cRGB led[NUM_LEDS];
struct cRGB led_raw[NUM_LEDS];

extern color_ratio_t color_ratio;
extern color_ratio_t default_color_ratio;
extern color_ratio_t color_ratio_eeprom;

extern bool blink_enabled;
uint16_t blink_delay;
uint16_t blink_timer_counter;
uint8_t blink_counter;
bool blink_last_value;
struct cRGB blink_color;
uint8_t blink_limit;
struct cRGB blink_led[NUM_LEDS];

uint8_t progress;
extern bool progress_enabled; 

void Leds_Init(void);
void setChannelColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, color_ratio_t color_ratio);
void Leds_PlayIntro();
void LedProgress(uint8_t progress, uint8_t channel);
void LedResetAll(uint8_t channel);
void UpdateColorRatio(color_ratio_t color_ratio);
void Leds_Blink_All_Start(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay);
void Leds_Blink_Stop();
void Leds_Handle(uint8_t frequency);

#endif /* LEDS_KOEN_H_ */