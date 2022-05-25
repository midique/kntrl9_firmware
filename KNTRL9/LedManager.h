/*
 * Leds.h
 *
 * Created: 7/18/2020 20:11:02
 *  Author: Koen
 */ 


#ifndef LEDS_KOEN_H_
#define LEDS_KOEN_H_

#include <math.h>
#include "light_ws2812.h"
#include "Settings/Settings.h"
#include <LUFA/Platform/Platform.h>

#define PI 3.141592654

#define LED_TASK_PROGRESS 0

#define LED_PRIORITY_HIGH 10
#define LED_PRIORITY_MEDIUM 5
#define LED_PRIORITY_LOW 1

// All LEDs on in full brightness is 9 x 52.5mA = 472,5?mA. We want to keep it under 300mA. So, for now, we'll just half it.
// It's recommended to make this into something smarter but in this phase this will suffice.
// EDIT: After testing, a value of 8 seems to create the most realistic colors that are still bright enough
#define LED_FRACTION 8

// The led values as set by the user/program. Before applying brightness. 
struct cRGB leds[NUM_LEDS];

// The actual leds that will be sent to the LEDs
struct cRGB raw_leds[NUM_LEDS];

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

void Leds_Init(uint8_t brightness);

void LedManager_Set_Color(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, bool disable_rest);
void LedManager_Set_ColorIndex(uint8_t bank, uint8_t ch, uint8_t color_index, bool disable_rest);
void LedManager_Set_AbletonColorIndex(uint8_t bank, uint8_t ch, uint8_t color_index, bool disable_rest);

void LedManager_Blink(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay);
void Leds_PlayIntro(uint16_t steps, uint16_t delay);
void LedManager_Set_Progress(uint8_t progress, uint8_t channel);
void LedManager_ResetAll(uint8_t channel);
void LedManager_Display_Number(uint8_t r, uint8_t g, uint8_t b, uint8_t number, uint16_t delay);
void LedManager_Display_Error(uint8_t number, uint16_t min_display_time);

void Leds_Blink_All_Start(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay);
void Leds_Blink_Stop();
void Leds_Handle(uint8_t frequency);

void LedManager_Update();

void Leds_FadeToSettingColors(uint16_t steps, uint16_t delay, mode_settings_t *ptrModeSettings);
void Leds_DisplaySettings(mode_settings_t *ptrModeSettings);

uint16_t LedManager_Compress(uint8_t red, uint8_t green, uint8_t blue);
void LedManager_Decompress(uint16_t color_value, uint8_t *red, uint8_t *green, uint8_t *blue);

/*
Sets the brightness of the LEDs. 
brightness:
	A value between 0-127
*/
void LedManager_SetBrightness(uint8_t brightness);

#endif /* LEDS_KOEN_H_ */