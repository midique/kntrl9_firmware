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
				c.knobs[0].mux_address = 0b00001;
				c.knobs[0].adc_address = GetMasterAddress(i);
				c.knobs[1].mux_address = 0b00001;
				c.knobs[1].adc_address = GetMasterAddress(i);
				c.knobs[2].mux_address = 0b00001;
				c.knobs[2].adc_address = GetMasterAddress(i);
				break;
			default:
				c.knobs[0].mux_address = 0b00101;
				c.knobs[0].adc_address = GetAddress(i);
				c.knobs[1].mux_address = 0b00110;
				c.knobs[1].adc_address = GetAddress(i);
				c.knobs[2].mux_address = 0b00000;
				c.knobs[2].adc_address = GetAddress(i);
				break;
		}
		
		c.knobs[0].midi_control_number = (i * 3);
		c.knobs[0].midi_channel_number = LIVE_CHANNEL;

		c.knobs[1].midi_control_number = (i * 3) + 1;
		c.knobs[1].midi_channel_number = LIVE_CHANNEL;

		c.knobs[2].midi_control_number = (i * 3) + 2;
		c.knobs[2].midi_channel_number= LIVE_CHANNEL;

		for(int j = 0; j < HISTORY_SIZE; j++)
		{
			c.knobs[0].value_history[j] = 0;
			c.knobs[1].value_history[j] = 0;
			c.knobs[2].value_history[j] = 0;
		}
		
		ptrChannels[i] = c;
	}
}

uint16_t GetValue(knob_t *knob, uint8_t max)
{
	// Select ADC pin
	PORTD = knob->adc_address;

	_delay_ms(0.3);
	
	// Select multiplexer
	ADMUX = knob->mux_address;// | (1 << REFS0);

	// Read value
	// Start conversion
	ADCSRA |= 1 << ADSC;

	//TODO figure out waiting time > asm volatile ("nop");
	_delay_ms(0.3);
		
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1);
		
	// subtract the last reading:
	knob->value_history_total -= knob->value_history[knob->history_index];
	
	uint16_t result = ADC; // * (max / 1024.0);
	
	// read from the potentiometer:
	knob->value_history[knob->history_index] = result;
		
	// add the reading to the total:
	knob->value_history_total += knob->value_history[knob->history_index];
	
	// advance to the next position in the array:
	knob->history_index++;

	// if we're at the end of the array...
	if (knob->history_index >= HISTORY_SIZE) 
	{
		// ...wrap around to the beginning:
		knob->history_index = 0;
	}

	// calculate the average:
	knob->value_average = knob->value_history_total / HISTORY_SIZE;
	
	int16_t diff = knob->value_average - knob->previous_value_average;
	
	if(diff > DIFF_THRESHOLD || diff < -DIFF_THRESHOLD)
	{
		knob->has_changed = true;
		// Update the previous average to compare with the next round
		knob->previous_value_average = knob->value_average;
	}
	else
	{
		knob->has_changed = false;
	}
	
	// return value	
	return result * (max / 1024.0);
	//return knob->value_average;
}

uint8_t GetMasterAddress(uint8_t channel_number)
{
	// TODO 
	return 0;
}

uint8_t GetAddress(uint8_t channel_number)
{
	uint8_t mux_address;

	switch(channel_number)
	{
		case 0: 
		mux_address = 0b011;
		break;
		case 1:
		mux_address = 0b000;
		break;
		case 2:
		mux_address = 0b001;
		break;
		case 3:
		mux_address = 0b010;
		break;
		case 4:
		mux_address = 0b100;
		break;
		case 5:
		mux_address = 0b110;
		break;
		case 6:
		mux_address = 0b111;
		break;
		case 7:
		mux_address = 0b101;
		break;
		default:
		mux_address = 0b000;
	}
	
	// Move bits to the right position to match the pins
	return (mux_address & 0b001) << 2 | (mux_address & 0b010) << 2 | (mux_address & 0b100) << 3;
}