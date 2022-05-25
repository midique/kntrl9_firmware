/*
* Leds.c
*
* Created: 7/18/2020 20:13:07
*  Author: Koen
*/

#include "LedManager.h"

bool blink_enabled = false;
bool progress_enabled = false;
uint8_t led_brightness = 127;

//led_task_t *main_led_task = NULL;

// Accepts a value from 0-127
void Leds_Init(uint8_t brightness)
{
	LedManager_SetBrightness(brightness);
}

/*
TODO This should be an array but for some reason the controller crashed. For now use this switch.
*/
uint32_t LedManager_GetAbletonColor(uint8_t index)
{
	switch (index)
	{
		case 0: return 0x000000;
		case 1: return 0xC6928B;
		case 2: return 0xFF3636;
		case 3: return 0xEDFFAE;
		case 4: return 0xE2675A;
		case 5: return 0xB78256;
		case 6: return 0xF7F47C;
		case 7: return 0xD3AD71;
		case 8: return 0x99724B;
		case 9: return 0x87FF67;
		case 10: return 0x7DB04D;
		case 11: return 0x85961F;
		case 12: return 0x25FFA8;
		case 13: return 0xD4FDE1;
		case 14: return 0x5CFFE8;
		case 15: return 0x236384;
		case 16: return 0x007DC0;
		case 17: return 0xAE98E5;
		case 18: return 0x2F52A2;
		case 19: return 0x1A2F96;
		case 20: return 0xBF9FBE;
		case 21: return 0xB677C6;
		case 22: return 0xE553A0;
		case 23: return 0xCC2E6E;
		case 24: return 0xBC7196;
		case 25: return 0x539F31;
		case 26: return 0x0A9C8E;
		case 27: return 0x8393CC;
		case 28: return 0x624BAD;
		case 29: return 0x7B7B7B;
		case 30: return 0x111111;
		case 31: return 0xBFBA69;
		case 32: return 0xA6BE00;
		case 33: return 0x3DC300;
		case 34: return 0x00BFAF;
		case 35: return 0x10A4EE;
		case 36: return 0x5480E4;
		case 37: return 0x886CE4;
		case 38: return 0xA34BAD;
		case 39: return 0xF66C03;
		case 40: return 0xBFFB00;
		case 41: return 0x1AFF2F;
		case 42: return 0x9BC48D;
		case 43: return 0x19E9FF;
		case 44: return 0x92A7FF;
		case 45: return 0xA595B5;
		case 46: return 0xD86CE4;
		case 47: return 0xFF39D4;
		case 48: return 0xFFA529;
		case 49: return 0xFFF034;
		case 50: return 0xDBC300;
		case 51: return 0xCC9927;
		case 52: return 0x88C2BA;
		case 53: return 0x85A5C2;
		case 54: return 0x9BB3C4;
		case 55: return 0x99836A;
		case 56: return 0xFF94A6;
		case 57: return 0xFFA374;
		case 58: return 0xD2E498;
		case 59: return 0xBAD074;
		case 60: return 0xA9A9A9;
		case 61: return 0xCDF1F8;
		case 62: return 0xB9C1E3;
		case 63: return 0xCDBBE4;
		case 64: return 0xD0D0D0;
		case 65: return 0xE5DCE1;
		case 66: return 0xAF3333;
		case 67: return 0x724F41;
		case 68: return 0xA95131;
		case 69: return 0xFFFFFF;
		case 70: return 0x8BC5FF;
		default: return 0x000000;
	}
}

/*
TODO This should be an array but for some reason the controller crashed. For now use this switch.
*/
uint32_t LedManager_GetColor(uint8_t index)
{
	switch (index)
	{
		case 0: return 0x800000;
		case 1: return 0x8B0000;
		case 2: return 0xA52A2A;
		case 3: return 0xB22222;
		case 4: return 0xDC143C;
		case 5: return 0xFF0000;
		case 6: return 0xFF6347;
		case 7: return 0xFF7F50;
		case 8: return 0xCD5C5C;
		case 9: return 0xF08080;
		case 10: return 0xE9967A;
		case 11: return 0xFA8072;
		case 12: return 0xFFA07A;
		case 13: return 0xFF4500;
		case 14: return 0xFF8C00;
		case 15: return 0xFFA500;
		case 16: return 0xFFD700;
		case 17: return 0xB8860B;
		case 18: return 0xDAA520;
		case 19: return 0xEEE8AA;
		case 20: return 0xBDB76B;
		case 21: return 0xF0E68C;
		case 22: return 0x808000;
		case 23: return 0xFFFF00;
		case 24: return 0x9ACD32;
		case 25: return 0x556B2F;
		case 26: return 0x6B8E23;
		case 27: return 0x7CFC00;
		case 28: return 0x7FFF00;
		case 29: return 0xADFF2F;
		case 30: return 0x006400;
		case 31: return 0x008000;
		case 32: return 0x228B22;
		case 33: return 0x00FF00;
		case 34: return 0x32CD32;
		case 35: return 0x90EE90;
		case 36: return 0x98FB98;
		case 37: return 0x8FBC8F;
		case 38: return 0x00FA9A;
		case 39: return 0x00FF7F;
		case 40: return 0x2E8B57;
		case 41: return 0x66CDAA;
		case 42: return 0x3CB371;
		case 43: return 0x20B2AA;
		case 44: return 0x2F4F4F;
		case 45: return 0x008080;
		case 46: return 0x008B8B;
		case 47: return 0x00FFFF;
		case 48: return 0x00FFFF;
		case 49: return 0xE0FFFF;
		case 50: return 0x00CED1;
		case 51: return 0x40E0D0;
		case 52: return 0x48D1CC;
		case 53: return 0xAFEEEE;
		case 54: return 0x7FFFD4;
		case 55: return 0xB0E0E6;
		case 56: return 0x5F9EA0;
		case 57: return 0x4682B4;
		case 58: return 0x6495ED;
		case 59: return 0x00BFFF;
		case 60: return 0x1E90FF;
		case 61: return 0xADD8E6;
		case 62: return 0x87CEEB;
		case 63: return 0x87CEFA;
		case 64: return 0x191970;
		case 65: return 0x000080;
		case 66: return 0x00008B;
		case 67: return 0x0000CD;
		case 68: return 0x0000FF;
		case 69: return 0x041690;
		case 70: return 0x8A2BE2;
		case 71: return 0x4B0082;
		case 72: return 0x483D8B;
		case 73: return 0x6A5ACD;
		case 74: return 0x7B68EE;
		case 75: return 0x9370DB;
		case 76: return 0x8B008B;
		case 77: return 0x9400D3;
		case 78: return 0x9932CC;
		case 79: return 0xBA55D3;
		case 80: return 0x800080;
		case 81: return 0xD8BFD8;
		case 82: return 0xDDA0DD;
		case 83: return 0xEE82EE;
		case 84: return 0xFF00FF;
		case 85: return 0xDA70D6;
		case 86: return 0xC71585;
		case 87: return 0xDB7093;
		case 88: return 0xFF1493;
		case 89: return 0xFF69B4;
		case 90: return 0xFFB6C1;
		case 91: return 0xFFC0CB;
		case 92: return 0xFAEBD7;
		case 93: return 0xF5F5DC;
		case 94: return 0xFFE4C4;
		case 95: return 0xFFEBCD;
		case 96: return 0xF5DEB3;
		case 97: return 0xFFF8DC;
		case 98: return 0xFFFACD;
		case 99: return 0xFAFAD2;
		case 100: return 0xFFFFE0;
		case 101: return 0x8B4513;
		case 102: return 0xA0522D;
		case 103: return 0xD2691E;
		case 104: return 0xCD853F;
		case 105: return 0xF4A460;
		case 106: return 0xDEB887;
		case 107: return 0xD2B48C;
		case 108: return 0xBC8F8F;
		case 109: return 0xFFE4B5;
		case 110: return 0xFFDEAD;
		case 111: return 0xFFDAB9;
		case 112: return 0xFFE4E1;
		case 113: return 0xFFF0F5;
		case 114: return 0xFAF0E6;
		case 115: return 0x000000;
		case 116: return 0x696969;
		case 117: return 0x808080;
		case 118: return 0xA9A9A9;
		case 119: return 0xC0C0C0;
		case 120: return 0xD3D3D3;
		case 121: return 0xDCDCDC;
		case 122: return 0xF5F5F5;
		case 123: return 0xFFFFFF;
		default: return 0xFFFFFF;
	}
}


void LedManager_SetBrightness(uint8_t brightness)
{
	led_brightness = brightness;
	
	for (uint8_t i = 0; i < NUM_LEDS; i++)
	{
		uint8_t ch = NUM_LEDS - 1 - i;
		raw_leds[ch].r = 255 / LED_FRACTION * ((float)led_brightness / 127.0);
		raw_leds[ch].g = 255 / LED_FRACTION * ((float)led_brightness / 127.0);
		raw_leds[ch].b = 255 / LED_FRACTION * ((float)led_brightness / 127.0);
	}

	ws2812_setleds(raw_leds, NUM_LEDS);
}

void LedManager_Update()
{
	for (uint8_t i = 0; i < NUM_LEDS; i++)
	{
		uint8_t ch = NUM_LEDS - 1 - i;
		////raw_leds[ch].r = leds[ch].r / LED_FRACTION * ((float)led_brightness / 127.0);
		////raw_leds[ch].g = leds[ch].g / LED_FRACTION * ((float)led_brightness / 127.0);
		////raw_leds[ch].b = leds[ch].b / LED_FRACTION * ((float)led_brightness / 127.0);
		raw_leds[ch].r = leds[ch].r / LED_FRACTION;
		raw_leds[ch].g = leds[ch].g / LED_FRACTION;
		raw_leds[ch].b = leds[ch].b / LED_FRACTION;
	}
	
	ws2812_setleds(raw_leds, NUM_LEDS);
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

void LedManager_WriteColor(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, bool exclusive)
{
	ch = NUM_LEDS - 1 - ch;

	// first set desired values
	leds[ch].r = (uint8_t)r;
	leds[ch].g = (uint8_t)g;
	leds[ch].b = (uint8_t)b;

	if(exclusive)
	{
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			if(i != ch)
			{
				leds[i].r = 0;
				leds[i].g = 0;
				leds[i].b = 0;
			}
		}
	}
}

void LedManager_Set_Color(uint8_t bank, uint8_t ch, uint8_t r, uint8_t g, uint8_t b, bool exclusive)
{
	LedManager_WriteColor(bank, ch, r, g, b, exclusive);
	
	LedManager_Update();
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
					blink_led[i].r = leds[i].r;
					blink_led[i].g = leds[i].g;
					blink_led[i].b = leds[i].b;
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
		leds[i].r = 255 * (number & 1);
		leds[i].g = 0;
		leds[i].b = 0;
		
		number = number >> 1;
		
		ws2812_setleds(leds, NUM_LEDS);
	}

	Delay_MS(min_display_time);
}


void LedManager_Display_Number(uint8_t r, uint8_t g, uint8_t b, uint8_t number, uint16_t delay)
{
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		leds[i].r = r * (number & 1);
		leds[i].g = g * (number & 1);
		leds[i].b = b * (number & 1);
		
		number = number >> 1;
		
		ws2812_setleds(leds, NUM_LEDS);
	}
	
	Delay_MS(delay);
	
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		leds[i].r = 0;
		leds[i].g = 0;
		leds[i].b = 0;
		ws2812_setleds(leds, NUM_LEDS);
	}
}

void LedManager_Blink(uint8_t r, uint8_t g, uint8_t b, uint8_t times, uint16_t delay)
{
	for(int i = 0; i < times; i++)
	{
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			leds[i].r = r;
			leds[i].g = g;
			leds[i].b = b;
			ws2812_setleds(leds, NUM_LEDS);
		}
		
		Delay_MS(delay);
		
		for(uint8_t i = 0; i < NUM_LEDS; i++)
		{
			leds[i].r = 0;
			leds[i].g = 0;
			leds[i].b = 0;
			ws2812_setleds(leds, NUM_LEDS);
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
	
	ws2812_setleds(leds, NUM_LEDS);
}

void Leds_Play_Christmas()
{
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		leds[i].r = 0;
		leds[i].g = 0;
		leds[i].b = 0;
	}
	
	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			leds[8-l].r = rand() % 128;
			leds[8-l].g = rand() % 128;
			leds[8-l].b = rand() % 128;
		}

		ws2812_setleds(leds, 9);
		Delay_MS(400);
	}
}

void Leds_SetPixel(uint8_t i, uint8_t r, uint8_t g, uint8_t b)
{
	leds[NUM_LEDS-1-i].r = r;
	leds[NUM_LEDS-1-i].g = g;
	leds[NUM_LEDS-1-i].b = b;
}


void Leds_SetAll(uint8_t r, uint8_t g, uint8_t b)
{
	for(uint8_t i = 0; i < NUM_LEDS; i++)
	{
		leds[i].r = r;
		leds[i].g = g;
		leds[i].b = b;
	}
	
	ws2812_setleds(leds, 9);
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
			leds[NUM_LEDS - 1 - i].r = value;
			leds[NUM_LEDS - 1 - i].g = value;
			leds[NUM_LEDS - 1 - i].b = value;
			ws2812_setleds(leds, NUM_LEDS);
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
			leds[NUM_LEDS - 1 - i].r = value;
			leds[NUM_LEDS - 1 - i].g = value;
			leds[NUM_LEDS - 1 - i].b = value;
			ws2812_setleds(leds, NUM_LEDS);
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

			leds[NUM_LEDS - 1 - i].r = new_values[red] * 32;
			leds[NUM_LEDS - 1 - i].g = new_values[green] * 32;
			leds[NUM_LEDS - 1 - i].b = new_values[blue] * 32;
			
			ws2812_setleds(leds, NUM_LEDS);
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

		LedManager_WriteColor(0, i, target_r, target_g, target_b, false);
		//leds[NUM_LEDS - 1 - i].r = (float)(target_r/8.0);
		//leds[NUM_LEDS - 1 - i].g = (float)(target_g/8.0);
		//leds[NUM_LEDS - 1 - i].b = (float)(target_b/8.0);
	}
	
	LedManager_Update();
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

			leds[NUM_LEDS - 1 - i].r = new_values[red] * 32;
			leds[NUM_LEDS - 1 - i].g = new_values[green] * 32;
			leds[NUM_LEDS - 1 - i].b = new_values[blue] * 32;
			
			ws2812_setleds(leds, NUM_LEDS);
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
				leds[8-l].r = 128;
				leds[8-l].g = 128;
				leds[8-l].b = 128;
			}
			else
			{
				leds[8-l].r = 0;
				leds[8-l].g = 0;
				leds[8-l].b = 0;
			}
		}
		
		ws2812_setleds(leds, 9);
		Delay_MS(50);
	}
	
	for(uint8_t i = 0; i < 9; i++)
	{
		// all off except i
		for(uint8_t l = 0; l < 9; l++)
		{
			if(l == i)
			{
				leds[l].r = 128;
				leds[l].g = 128;
				leds[l].b = 128;
			}
			else
			{
				leds[l].r = 0;
				leds[l].g = 0;
				leds[l].b = 0;
			}
		}
		ws2812_setleds(leds, 9);
		Delay_MS(50);
	}
	
	// all off
	for(uint8_t i = 0; i < 9; i++)
	{
		leds[8-i].r = 0;
		leds[8-i].g = 0;
		leds[8-i].b = 0;
		ws2812_setleds(leds, 9);
		Delay_MS(5);
	}
}