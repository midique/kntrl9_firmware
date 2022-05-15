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


/*
TODO This should be an array but for some reason the controller crashed. For now use this switch.
*/
uint32_t LedManager_GetAbletonColor(uint8_t index)
{
	switch (index)
	{
		case 0: return 0;
		case 1: return 13013643;
		case 2: return 16725558;
		case 3: return 15597486;
		case 4: return 14837594;
		case 5: return 12026454;
		case 6: return 16249980;
		case 7: return 13872497;
		case 8: return 10056267;
		case 9: return 8912743;
		case 10: return 8237133;
		case 11: return 8754719;
		case 12: return 2490280;
		case 13: return 13958625;
		case 14: return 6094824;
		case 15: return 2319236;
		case 16: return 32192;
		case 17: return 11442405;
		case 18: return 3101346;
		case 19: return 1716118;
		case 20: return 12558270;
		case 21: return 11958214;
		case 22: return 15029152;
		case 23: return 13381230;
		case 24: return 12349846;
		case 25: return 5480241;
		case 26: return 695438;
		case 27: return 8623052;
		case 28: return 6441901;
		case 29: return 8092539;
		case 30: return 3947580;
		case 31: return 12565097;
		case 32: return 10927616;
		case 33: return 4047616;
		case 34: return 49071;
		case 35: return 1090798;
		case 36: return 5538020;
		case 37: return 8940772;
		case 38: return 10701741;
		case 39: return 16149507;
		case 40: return 12581632;
		case 41: return 1769263;
		case 42: return 10208397;
		case 43: return 1698303;
		case 44: return 9611263;
		case 45: return 10851765;
		case 46: return 14183652;
		case 47: return 16726484;
		case 48: return 16753961;
		case 49: return 16773172;
		case 50: return 14402304;
		case 51: return 13408551;
		case 52: return 8962746;
		case 53: return 8758722;
		case 54: return 10204100;
		case 55: return 10060650;
		case 56: return 16749734;
		case 57: return 16753524;
		case 58: return 13821080;
		case 59: return 12243060;
		case 60: return 11119017;
		case 61: return 13496824;
		case 62: return 12173795;
		case 63: return 13482980;
		case 64: return 13684944;
		case 65: return 15064289;
		case 66: return 11481907;
		case 67: return 7491393;
		case 68: return 11096369;
		case 69: return 16777215;
		case 70: return 9160191;
		default: return 0;
	}
}

/*
TODO This should be an array but for some reason the controller crashed. For now use this switch.
*/
uint32_t LedManager_GetColor(uint8_t index)
{
	switch (index)
	{
		case 0: return 8388608;
		case 1: return 9109504;
		case 2: return 10824234;
		case 3: return 11674146;
		case 4: return 14423100;
		case 5: return 16711680;
		case 6: return 16737095;
		case 7: return 16744272;
		case 8: return 13458524;
		case 9: return 15761536;
		case 10: return 15308410;
		case 11: return 16416882;
		case 12: return 16752762;
		case 13: return 16729344;
		case 14: return 16747520;
		case 15: return 16753920;
		case 16: return 16766720;
		case 17: return 12092939;
		case 18: return 14329120;
		case 19: return 15657130;
		case 20: return 12433259;
		case 21: return 15787660;
		case 22: return 8421376;
		case 23: return 16776960;
		case 24: return 10145074;
		case 25: return 5597999;
		case 26: return 7048739;
		case 27: return 8190976;
		case 28: return 8388352;
		case 29: return 11403055;
		case 30: return 25600;
		case 31: return 32768;
		case 32: return 2263842;
		case 33: return 65280;
		case 34: return 3329330;
		case 35: return 9498256;
		case 36: return 10025880;
		case 37: return 9419919;
		case 38: return 64154;
		case 39: return 65407;
		case 40: return 3050327;
		case 41: return 6737322;
		case 42: return 3978097;
		case 43: return 2142890;
		case 44: return 3100495;
		case 45: return 32896;
		case 46: return 35723;
		case 47: return 65535;
		case 48: return 65535;
		case 49: return 14745599;
		case 50: return 52945;
		case 51: return 4251856;
		case 52: return 4772300;
		case 53: return 11529966;
		case 54: return 8388564;
		case 55: return 11591910;
		case 56: return 6266528;
		case 57: return 4620980;
		case 58: return 6591981;
		case 59: return 49151;
		case 60: return 2003199;
		case 61: return 11393254;
		case 62: return 8900331;
		case 63: return 8900346;
		case 64: return 1644912;
		case 65: return 128;
		case 66: return 139;
		case 67: return 205;
		case 68: return 255;
		case 69: return 267920;
		case 70: return 9055202;
		case 71: return 4915330;
		case 72: return 4734347;
		case 73: return 6970061;
		case 74: return 8087790;
		case 75: return 9662683;
		case 76: return 9109643;
		case 77: return 9699539;
		case 78: return 10040012;
		case 79: return 12211667;
		case 80: return 8388736;
		case 81: return 14204888;
		case 82: return 14524637;
		case 83: return 15631086;
		case 84: return 16711935;
		case 85: return 14315734;
		case 86: return 13047173;
		case 87: return 14381203;
		case 88: return 16716947;
		case 89: return 16738740;
		case 90: return 16758465;
		case 91: return 16761035;
		case 92: return 16444375;
		case 93: return 16119260;
		case 94: return 16770244;
		case 95: return 16772045;
		case 96: return 16113331;
		case 97: return 16775388;
		case 98: return 16775885;
		case 99: return 16448210;
		case 100: return 16777184;
		case 101: return 9127187;
		case 102: return 10506797;
		case 103: return 13789470;
		case 104: return 13468991;
		case 105: return 16032864;
		case 106: return 14596231;
		case 107: return 13808780;
		case 108: return 12357519;
		case 109: return 16770229;
		case 110: return 16768685;
		case 111: return 16767673;
		case 112: return 16770273;
		case 113: return 16773365;
		case 114: return 16445670;
		case 115: return 0;
		case 116: return 6908265;
		case 117: return 8421504;
		case 118: return 11119017;
		case 119: return 12632256;
		case 120: return 13882323;
		case 121: return 14474460;
		case 122: return 16119285;
		case 123: return 16777215;
		default: return 16777215;
	}
}

void LedManager_Set_ColorIndex(uint8_t bank, uint8_t ch, uint8_t color_index, bool disable_rest)
{
	// uint32_t color = ableton_rgb_colors[data3 % 128];
	// TODO : use array (tried it but it crashes);
	uint32_t color = LedManager_GetColor(color_index);
	uint8_t r = (uint8_t)((color & 0xFF0000) >> 16);
	uint8_t g = (uint8_t)((color & 0x00FF00) >> 8);
	uint8_t b = (uint8_t)((color & 0x0000FF));
	
	LedManager_Set_Color(bank, ch, r / 2, g / 2, b / 2, disable_rest);
}

void LedManager_Set_AbletonColorIndex(uint8_t bank, uint8_t ch, uint8_t color_index, bool disable_rest)
{
	// uint32_t color = ableton_rgb_colors[data3 % 128];
	// TODO : use array (tried it but it crashes);
	uint32_t color = LedManager_GetAbletonColor(color_index);
	uint8_t r = (uint8_t)((color & 0xFF0000) >> 16);
	uint8_t g = (uint8_t)((color & 0x00FF00) >> 8);
	uint8_t b = (uint8_t)((color & 0x0000FF));
	
	LedManager_Set_Color(bank, ch, r / 2, g / 2, b / 2, disable_rest);
}

void LedManager_Set_Color(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, bool exclusive)
{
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
	
	for (uint8_t i = 0; i < NUM_LEDS; i++)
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

void LedManager_Display_Error(uint8_t number, uint16_t min_display_time)
{
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		led[i].r = 255 * (number & 1);
		led[i].g = 0;
		led[i].b = 0;
		
		number = number >> 1;
		
		ws2812_setleds(led, NUM_LEDS);
	}

	Delay_MS(min_display_time);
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

void Leds_SetPixel(uint8_t i, uint8_t r, uint8_t g, uint8_t b)
{
	led[NUM_LEDS-1-i].r = r;
	led[NUM_LEDS-1-i].g = g;
	led[NUM_LEDS-1-i].b = b;
}


void Leds_SetAll(uint8_t r, uint8_t g, uint8_t b)
{
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		led[i].r = r;
		led[i].g = g;
		led[i].b = b;
	}
	
	ws2812_setleds(led, 9);
}

enum rgb_values { red, green, blue };

float fract (float x) { return x - (uint16_t)x; }
float clamp (float v, float lo, float hi) { return (v<lo) ? lo : (v>hi) ? hi : v; }

float Cylon (float x, uint16_t t, uint16_t steps)
{
	float x2 = (float)t/(float)steps;
	return (1 - cos(clamp(x-x2, 0, 0.5) * 4 * PI)) / 2;
}

float Rise (float x, uint16_t t, uint16_t steps) {
	return ((1 - cos(x * 2 * PI)) / 2) * (float)t/(float)steps;
}

float Fill (float x, uint16_t t, uint16_t steps) {
	float result = ((1 - cos(x * 2 * PI)) / 2) * 5 * (float)t/(float)steps;
	return result >= 1.0 ? 1.0 : result;
}

float* FillToTarget (float x, uint16_t step, uint16_t steps, float* target_values, float* start_values) {
	static float rgb[3];

	float progress = (float)step/(float)steps;
	rgb[red] = start_values[red] + (target_values[red] - start_values[red]) * progress;
	rgb[green] = start_values[green] + (target_values[green] - start_values[green]) * progress;
	rgb[blue] = start_values[blue] + (target_values[blue] - start_values[blue]) * progress;
	
	return rgb;
}

void Leds_Sinus(uint16_t steps, uint16_t delay)
{
	for (uint16_t tint = 0; tint < steps; tint++)
	{
		for (int i = 0; i < NUM_LEDS; i++)
		{
			float x = (float)i/(float)NUM_LEDS;
			uint8_t value = Cylon(x, tint, steps) * 32;
			led[NUM_LEDS - 1 - i].r = value;
			led[NUM_LEDS - 1 - i].g = value;
			led[NUM_LEDS - 1 - i].b = value;
			ws2812_setleds(led, NUM_LEDS);
		}
		Delay_MS(delay);
	}
}

void Leds_Rise(uint16_t steps, uint16_t delay)
{
	// Step 1: Rise using sinus
	for (uint16_t step = 0; step < steps; step++)
	{
		for (int i = 0; i < NUM_LEDS; i++)
		{
			float x = (float)i/(float)NUM_LEDS;
			uint8_t value = Rise(x, step, steps) * 32;
			led[NUM_LEDS - 1 - i].r = value;
			led[NUM_LEDS - 1 - i].g = value;
			led[NUM_LEDS - 1 - i].b = value;
			ws2812_setleds(led, NUM_LEDS);
		}
		Delay_MS(delay);
	}
	
	// Step 2: All full brightness
	for (uint16_t step = 0; step < steps; step++)
	{
		for (int i = 0; i < NUM_LEDS; i++)
		{
			float x = (float)i/(float)NUM_LEDS;
			float last_value = Rise(x, steps, steps);
			
			float target_values[3];
			target_values[red] = 1.0;
			target_values[green] = 1.0;
			target_values[blue] = 1.0;
			
			float last_values[3];
			last_values[red] = last_value;
			last_values[green] = last_value;
			last_values[blue] = last_value;
			
			float *new_values = FillToTarget(i, step, steps, target_values, last_values);

			led[NUM_LEDS - 1 - i].r = new_values[red] * 32;
			led[NUM_LEDS - 1 - i].g = new_values[green] * 32;
			led[NUM_LEDS - 1 - i].b = new_values[blue] * 32;
			
			ws2812_setleds(led, NUM_LEDS);
		}
		Delay_MS(delay);
	}
}


void Leds_DisplaySettings(mode_settings_t *ptrModeSettings)
{
	for (int i = 0; i < NUM_LEDS; i++)
	{
		uint32_t color = LedManager_GetColor(ptrModeSettings->led_color_index[i]);
		uint8_t target_r = (uint8_t)((color & 0xFF0000) >> 16);
		uint8_t target_g = (uint8_t)((color & 0x00FF00) >> 8);
		uint8_t target_b = (uint8_t)((color & 0x0000FF));

		led[NUM_LEDS - 1 - i].r = (float)(target_r/8.0);
		led[NUM_LEDS - 1 - i].g = (float)(target_g/8.0);
		led[NUM_LEDS - 1 - i].b = (float)(target_b/8.0);
		
		ws2812_setleds(led, NUM_LEDS);
	}
}

void Leds_FadeToSettingColors(uint16_t steps, uint16_t delay, mode_settings_t *ptrModeSettings)
{
	// Step 3: Fade to colors
	for (uint16_t step = 0; step < steps; step++)
	{
		for (int i = 0; i < NUM_LEDS; i++)
		{
			float x = (float)i/(float)NUM_LEDS;
			float last_values[3];
			last_values[red] = 1.0;
			last_values[green] = 1.0;
			last_values[blue] = 1.0;

			uint32_t color = LedManager_GetColor(ptrModeSettings->led_color_index[i]);
			uint8_t target_r = (uint8_t)((color & 0xFF0000) >> 16);
			uint8_t target_g = (uint8_t)((color & 0x00FF00) >> 8);
			uint8_t target_b = (uint8_t)((color & 0x0000FF));

			float target_values[3];
			target_values[red] = (float)(target_r/255.0);
			target_values[green] = (float)(target_g/255.0);
			target_values[blue] = (float)(target_b/255.0);
			
			float *new_values = FillToTarget(i, step, steps, target_values, last_values);

			led[NUM_LEDS - 1 - i].r = new_values[red] * 32;
			led[NUM_LEDS - 1 - i].g = new_values[green] * 32;
			led[NUM_LEDS - 1 - i].b = new_values[blue] * 32;
			
			ws2812_setleds(led, NUM_LEDS);
		}
		Delay_MS(delay);
	}
}

void Leds_PlayIntro(uint16_t steps, uint16_t delay)
{
	Leds_Rise(steps, delay);
	return;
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