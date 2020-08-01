/*
* Leds.c
*
* Created: 7/18/2020 20:13:07
*  Author: Koen
*/

#include "Leds.h"

bool blink_enabled = false;
bool progress_enabled = false;

void Leds_Init(void)
{
	ws2812_setleds(led, 9);
}

void UpdateColorRatio(color_ratio_t color_ratio)
{
	// All LEDs on in full brightness is 9 x 52.5mA = 472,5?mA. We want to keep it under 300mA. So, for now, we'll just half it.
	// It's recommended to make this into something smarter but in this phase this will suffice.
	uint8_t factor = 2;
	
	for(int ch = 0; ch < NUM_LEDS; ch++)
	{
		// Next thing to take into account is color ratio
		led[ch].r = (uint8_t)(led_raw[ch].r * color_ratio.red);
		led[ch].g = (uint8_t)(led_raw[ch].g * color_ratio.green);
		led[ch].b = (uint8_t)(led_raw[ch].b * color_ratio.blue);
	}
	
	ws2812_setleds(led, 9);
}

void setChannelColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, color_ratio_t color_ratio)
{
	// All LEDs on in full brightness is 9 x 52.5mA = 472,5?mA. We want to keep it under 300mA. So, for now, we'll just half it.
	// It's recommended to make this into something smarter but in this phase this will suffice.
	uint8_t factor = 2;
	
	// Next thing to take into account is color ratio
	ch = 8 - ch;
	led[ch].r = (uint8_t)(r * color_ratio.red);
	led[ch].g = (uint8_t)(g * color_ratio.green);
	led[ch].b = (uint8_t)(b * color_ratio.blue);
	
	// Keep a copy of the raw values as well
	led_raw[ch].r = r;
	led_raw[ch].g = g;
	led_raw[ch].b = b;
	ws2812_setleds(led, NUM_LEDS);
}

void LedResetAll(uint8_t channel)
{
	for(int i=0; i < NUM_LEDS; i++)
	{
		setChannelColor(channel, i, 0, 0, 0, global_settings.color_ratio);
	}
}

void LedProgress(uint8_t progress, uint8_t channel)
{
	for (uint8_t i = 0; i < NUM_CHANNELS; i++)
	{
		if(progress >= i)
		{
			setChannelColor(0, i, 128, 128, 128, global_settings.color_ratio);
		}
		else
		{
			setChannelColor(0, i, 0, 0, 0, global_settings.color_ratio);
		}
	}
}

void Leds_Handle(uint8_t frequency)
{
	if(!blink_enabled)
	{
		return;
	}
	
	if(blink_enabled)
	{	
		if(blink_counter > blink_limit)
		{
			Leds_Blink_Stop();
			return;
		}
	
		// Time has come to change blink state
		if(blink_timer_counter * frequency >= blink_delay)
		{
			if(blink_last_value)
			{
				blink_counter++;

				// Was on, now off
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					blink_led[i].r = 0;
					blink_led[i].g = 0;
					blink_led[i].b = 0;
				}
				
				ws2812_setleds(blink_led, NUM_LEDS);

				blink_last_value = false;
			}
			else
			{
				// Was off, now on
				for(uint8_t i = 0; i < NUM_LEDS; i++)
				{
					blink_led[i].r = blink_color.r;
					blink_led[i].g = blink_color.g;
					blink_led[i].b = blink_color.b;
				}
				
				ws2812_setleds(blink_led, NUM_LEDS);
				
				blink_last_value = true;
			}
			
			blink_timer_counter = 0;
		}
		else
		{
			blink_timer_counter++;
		}
	}
}

void Leds_Blink_All_Start(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay)
{
	//if (!blink_enabled)
	//{
		blink_delay = delay;
		blink_color.r = r;
		blink_color.g = g;
		blink_color.b = b;
		
		blink_limit = times;
		
		blink_enabled =  true;
	//}
}

void Leds_Blink_Stop()
{
	blink_enabled = false;
	
	ws2812_setleds(led, NUM_LEDS);
}

void Leds_PlayIntro()
{
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		led[i].r = 0;
		led[i].g = 0;
		led[i].b = 0;
	}

	ws2812_setleds(led, 9);

	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			if(l == i)
			{
				led[8-l].r = 128;
				led[8-l].g = 128;
				led[8-l].b = 128;
			}
			else
			{
				led[8-l].r = 0;
				led[8-l].g = 0;
				led[8-l].b = 0;
			}
		}
		ws2812_setleds(led, 9);
		Delay_MS(50);
	}
	
	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			if(l == i)
			{
				led[l].r = 128;
				led[l].g = 128;
				led[l].b = 128;
			}
			else
			{
				led[l].r = 0;
				led[l].g = 0;
				led[l].b = 0;
			}
		}
		ws2812_setleds(led, 9);
		Delay_MS(50);
	}
	
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		led[8-i].r = 0;
		led[8-i].g = 0;
		led[8-i].b = 0;
		ws2812_setleds(led, 9);
		Delay_MS(5);
	}
}