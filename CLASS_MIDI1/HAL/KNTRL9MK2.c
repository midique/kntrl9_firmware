/*
 * KNTRL9MK2.c
 *
 * Created: 6/14/2021 4:08:03 PM
 *  Author: Koen
 */ 

#include "KNTRL9MK2.h"

knob_t *HAL_GetKnob(kntrl9_t *ptrKntrl9, uint8_t multiplexer_index, uint8_t input_index)
{
	uint8_t track_index = 0;
	uint8_t row_index = 0;
	
	switch(multiplexer_index)
	{
		case MASTER_INDEX:
			track_index = 8; // Master
			switch(input_index)
			{
				case Y3:
				row_index = 0;
				break;
				case Y5:
				row_index = 1;
				break;
				case Y6:
				row_index = 2;
				break;
				case Y7:
				row_index = 3;
				break;
				default:
				row_index = 0;
				break;
			}
			break;

		default:
			row_index = multiplexer_index;
			switch(input_index)
			{
				case Y0:
				track_index = 1;
				break;
				case Y1:
				track_index = 2;
				break;
				case Y2:
				track_index = 3;
				break;
				case Y3:
				track_index = 0;
				break;
				case Y4:
				track_index = 4;
				break;
				case Y5:
				track_index = 7;
				break;
				case Y6:
				track_index = 5;
				break;
				case Y7:
				track_index = 6;
				break;
			}
			break;
	}
	
	return &(ptrKntrl9->tracks[track_index].knobs[row_index]);
}
/*
Selects the multiplexer with the given index.
*/
void HAL_SetMultiplexer(uint8_t multiplexer_index)
{
	switch(multiplexer_index)
	{
		case 0:
		default:
			// Top row rotary potis
			ADMUX = MUX_ADDR_ROTARY_0;
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX5_ADDR_ROTARY_0 << MUX5));
			break;
		case 1:
			// Middle row rotary potis
			ADMUX = MUX_ADDR_ROTARY_1;
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX5_ADDR_ROTARY_1 << MUX5));
			break;
		case 2:
			// Bottom row rotary potis
			ADMUX = MUX_ADDR_ROTARY_2;
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX5_ADDR_ROTARY_2 << MUX5));
			break;
		case 3:
			// Faders
			ADMUX = MUX_ADDR_FADERS;
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX5_ADDR_FADERS << MUX5));
			break;
		case MASTER_INDEX:
			// Master
			ADMUX = MUX_ADDR_MASTER;
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX_ADDR_MASTER << MUX5));
			break;
	}
}

void HAL_SetMultiplexSelect(uint8_t select_index)
{
	PORTD = (PORTD & 0b11111000) | (select_index & 0b00000111);
}

void HAL_SetMultiplexSelectInput(uint8_t track_index, uint8_t row_index)
{
	// adc_address is an abbreviation of the actual addresses:
	// The bits will be shifted to the right position. For example, 0b111 becomes 0b00000111
	// So, bit 3 is 3, bit 2 is 2, bit 1 is 1
	// This corresponds to the addresses PD0, PD1 and PD2
	
	uint8_t adc_address;
	
	switch(track_index)
	{
		case 0:
			adc_address = Y3;
			break;
		case 1:
			adc_address = Y0;
			break;
		case 2:
			adc_address = Y1;
			break;
		case 3:
			adc_address = Y2;
			break;
		case 4:
			adc_address = Y4;
			break;
		case 5:
			adc_address = Y6;
			break;
		case 6:
			adc_address = Y7;
			break;
		case 7:
			adc_address = Y5;
			break;
		case 8:
			switch(row_index)
			{
				case 0:
				adc_address = Y3;
				break;
				case 1:
				adc_address = Y5;
				break;
				case 2:
				adc_address = Y6;
				break;
				case 3:
				adc_address = Y7;
				break;
				default:
				adc_address = Y3;
				break;
			}
			break;
		default:
			adc_address = Y3;
			break;
	}
	
	PORTD = (PORTD & 0b11111000) | adc_address;
}

uint8_t HAL_GetMultiplexerSelect(uint8_t multiplexer_index, uint8_t select_index)
{
	switch(multiplexer_index)
	{
		case MASTER_INDEX:
			switch(select_index)
			{
				case 0: return Y3;
				case 1: return Y5;
				case 2: return Y6;
				default: return Y7;
			}
			break;
		default:
			return select_index;
	}
}

bool HAL_ReadButton(uint8_t address)
{
	return (PIND & (1 << address)) == 0;
}

void HAL_InitButtons(void)
{
	// Button left:		XCK1/PD5
	// Button right:	ADC9/PD6
	// Button shift:	ADC8/PD4
	
	// Set these ports to input
	DDRD &= (1 << PORTD4);
	DDRD &= (1 << PORTD5);
	DDRD &= (1 << PORTD6);
}

void HAL_InitKnobs(void)
{
	// Disable interrupts on portD
	// - INT6 - - INT3 INT2 INT1 IINT0
	EIMSK = (EIMSK & 0b10110000);
	
	// Disable SDA on PD1
	TWCR = (TWCR & ~(1 << TWEN));
	
	// Disable pull up, if any.
	// TODO if this is not necessary anymore, remove it
	PORTD = 0b00000000;
	PORTF = 0b00000000;
	
	// The knobs are connected as follows:
	// Faders level: PF0/ADC0
	// Masters level: PF1/ADC1
	// Knobs row 0: PB4/ADC11
	// Knobs row 1: PB6/ADC13
	// Knobs row 2: PB5/ADC12
	
	// Set these ports to input
	DDRF &= ~(1<<PORTF0);
	DDRF &= ~(1<<PORTF1);
	
	////DDRD &= ~(1<<PORTB4);
	////DDRD &= ~(1<<PORTB5);
	////DDRD &= ~(1<<PORTB6);
	////
	////// Selector pins:
	////// S0: PD0
	////// S1: PD1
	////// S2: PD2
	////
	////// Set these pins to output
	////DDRD |= (1 << PORTD0);
	////DDRD |= (1 << PORTD1);
	////DDRD |= (1 << PORTD2);
	
	// Or we do it faster:
	// DDRD: DDD7 DDD6 DDD5 DDD4 DDD3 DDD2 DDD1 DDD0
	DDRD = 0b00000111;

	// Enable the ADC and set the prescaler (last 3 bits) to 16
	ADCSRA = (1 << ADEN) | 0b100;
	
	// High speed on (VROOOOOM!!!)
	ADCSRB |= 1 << ADHSM;
	
	// Enable Analog Comparator Control Interrupts
	// TODO : Why do we need this again?
	ACSR |= 1 << ACIE;

	// ACD bit in ACSR is 0 (comparator enable)
	// Disable Analog Comparator Control
	ACSR = 0 << ACD;
	
	// MUX bits in ADMUX set properly
	// correct AREF selected
	// ADC pin set as input
	// internal pull up resistors are deselected
}

void HAL_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(knob_t*, uint16_t))
{
	// there are 4 multiplexers
	for (uint8_t mi = 0; mi < NUM_MULTIPLEXERS; mi++)
	{
		// Read from correct multiplexer chip
		HAL_SetMultiplexer(mi);
		
		// Go through each multiplexer input 
		for (uint8_t si = 0; si < 8; si++)
		{
			// TEMP I only have one fader
			if (mi == FADERS_INDEX && si >= 1) break;
			
			// TEMP Master does not have a fader yet
			if (mi == MASTER_INDEX && si >= 3) break;
			
			// Master only has 4 inputs
			if (mi == MASTER_INDEX && si == 4) break;
			
			HAL_SetMultiplexSelect(HAL_GetMultiplexerSelect(mi, si));
			
			// Wait for the multiplexer...
			//_delay_ms(0.3);
			_delay_ms(0.3);
	
			// Start conversion
			ADCSRA |= 1 << ADSC;
	
			// TODO figure out waiting time > asm volatile ("nop");
			// Wait for conversion to start
			//_delay_ms(0.5);
			_delay_ms(0.4);
	
			// Wait for conversion to complete
			while ((ADCSRA & (1 << ADSC)) == 1);
			
			knob_t *ptrKnob = HAL_GetKnob(ptrKntrl9, mi, si);
			
			// callback to handle knob value
			callback(ptrKnob, ADC);
		}
	}
}

/** Configures the board hardware and chip peripherals. */
void HAL_Init(void)
{
	/* Disable watchdog if enabled by bootloader/fuses */
	MCUSR &= ~(1 << WDRF);
	wdt_disable();

	/* Disable clock division */
	clock_prescale_set(clock_div_1);
	
	/* Timer 0 clock = I/O clock / 1024 = 0,064 milliseconds */
	TCCR0B = (1<<CS02)|(1<<CS00);
	
	/* Clear overflow flag */
	TIFR0 = 1<<TOV0;
	
	/* Enable Overflow Interrupt */
	TIMSK0 = 1<<TOIE0;
	
	HAL_InitKnobs();
	HAL_InitButtons();
}
