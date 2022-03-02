/*
 * KNTRL9MK2.c
 *
 * Created: 6/14/2021 4:08:03 PM
 *  Author: Koen
 */ 

#include "KNTRL9MK2.h"
#include <stdbool.h>

void HAL_Init_Serial()
{
	// TODO only if cable is connected?
	
	// Enable Serial, 
	UCSR1B = 1 << TXEN1;
	
	// Set Baud rate to 31250
	UBRR1H = (BRC >> 8);
	UBRR1L = BRC;
	
	// Set to 8 bits (rest is default: no parity, one stop bit)
	UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);
}

void HAL_USART_Transmit(unsigned char data)
{
	/* Wait for empty transmit buffer */
	while ( !( UCSR1A & (1 << UDRE1)) );
	
	/* Put data into buffer, sends the data */
	UDR1 = ~data;
}

/**
 * Gets a reference to a knob by giving the current multiplexer/hardware address parameters
 */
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
				case Y5:
				row_index = 0;
				break;
				case Y6:
				row_index = 1;
				break;
				case Y3:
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
			ADCSRB = (ADCSRB & ~(1 << MUX5) | (MUX5_ADDR_MASTER << MUX5));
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

int8_t HAL_GetMultiplexerSelect(uint8_t multiplexer_index, uint8_t select_index)
{
	switch(multiplexer_index)
	{
		case MASTER_INDEX:
			switch(select_index)
			{
				case 0: return Y3;
				case 1: return Y5;
				case 2: return Y6;
				case 3: return Y7;
				default: return -1;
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
	ACSR &= ~(1 << ACD);
	
	// MUX bits in ADMUX set properly
	// correct AREF selected
	// ADC pin set as input
	// internal pull up resistors are deselected
}

/* TODO This function does not belong here. Move back to the right file. */
void HAL_ReadValues(kntrl9_t *ptrKntrl9, void (*callback)(knob_t*, uint16_t))
{
	int8_t multiplexer_select;
	
	// there are 5 multiplexers
	for (uint8_t mi = 0; mi < NUM_MULTIPLEXERS; mi++)
	{
		// Read from correct multiplexer chip
		HAL_SetMultiplexer(mi);
	
		// Go through each multiplexer input 
		for (uint8_t si = 0; si < 8; si++)
		{
			if (mi == MASTER_INDEX && si > 3) break;

			multiplexer_select = HAL_GetMultiplexerSelect(mi, si);
			
			if(multiplexer_select >= 0)
			{
				HAL_SetMultiplexSelect(multiplexer_select);
			
				// Wait for the multiplexer...
				//_delay_ms(0.3);
				_delay_ms(0.4);
	
				// Start conversion
				ADCSRA |= 1 << ADSC;
	
				// TODO figure out waiting time > asm volatile ("nop");
				// Wait for conversion to start
				//_delay_ms(0.5);
				_delay_ms(0.5);
	
				// Wait for conversion to complete
				while ((ADCSRA & (1 << ADSC)) == 1);
			
				knob_t *ptrKnob = HAL_GetKnob(ptrKntrl9, mi, multiplexer_select);
				ptrKnob->has_changed = false;
							
				// TODO stuff down here should go elsewhere
				// read from the potentiometer:
				uint16_t newValue = ADC;
				
				if(HISTORY_SIZE == 1)
				{
					// TODO either remove this 
					int16_t diff = newValue - ptrKnob->last_read_value;
					
					if(diff >= ADC_DIFF_THRESHOLD || diff <= -ADC_DIFF_THRESHOLD)
					{
						ptrKnob->has_changed = true;
	
						// Update the previous value to compare with the next round
						ptrKnob->last_read_value = newValue;
											
						// callback to handle knob value 
						callback(ptrKnob, newValue);
					}
				}
				else
				{
					// TODO Or this
					// subtract the last reading:
					ptrKnob->value_history_total -= ptrKnob->value_history[ptrKnob->history_index];

					ptrKnob->value_history[ptrKnob->history_index] = newValue;

					// add the reading to the total:
					ptrKnob->value_history_total += ptrKnob->value_history[ptrKnob->history_index];

					// advance to the next position in the array:
					ptrKnob->history_index++;

					// if we're at the end of the array...
					if (ptrKnob->history_index >= HISTORY_SIZE)
					{
						// ...wrap around to the beginning:
						ptrKnob->history_index = 0;
					}

					// calculate the average:
					ptrKnob->value_average = ptrKnob->value_history_total / HISTORY_SIZE;
					
					int16_t diff = ptrKnob->value_average - ptrKnob->previous_value_average;

					if(diff >= ADC_DIFF_THRESHOLD || diff <= -ADC_DIFF_THRESHOLD)
					{
						ptrKnob->has_changed = true;
						// Update the previous average to compare with the next round
						ptrKnob->previous_value_average = ptrKnob->value_average;
						
						// callback to handle knob value
						callback(ptrKnob, ptrKnob->value_average);
					}
				}
			}
		}
	}
}

/** Configures the board hardware and chip peripherals. */
void HAL_Init()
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
	HAL_Init_Serial();
}
