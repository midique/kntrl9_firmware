/*
 * Calibration.h
 *
 * Created: 7/18/2020 20:22:35
 *  Author: Koen
 */ 


#ifndef CALIBRATION_H_
#define CALIBRATION_H_

#include "Channel.h"
#include "Knobs.h"
#include "Button.h"
#include "LedManager.h"
#include "light_ws2812.h"

void UpdateLeds();

void CalibrateLeds(channel_t* ptrChannel, color_ratio_t *color_ratio);
void CalibrateLed(knob_t *ptrKnob, uint8_t color_index, color_ratio_t *color_ratio);

#endif /* CALIBRATION_H_ */