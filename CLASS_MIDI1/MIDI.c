/*
* MIDI.c
*
* Created: 8/1/2020 07:38:34
*  Author: Koen
*/

#include "MIDI.h"
#include "LedManager.h"

void MIDI_Init()
{
	/** LUFA MIDI Class driver interface configuration and state information. This structure is
	*  passed to all MIDI Class driver functions, so that multiple instances of the same class
	*  within a device can be differentiated from one another.
	*/
}

void _SendNRPN(uint8_t channel, uint8_t MSB, uint8_t LSB, uint8_t valMSB, uint8_t valLSB)
{
	// TODO Create buffer and use interrupt (this is just a test to check if sending MIDI over DIN works):
	//while (!(UCSR1A & (1<<RXC1))); // Wait for TXC1 to come up
	
	//TODO
	////HAL_USART_Transmit(MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE));
	////HAL_USART_Transmit(MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F));
	////HAL_USART_Transmit(control_number);
	////HAL_USART_Transmit(val > 127 ? 127 : val);
	
	MIDI_EventPacket_t MIDIEvent1 = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		0x63,
		MSB,
	};
	MIDI_EventPacket_t MIDIEvent2 = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		0x62,
		LSB,
	};
	MIDI_EventPacket_t MIDIEvent3 = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		0x06,
		valMSB,
	};
	MIDI_EventPacket_t MIDIEvent4 = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		0x26,
		valLSB,
	};

	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent1);
	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent2);
	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent3);
	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent4);
}



void _SendCCMessage(uint8_t channel, uint8_t control_number, uint8_t val)
{
	// TODO Create buffer and use interrupt (this is just a test to check if sending MIDI over DIN works):
	//while (!(UCSR1A & (1<<RXC1))); // Wait for TXC1 to come up
	
	HAL_USART_Transmit(MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE));
	HAL_USART_Transmit(MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F));
	HAL_USART_Transmit(control_number);
	HAL_USART_Transmit(val > 127 ? 127 : val);
	
	MIDI_EventPacket_t MIDIEvent = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		control_number,
		val > 127 ? 127 : val,
	};

	MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent);
}

/* Sends a 14 bit MIDI CC command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-16383 (14 bits), or to be more
precise, 2 x 7 bits values */
uint16_t MIDI_Send14BitsCC(uint8_t channel, uint8_t control_number, uint16_t val, uint16_t last_sent_value)
{
	val = val * 16;
	val = val > MAX_CC_VALUE ? MAX_CC_VALUE : val;
	
	if (val == last_sent_value) return val;
	
	// Send 7 most significant bits
	_SendCCMessage(channel, control_number, (uint8_t)((val & 0b0011111110000000) >> 7));
	// Send 7 least significant bits
	_SendCCMessage(channel, control_number + 0x20, (uint8_t)(val & 0b0000000001111111));
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/* Sends a MIDI CC command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-127 (7 bits) */
uint16_t MIDI_SendCC(uint8_t channel, uint8_t control_number, uint16_t val, uint16_t last_sent_value)
{
	val = val / 8;
	val = val > 127 ? 127 : val;
	
	if (val == last_sent_value) return val;
	
	_SendCCMessage(channel, control_number, val);
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/* Sends a MIDI NRPN command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-16383 (14 bits) */
uint16_t MIDI_SendNRPN(uint8_t channel, uint8_t msb, uint8_t lsb, uint16_t val, uint16_t last_sent_value)
{
	if (val == last_sent_value) return val;
	
	// Spread over 14 bits
	val = val * 16;
	
	_SendNRPN(channel, msb, lsb, (val & 0x3F80) >> 7, val & 0x007F);
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/**
Sends a sysex command over a virtual cable
virtual_cable: The virtual cable to use (0-7)
sysex: pointer to a sysex message array
length: length of the sysex message array
*/
uint8_t MIDI_SendSysex(uint8_t virtual_cable, uint8_t *sysex, uint8_t length)
{
	uint8_t error = MIDI_Device_SendSysex(&KNTRL9_MIDI_Interface, sysex, length, NULL);
	
	MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	LedManager_Set_Color(0, error, 255, 0, 0, true);
	
	return error;
}

/* Handles received MIDI messages */
void MIDI_HandleMIDI(kntrl9_t *ptrKntrl9, void (*handleCC)(kntrl9_t*, uint8_t, uint8_t, uint8_t, uint8_t), void (*handleSysex)(kntrl9_t *, uint8_t *, uint32_t))
{
	MIDI_EventPacket_t Event;

	// If a MIDI packet	is received
	if (MIDI_Device_ReceiveEventPacket(&KNTRL9_MIDI_Interface, &Event))
	{
		// The first nibble is the cable number, second is Code Index Number. We'll ignore the cable number for now (assuming always 0).
		// We'll also shift it 4 bits to the right because it then matches the macros.
		switch ((Event.Event & 0x0F) << 4)
		{
			case MIDI_COMMAND_CONTROL_CHANGE:
			handleCC(ptrKntrl9, Event.Event, Event.Data1, Event.Data2, Event.Data3);
			break;
			
			case MIDI_COMMAND_SYSEX_START_3BYTE:
			sysex_buffer[sysex_message_length] = Event.Data1;
			sysex_buffer[sysex_message_length + 1] = Event.Data2;
			sysex_buffer[sysex_message_length + 2] = Event.Data3;
			
			sysex_message_length += 3;
			break;
			
			case MIDI_COMMAND_SYSEX_END_1BYTE:
			sysex_buffer[sysex_message_length] = Event.Data1;
			
			sysex_message_length += 1;
			
			handleSysex(ptrKntrl9, sysex_buffer, sysex_message_length);
			break;
			
			case MIDI_COMMAND_SYSEX_END_2BYTE:
			sysex_buffer[sysex_message_length] = Event.Data1;
			sysex_buffer[sysex_message_length + 1] = Event.Data2;
			
			sysex_message_length += 2;
			
			if (sysex_message_length == 2)
			{
				// Ignore empty messages
				sysex_message_length = 0;
				break;
			}
			
			handleSysex(ptrKntrl9, sysex_buffer, sysex_message_length);
			break;
			
			case MIDI_COMMAND_SYSEX_3BYTE:
			case MIDI_COMMAND_SYSEX_END_3BYTE:
			sysex_buffer[sysex_message_length] = Event.Data1;
			sysex_buffer[sysex_message_length + 1] = Event.Data2;
			sysex_buffer[sysex_message_length + 2] = Event.Data3;
			
			sysex_message_length += 3;

			handleSysex(ptrKntrl9, sysex_buffer, sysex_message_length);
			break;
		}
	}
}

bool MIDI_SendIdentityResponse()
{
	return MIDI_SendSysex(0, SYSEX_IDENTITY_RESPONSE, 10) == ENDPOINT_RWSTREAM_NoError;
}