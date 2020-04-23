/*
 * Channel.c
 *
 * Created: 23/04/2020 14:28:16
 *  Author: Koen
 */ 
#include "Channel.h"

void SetupChannels(channel_t* ptrChannels)
{
	for(uint8_t i = 0; i < NUM_CHANNELS; i++)
	{
		channel_t c;
		
		c.number = i;
		
		switch (i)
		{
			case 8:
				c.top.mux_address = 0b00001;
				c.top.adc_address = GetMasterAddress(i);
				c.bottom.mux_address = 0b00001;
				c.bottom.adc_address = GetMasterAddress(i);
				c.fader.mux_address = 0b00001;
				c.fader.adc_address = GetMasterAddress(i);
				break;
			default:
				c.top.mux_address = 0b00101;
				c.top.adc_address = GetAddress(i);
				c.bottom.mux_address = 0b00110;
				c.bottom.adc_address = GetAddress(i);
				c.fader.mux_address = 0b00000;
				c.fader.adc_address = GetAddress(i);
				break;
		}
		
		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			c.top.value_history[j] = 0;
			c.bottom.value_history[j] = 0;
			c.fader.value_history[j] = 0;
		}
		
		ptrChannels[i] = c;
	}
}

uint16_t GetValue(knob_t *knob, double max)
{
	// Select ADC pin
	PORTD = knob->adc_address;
	
	// Select multiplexer
	ADMUX = knob->mux_address;
	
	// wait??
	
	// Read value
	// Start conversion
	ADCSRA |= 1 << ADSC;
		
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1)
	{
	}
		
	// Conversion is done. Read 10 bit value.
	uint8_t lowADC = ADCL;

	uint16_t result = ((ADCH << 8) | lowADC) * max / 1024.0;
	
	// TODO get average
	//for(uint8_t i = 0; i < measurements; i++)
	//{
		//result += knob_read() * 128.0 / 1024.0;
	//}
	//
	//result /= (double) measurements;
	
	// Set has changed 
	knob->has_changed = knob->value_history[0] != result;
	
	knob->value_history[0] = result;
	
	// return value	
	return result;
}

uint8_t GetMasterAddress(uint8_t channel_number)
{
	// TODO 
	return 0;
}

uint8_t GetAddress(uint8_t channel_number)
{
	switch(channel_number)
	{
		case 1:   // 76543210
			return 0b00001100;
			break;
		case 2:
			return 0b00000000;
			break;
		case 3:
			return 0b00000100;
			break;
		case 4:
			return 0b00001000;
			break;
		case 5:
			return 0b00100000;
			break;
		case 6:
			return 0b00101000;
			break;
		case 7:
			return 0b00101100;
			break;
		case 8:
			return 0b00100100;
			break;
		default:
			return 0b00000000;
	}
}