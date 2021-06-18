/*
* Leds.c
*
* Created: 7/18/2020 20:13:07
*  Author: Koen
*/

#include "LedManager.h"

bool blink_enabled = false;
bool progress_enabled = false;

//led_task_t *main_led_task = NULL;

void Leds_Init(void)
{
	ws2812_setleds(led, NUM_LEDS);
}

void LedManager_Set_Color(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, bool exclusive)
{
	// Next thing to take into account is color ratio
	ch = NUM_LEDS - 1 - ch;
	led[ch].r = (uint8_t)r / LED_FRACTION;
	led[ch].g = (uint8_t)g / LED_FRACTION;
	led[ch].b = (uint8_t)b / LED_FRACTION;
	
	// Keep a copy of the raw values as well
	led_raw[ch].r = r / LED_FRACTION;
	led_raw[ch].g = g / LED_FRACTION;
	led_raw[ch].b = b / LED_FRACTION;
	
	if(exclusive)
	{
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			if(i != ch)
			{
				led[i].r = 0;
				led[i].g = 0;
				led[i].b = 0;
				
				// Keep a copy of the raw values as well
				led_raw[i].r = 0;
				led_raw[i].g = 0;
				led_raw[i].b = 0;
			}
		}
	}
	
	ws2812_setleds(led, NUM_LEDS);
	
	//Delay_MS(250);
}

void LedManager_ResetAll(uint8_t channel)
{
	for(int i=0; i < NUM_LEDS; i++)
	{
		LedManager_Set_Color(channel, i, 0, 0, 0, false);
	}
}

void LedManager_Set_Progress(uint8_t progress, uint8_t channel)
{
	//struct cRGB green;
	//green.r = 0;
	//green.g = 128;
	//green.b = 0;
	
	//led_task_t task = {
	//.colors = green;
	//.duration = 0; // Until something else comes up
	//.led_task_type = LED_TASK_PROGRESS;
	//.priority = LED_PRIORITY_HIGH;
	//};
	//
	//_Leds_Add_Task(&task);
	
	for (uint8_t i = 0; i < NUM_TRACKS; i++)
	{
		if(progress >= i)
		{
			LedManager_Set_Color(0, i, 128, 128, 128, false);
		}
		else
		{
			LedManager_Set_Color(0, i, 0, 0, 0, false);
		}
	}
}

/* Compress the RGB color into 16 bits as follows:
Red: 5 bits
Green: 6 bits
Blue: 5 bits
Ignores the least significant bits

So: 0brrrrrggggggbbbbb
*/
uint16_t LedManager_Compress(uint8_t red, uint8_t green, uint8_t blue)
{
	return (red & 0b11111000) << 8 | (green & 11111100) << 3 | (blue & 0b11111000) >> 3;
}

void LedManager_Decompress(uint16_t color_value, uint8_t *red, uint8_t *green, uint8_t *blue)
{
	*red = ((color_value & 0b1111100000000000) >> 11) * 8;
	*green = ((color_value & 0b0000011111100000) >> 5) * 4;
	*blue = (color_value & 0b0000000000011111) * 8;
}

//void _Leds_Add_Task(led_task_t *task, led_task_t *to)
//{
//if(!to)
//{
//// No tasks. Assign this one to the main led task
//to = task;
//return;
//}
//
//if(to->priority < task->priority)
//{
//// This one has higher priority, replace main task with this one
//led_task_t* temp = to;
//
//main_led_task = task;
//
//task.next_task = temp;
//}
//else
//{
//_Leds_Add_Task(&task, &to->next_task)
//}
//}
//
//led_task_t _Leds_Get_Task(led_task_t *task)
//{
//
//}

void Leds_Handle(uint8_t frequency)
{
	//if(main_led_task == NULL)
	//{
	//return;
	//}
	
	//_Leds_Get_Task()
	//
	//switch(main_led_task.led_task_type)
	//{
	//
	//}
	//
	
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
					blink_led[i].r = led[i].r;
					blink_led[i].g = led[i].g;
					blink_led[i].b = led[i].b;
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

void LedManager_Display_Number(uint8_t r, uint8_t g, uint8_t b, uint8_t number, uint16_t delay)
{
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		led[i].r = r * (number & 1);
		led[i].g = g * (number & 1);
		led[i].b = b * (number & 1);
		
		number = number >> 1;
		
		ws2812_setleds(led, NUM_LEDS);
	}
	
	Delay_MS(delay);
	
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		led[i].r = 0;
		led[i].g = 0;
		led[i].b = 0;
		ws2812_setleds(led, NUM_LEDS);
	}
}

void LedManager_Blink(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay)
{
	for(int i = 0; i < times; i++)
	{
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			led[i].r = r;
			led[i].g = g;
			led[i].b = b;
			ws2812_setleds(led, NUM_LEDS);
		}
		
		Delay_MS(delay);
		
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			led[i].r = 0;
			led[i].g = 0;
			led[i].b = 0;
			ws2812_setleds(led, NUM_LEDS);
		}
		
		Delay_MS(delay);
	}
}

void Leds_Blink_All_Start(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay)
{
	//if (!blink_enabled)
	//{
	//blink_delay = delay;
	//blink_color.r = r;
	//blink_color.g = g;
	//blink_color.b = b;
	//
	//blink_limit = times;
	//
	//blink_enabled =  true;
	//}
}

void Leds_Blink_Stop()
{
	blink_enabled = false;
	
	ws2812_setleds(led, NUM_LEDS);
}

void Leds_Play_Christmas()
{
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		led[i].r = 0;
		led[i].g = 0;
		led[i].b = 0;
	}
	
	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
				led[8-l].r = rand() % 128;
				led[8-l].g = rand() % 128;
				led[8-l].b = rand() % 128;
		}

		ws2812_setleds(led, 9);
		Delay_MS(400);
	}
}

void Leds_PlayIntro()
{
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