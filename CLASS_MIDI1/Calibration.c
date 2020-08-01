/*
 * Calibration.c
 *
 * Created: 7/18/2020 20:24:04
 *  Author: Koen
 */ 

#include "Calibration.h"

void CalibrateLeds(channel_t* ptrChannel, color_ratio_t *color_ratio)
{
	CalibrateLed(&ptrChannel[0].knobs[0], 0, color_ratio);
	CalibrateLed(&ptrChannel[0].knobs[1], 1, color_ratio);
	CalibrateLed(&ptrChannel[0].knobs[2], 2, color_ratio);
}

void CalibrateLed(knob_t *ptrKnob, uint8_t color_index, color_ratio_t *color_ratio)
{
	// Read the value at the analog input with a max of 128
	uint16_t val = GetKnobValue(ptrKnob, 1024);

	double ratio = (double)val / 1024.0;
	
	if(ptrKnob->has_changed)
	{
		switch(color_index)
		{
			case 0:
			color_ratio->red = ratio;
			break;
			case 1:
			color_ratio->green = ratio;
			break;
			case 2:
			color_ratio->blue = ratio;
			break;
		}
		
		UpdateLeds(*color_ratio);

		ptrKnob->has_changed = false;
	}
}

void UpdateLeds(color_ratio_t color_ratio)
{
	UpdateColorRatio(color_ratio);
}