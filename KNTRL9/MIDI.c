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

	if(HAL_USBIsConnected())
	{
		MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent1);
		MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent2);
		MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent3);
		MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent4);
	}

	HAL_USART_Transmit(MIDIEvent1.Event);
	HAL_USART_Transmit(MIDIEvent1.Data1);
	HAL_USART_Transmit(MIDIEvent1.Data2);
	HAL_USART_Transmit(MIDIEvent1.Data3);

	HAL_USART_Transmit(MIDIEvent2.Event);
	HAL_USART_Transmit(MIDIEvent2.Data1);
	HAL_USART_Transmit(MIDIEvent2.Data2);
	HAL_USART_Transmit(MIDIEvent2.Data3);

	HAL_USART_Transmit(MIDIEvent3.Event);
	HAL_USART_Transmit(MIDIEvent3.Data1);
	HAL_USART_Transmit(MIDIEvent3.Data2);
	HAL_USART_Transmit(MIDIEvent3.Data3);

	HAL_USART_Transmit(MIDIEvent4.Event);
	HAL_USART_Transmit(MIDIEvent4.Data1);
	HAL_USART_Transmit(MIDIEvent4.Data2);
	HAL_USART_Transmit(MIDIEvent4.Data3);
}

void _SendCCMessage(uint8_t channel, uint8_t control_number, uint8_t val)
{
	// TODO Create buffer and use interrupt (this is just a test to check if sending MIDI over DIN works):
	// best option would be to take apart both USART and MIDI functions to send at the same time?
	
	// OR Check if USB is enabled and choose output accordingly
	//while (!(UCSR1A & (1<<RXC1))); // Wait for TXC1 to come up
	
	MIDI_EventPacket_t MIDIEvent = {
		MIDI_EVENT(0, MIDI_COMMAND_CONTROL_CHANGE),
		MIDI_COMMAND_CONTROL_CHANGE | (channel & 0x0F),
		control_number,
		val > 127 ? 127 : val,
	};

	if(HAL_USBIsConnected())
	{
		MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &MIDIEvent);
	}

	HAL_USART_Transmit(MIDIEvent.Event);
	HAL_USART_Transmit(MIDIEvent.Data1);
	HAL_USART_Transmit(MIDIEvent.Data2);
	HAL_USART_Transmit(MIDIEvent.Data3);
}

/* Sends a 14 bit MIDI CC command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-16383 (14 bits), or to be more
precise, 2 x 7 bits values */
uint16_t MIDI_Send14BitsCC(uint8_t channel, uint8_t control_number, uint16_t val, uint16_t last_sent_value)
{
	// Value should now be between 0x0000 and 0x3FFF
	val = (val / (float)1023.0) * MAX_14_BIT_CC_VALUE;
	
	if (val == last_sent_value) return val;
	
	// Send 7 most significant bits
	_SendCCMessage(channel, control_number, (uint8_t)((val & 0b0011111110000000) >> 7));
	// Send 7 least significant bits
	_SendCCMessage(channel, control_number + 0x20, (uint8_t)(val & 0b0000000001111111));
	
	if(HAL_USBIsConnected()) MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/* Sends a MIDI CC command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-127 (7 bits) */
uint16_t MIDI_SendCC(uint8_t channel, int8_t control_number, uint16_t val, uint16_t last_sent_value)
{
	if (control_number < 0) return 0;
	
	val = (val / (float)1023.0) * MAX_CC_VALUE;
	
	if (val == last_sent_value) return val;
	
	_SendCCMessage(channel, control_number, val);
	
	if(HAL_USBIsConnected()) MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/* Sends a MIDI NRPN command. Accepts a value 0-1023 (10 bits) and sends out a value from 0-16383 (14 bits) */
uint16_t MIDI_SendNRPN(uint8_t channel, uint8_t msb, uint8_t lsb, uint16_t val, uint16_t last_sent_value)
{
	// Value should now be between 0x0000 and 0x3FFF
	val = (val / (float)1023.0) * MAX_NRPN_VALUE;

	if (val == last_sent_value) return val;
	
	_SendNRPN(channel, msb, lsb, (uint16_t)(val & 0x3F80) >> 7, val & 0x007F);
	
	if(HAL_USBIsConnected()) MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	
	return val;
}

/**
Sends a sysex command over a virtual cable
virtual_cable: The virtual cable to use (0-7)
sysex: pointer to a sysex message array
length: length of the sysex message array
*/
uint8_t MIDI_SendSysex(uint8_t *sysex, uint32_t length)
{
	uint8_t error = 0;
	
	if(HAL_USBIsConnected())
	{
		error = MIDI_Device_SendSysex(&KNTRL9_MIDI_Interface, sysex, length);
		MIDI_Device_Flush(&KNTRL9_MIDI_Interface);
	}
	else
	{
		for (uint32_t i = 0; i < length; i++)
		{
			HAL_USART_Transmit(sysex[i]);
		}
	}
	
	if (error > 0) LedManager_Display_Error(error % 256, 1000);
	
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

			sysex_message_length = 0;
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

			sysex_message_length = 0;
			break;
			
			case MIDI_COMMAND_SYSEX_3BYTE:
			case MIDI_COMMAND_SYSEX_END_3BYTE:
			sysex_buffer[sysex_message_length] = Event.Data1;
			sysex_buffer[sysex_message_length + 1] = Event.Data2;
			sysex_buffer[sysex_message_length + 2] = Event.Data3;
			
			sysex_message_length += 3;

			handleSysex(ptrKntrl9, sysex_buffer, sysex_message_length);
			
			sysex_message_length = 0;
			break;
		}
	}
}

// TODO Move to settings
uint8_t GetByte(uint8_t *b, uint8_t read_mode)
{
	switch(read_mode)
	{
		case SETTINGS_READ_MODE_MSB:
		return (0b11111110 & eeprom_read_byte(b)) >> 1;
		break;
		case SETTINGS_READ_MODE_LSB:
		return 0b1 & eeprom_read_byte(b);
		break;
		default:
		return eeprom_read_byte(b);
		break;
	}
}

bool MIDI_DumpFirmwareVersion(uint8_t major, uint8_t minor)
{
	// Dump integer over MIDI DIN is not supported yet
	if(!HAL_USBIsConnected()) return false;
	
	uint8_t error;
	
	MIDI_EventPacket_t midiPacket = {
		.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE),
		.Data1 = 0xF0, //< Start SYSEX
		.Data2 = 0x70, //< Firmware dump
		.Data3 = major & 0x7F, //< Major
	};

	error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);

	if (error != ENDPOINT_RWSTREAM_NoError) return false;

	midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_2BYTE);
		midiPacket.Data1 = minor & 0x7F; //< Minor
		midiPacket.Data2 = 0xF7; //< End SYSEX
		midiPacket.Data3 = 0; //< Not used
	
	error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);

	if (error != ENDPOINT_RWSTREAM_NoError) return false;
	
	return true;
}

/*
Dumps all settings into a SYSEX message

read_mode
One of the available read modes:
SETTINGS_READ_MODE_MSB = Read only the most significant bits
SETTINGS_READ_MODE_LSB = Read only the least significant bits
SETTINGS_READ_MODE_NORMAL = Read all data
*/
bool MIDI_DumpSettings(uint8_t read_mode)
{
	// Dump settings over MIDI DIN is not supported yet
	if(!HAL_USBIsConnected()) return false;
	
	uint8_t error;
	uint16_t size = sizeof(eevars.settings);
	int32_t bytesLeft = size;
	
	// The first packet will contain data about the size
	MIDI_EventPacket_t midiPacket = {
		.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE),
		.Data1 = 0xF0, // Start SYSEX
		.Data2 = 0x71 + read_mode, // Meaning Dump
		.Data3 = size & 0x7F,
	};
	
	error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);
	
	// Go through each byte of the settings EEPROM
	// Cut into chunks of 3 bytes each
	for(uint16_t i = 0; i <= size; i+=3)
	{
		bytesLeft = size - i;
		
		// TODO This can be done smarter (however, this is very readable)
		if(bytesLeft >= 3)
		{
			midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE);
			midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			midiPacket.Data2 = GetByte((uint8_t *)(i+1), read_mode);
			midiPacket.Data3 = GetByte((uint8_t *)(i+2), read_mode);
		}
		else if(bytesLeft == 2)
		{
			midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_3BYTE);
			midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			midiPacket.Data2 = GetByte((uint8_t *)(i+1), read_mode);
			midiPacket.Data3 = 0xF7;
		}
		else if(bytesLeft == 1)
		{
			midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_2BYTE);
			midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			midiPacket.Data2 = 0xF7;
			midiPacket.Data3 = 0;
		}
		else if(bytesLeft == 0)
		{
			midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_1BYTE);
			midiPacket.Data1 = 0xF7;
			midiPacket.Data2 = 0;
			midiPacket.Data3 = 0;
		}
		
		error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);
	}

	if (!(Endpoint_IsReadWriteAllowed()))
	{
		Endpoint_ClearIN();
	}
	
	if (error != ENDPOINT_RWSTREAM_NoError) return false;
	
	return true;
}
////
/////*
////Dumps all settings into a SYSEX message
////
////read_mode
////One of the available read modes:
////SETTINGS_READ_MODE_MSB = Read only the most significant bits
////SETTINGS_READ_MODE_LSB = Read only the least significant bits
////SETTINGS_READ_MODE_NORMAL = Read all data
////*/
////bool MIDI_DumpEEPRomObject(uint8_t read_mode, uint8_t *data, uint16_t size)
////{
	////// Dump settings over MIDI DIN is not supported yet
	////if(!HAL_USBIsConnected()) return false;
	////
	////uint8_t error;
	////int32_t bytesLeft = size;
	////
	////// The first packet will contain data about the size
	////MIDI_EventPacket_t midiPacket = {
		////.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE),
		////.Data1 = 0xF0, // Start SYSEX
		////.Data2 = 0x71 + read_mode, // Meaning Dump
		////.Data3 = size & 0x7F,
	////};
	////
	////error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);
	////
	////// Go through each byte of the settings EEPROM
	////// Cut into chunks of 3 bytes each
	////for(uint16_t i = 0; i <= size; i+=3)
	////{
		////bytesLeft = size - i;
		////
		////// TODO This can be done smarter (however, this is very readable)
		////if(bytesLeft >= 3)
		////{
			////midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE);
			////midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			////midiPacket.Data2 = GetByte((uint8_t *)(i+1), read_mode);
			////midiPacket.Data3 = GetByte((uint8_t *)(i+2), read_mode);
		////}
		////else if(bytesLeft == 2)
		////{
			////midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_3BYTE);
			////midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			////midiPacket.Data2 = GetByte((uint8_t *)(i+1), read_mode);
			////midiPacket.Data3 = 0xF7;
		////}
		////else if(bytesLeft == 1)
		////{
			////midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_2BYTE);
			////midiPacket.Data1 = GetByte((uint8_t *)i, read_mode);
			////midiPacket.Data2 = 0xF7;
			////midiPacket.Data3 = 0;
		////}
		////else if(bytesLeft == 0)
		////{
			////midiPacket.Event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_1BYTE);
			////midiPacket.Data1 = 0xF7;
			////midiPacket.Data2 = 0;
			////midiPacket.Data3 = 0;
		////}
		////
		////error = MIDI_Device_SendEventPacket(&KNTRL9_MIDI_Interface, &midiPacket);
	////}
////
	////if (!(Endpoint_IsReadWriteAllowed()))
	////{
		////Endpoint_ClearIN();
	////}
	////
	////if (error != ENDPOINT_RWSTREAM_NoError) return false;
	////
	////return true;
////}


bool MIDI_SendIdentityResponse()
{
	return MIDI_SendSysex(SYSEX_IDENTITY_RESPONSE, sizeof(SYSEX_IDENTITY_RESPONSE) / sizeof(uint8_t)) == ENDPOINT_RWSTREAM_NoError;
}
