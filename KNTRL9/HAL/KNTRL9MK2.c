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
	UDR1 = data;
}

bool HAL_USBIsConnected()
{
	return UDADDR & (1 << ADDEN);
}

void HAL_PrepareDFUMode()
{
	UDCON = 1;
	USBCON = (1<<FRZCLK);  // disable USB
	UCSR1B = 0;
	_delay_ms(5);
	EIMSK = 0; PCICR = 0; SPCR = 0; ACSR = 0; EECR = 0; ADCSRA = 0;
	TIMSK0 = 0; TIMSK1 = 0; TIMSK3 = 0; TIMSK4 = 0; UCSR1B = 0; TWCR = 0;
	DDRB = 0; DDRC = 0; DDRD = 0; DDRE = 0; DDRF = 0; TWCR = 0;
	PORTB = 0; PORTC = 0; PORTD = 0; PORTE = 0; PORTF = 0;	
}

void HAL_StartDFUMode()
{
	// Jump to DFU
	// 0x3F00 WORD = 0x7000 BYTE
	asm volatile("jmp 0x7000");
}

/**
* Gets a reference to a knob by giving the current multiplexer/hardware address parameters
*/
knob_t *HAL_GetKnob(kntrl9_t *ptrKntrl9, uint8_t multiplexer_index, uint8_t input_index)
{
	uint8_t knob_index = 0;
	
	switch(multiplexer_index)
	{
		case MASTER_INDEX:
			switch(input_index)
			{
				case Y5:
				knob_index = 8;
				break;
				case Y6:
				knob_index = 17;
				break;
				case Y3:
				knob_index = 26;
				break;
				case Y7:
				knob_index = 35;
				break;
			}
			break;

		default:
			switch(input_index)
			{
				case Y0:
				knob_index = (multiplexer_index * 9) + 1;
				break;
				case Y1:
				knob_index = (multiplexer_index * 9) + 2;
				break;
				case Y2:
				knob_index = (multiplexer_index * 9) + 3;
				break;
				case Y3:
				knob_index = (multiplexer_index * 9) + 0;
				break;
				case Y4:
				knob_index = (multiplexer_index * 9) + 4;
				break;
				case Y5:
				knob_index = (multiplexer_index * 9) + 7;
				break;
				case Y6:
				knob_index = (multiplexer_index * 9) + 5;
				break;
				case Y7:
				knob_index = (multiplexer_index * 9) + 6;
				break;
			}
			break;
	}
	
	return &(ptrKntrl9->knobs[knob_index]);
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

uint16_t HAL_AnalogReadD(uint8_t select_index)
{
	PORTD = (PORTD & 0b11111000) | (select_index & 0b00000111);

	// Wait for the multiplexer...
	_delay_ms(MULTIPLEXER_DELAY);
	
	// Start conversion
	ADCSRA |= 1 << ADSC;
	
	// TODO figure out waiting time > asm volatile ("nop");
	// Wait for conversion to start
	//_delay_ms(0.5);
	_delay_ms(ADC_DELAY);
	
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1);
	
	return ADC;
}

uint16_t HAL_AnalogQuickReadD()
{
	// Start conversion
	ADCSRA |= 1 << ADSC;
	
	// TODO figure out waiting time > asm volatile ("nop");
	// Wait for conversion to start
	//_delay_ms(0.5);
	_delay_ms(0.5);
	
	// Wait for conversion to complete
	while ((ADCSRA & (1 << ADSC)) == 1);
	
	return ADC;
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
