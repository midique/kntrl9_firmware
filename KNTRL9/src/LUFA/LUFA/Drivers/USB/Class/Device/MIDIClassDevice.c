/*
LUFA Library
Copyright (C) Dean Camera, 2017.

dean [at] fourwalledcubicle [dot] com
www.lufa-lib.org
*/

/*
Copyright 2017  Dean Camera (dean [at] fourwalledcubicle [dot] com)

Permission to use, copy, modify, distribute, and sell this
software and its documentation for any purpose is hereby granted
without fee, provided that the above copyright notice appear in
all copies and that both that the copyright notice and this
permission notice and warranty disclaimer appear in supporting
documentation, and that the name of the author not be used in
advertising or publicity pertaining to distribution of the
software without specific, written prior permission.

The author disclaims all warranties with regard to this
software, including all implied warranties of merchantability
and fitness.  In no event shall the author be liable for any
special, indirect or consequential damages or any damages
whatsoever resulting from loss of use, data or profits, whether
in an action of contract, negligence or other tortious action,
arising out of or in connection with the use or performance of
this software.
*/

#define  __INCLUDE_FROM_USB_DRIVER
#include "../../Core/USBMode.h"

#if defined(USB_CAN_BE_DEVICE)

#define  __INCLUDE_FROM_MIDI_DRIVER
#define  __INCLUDE_FROM_MIDI_DEVICE_C
#include "MIDIClassDevice.h"

MIDI_EventPacket_t packets[32];

bool MIDI_Device_ConfigureEndpoints(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo)
{
	memset(&MIDIInterfaceInfo->State, 0x00, sizeof(MIDIInterfaceInfo->State));

	MIDIInterfaceInfo->Config.DataINEndpoint.Type  = EP_TYPE_BULK;
	MIDIInterfaceInfo->Config.DataOUTEndpoint.Type = EP_TYPE_BULK;

	if (!(Endpoint_ConfigureEndpointTable(&MIDIInterfaceInfo->Config.DataINEndpoint, 1)))
	return false;

	if (!(Endpoint_ConfigureEndpointTable(&MIDIInterfaceInfo->Config.DataOUTEndpoint, 1)))
	return false;

	return true;
}

void MIDI_Device_USBTask(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	return;

	#if !defined(NO_CLASS_DRIVER_AUTOFLUSH)
	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataINEndpoint.Address);

	if (Endpoint_IsINReady())
	MIDI_Device_Flush(MIDIInterfaceInfo);
	#endif
}

uint8_t MIDI_Device_SendEventPacket(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, const MIDI_EventPacket_t* const Event)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	return ENDPOINT_RWSTREAM_DeviceDisconnected;

	uint8_t ErrorCode;

	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataINEndpoint.Address);

	if ((ErrorCode = Endpoint_Write_Stream_LE(Event, sizeof(MIDI_EventPacket_t), NULL)) != ENDPOINT_RWSTREAM_NoError)
	return ErrorCode;

	if (!(Endpoint_IsReadWriteAllowed()))
	Endpoint_ClearIN();

	return ENDPOINT_RWSTREAM_NoError;
}

uint8_t MIDI_Device_SendSysexPackages(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, const MIDI_EventPacket_t* Sysex, uint16_t size)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	{
		return ENDPOINT_RWSTREAM_DeviceDisconnected;
	}

	uint8_t ErrorCode;
	uint16_t BytesProcessed = 0;
	
	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataINEndpoint.Address);
	
	while ((ErrorCode = Endpoint_Write_Stream_LE(&Sysex, size, &BytesProcessed)) == ENDPOINT_RWSTREAM_IncompleteTransfer)
	{
		// Stream not yet complete - do other actions here, abort if required
	}
	
	if (!(Endpoint_IsReadWriteAllowed()))
	{
		Endpoint_ClearIN();
	}

	//ErrorCode = Endpoint_Write_Stream_LE(Sysex, size, &BytesProcessed);
	//
	//while (ErrorCode == ENDPOINT_RWSTREAM_IncompleteTransfer)
	//{
	//ErrorCode = Endpoint_Write_Stream_LE(Sysex, size, &BytesProcessed);
	//}
	
	if (ErrorCode != ENDPOINT_RWSTREAM_NoError)
	{
		return ErrorCode;
	}

	return ENDPOINT_RWSTREAM_NoError;
}

uint8_t MIDI_Device_SendSysex(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, const uint8_t* Sysex, uint16_t size)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	{
		return ENDPOINT_RWSTREAM_DeviceDisconnected;
	}

	uint8_t ErrorCode = 0;
	uint16_t BytesProcessed = 0;
	
	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataINEndpoint.Address);
	
	// Cut into chunks of 3 bytes each
	for(uint16_t i = 0; i < size; i+=3)
	{
		uint8_t bytesLeft = size - i;
		
		uint8_t midi_event = 0;
		
		if(bytesLeft >= 4)
		{
			midi_event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_START_3BYTE);
		}
		else if(bytesLeft == 3)
		{
			midi_event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_3BYTE);
		}
		else if(bytesLeft == 2)
		{
			midi_event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_2BYTE);
		}
		else if(bytesLeft == 1)
		{
			midi_event = MIDI_EVENT(0, MIDI_COMMAND_SYSEX_END_1BYTE);
		}
		else
		{
			if (!(Endpoint_IsReadWriteAllowed()))
			{
				Endpoint_ClearIN();
			}

			return ENDPOINT_RWSTREAM_NoError;
		}
		
		MIDI_EventPacket_t midiPacket = {
			midi_event,
			*(Sysex + i),
			size > i + 1 ? *(Sysex + i + 1) : 0,
			size > i + 2 ? *(Sysex + i + 2) : 0,
		};
		
		ErrorCode = MIDI_Device_SendEventPacket(MIDIInterfaceInfo, &midiPacket);

		//packets[(i/3) % sizeof(packets)] = midiPacket;
		//
		//if (i > 0 && i % sizeof(packets) == 0)
		//{
			//while ((ErrorCode = Endpoint_Write_Stream_LE(&packets, sizeof(packets), &BytesProcessed)) == ENDPOINT_RWSTREAM_IncompleteTransfer)
			//{
				//// Stream not yet complete - do other actions here, abort if required
			//}
		//}
		//
		//else if(BytesProcessed <= 3)
		//{
			//while ((ErrorCode = Endpoint_Write_Stream_LE(&packets, (i/3) % sizeof(packets), &BytesProcessed)) == ENDPOINT_RWSTREAM_IncompleteTransfer)
			//{
				//// Stream not yet complete - do other actions here, abort if required
			//}
		//}
	}

	if (!(Endpoint_IsReadWriteAllowed()))
	{
		Endpoint_ClearIN();
	}

	//ErrorCode = Endpoint_Write_Stream_LE(Sysex, size, &BytesProcessed);
	//
	//while (ErrorCode == ENDPOINT_RWSTREAM_IncompleteTransfer)
	//{
	//ErrorCode = Endpoint_Write_Stream_LE(Sysex, size, &BytesProcessed);
	//}
	
	if (ErrorCode != ENDPOINT_RWSTREAM_NoError)
	{
		return ErrorCode;
	}

	return ENDPOINT_RWSTREAM_NoError;
}

uint8_t MIDI_Device_Flush(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	return ENDPOINT_RWSTREAM_DeviceDisconnected;

	uint8_t ErrorCode;

	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataINEndpoint.Address);

	if (Endpoint_BytesInEndpoint())
	{
		Endpoint_ClearIN();

		if ((ErrorCode = Endpoint_WaitUntilReady()) != ENDPOINT_READYWAIT_NoError)
		return ErrorCode;
	}

	return ENDPOINT_READYWAIT_NoError;
}

// TODO refactor bytes to uint8_t. It's now uint16_t because of some library somewhere but I can't see why
bool MIDI_ReceiveMIDIBytes(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, uint8_t *Bytes, uint16_t bufferSize, uint8_t *errorCode, uint16_t *bBytesProcessed)
{
	*errorCode = 0;
	
	if (USB_DeviceState != DEVICE_STATE_Configured)
	{
		return false;
	}

	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataOUTEndpoint.Address);

	uint8_t b;
	uint16_t counter = 0;
	
	if(!Endpoint_IsOUTReceived())
	{
		return false;
	}
	
	if (!Endpoint_IsReadWriteAllowed())
	{
		return false;
	}
	
	if (Endpoint_BytesInEndpoint())
	{
		b = Endpoint_Read_8();
		
		// Set first byte
		*(Bytes) = b;

		counter = 0;
		
		switch(b & 0xF0)
		{
			//case 0xB0:
			//// CC
			//break;
			case 0xF0:
			for(uint16_t i = 1; b != 0xF7; i++)
			{
				if(Endpoint_BytesInEndpoint())
				{
					b = Endpoint_Read_8();
					
					if(i % 4 == 3)
					{
						// TODO : This is the chunk size byte. Do some chunky stuff.
					}
					else
					{
						counter++;
						*(Bytes+counter) = b;
						*bBytesProcessed = counter;
					}
					
				}
				
				if(i > SYSEX_BUFFER_SIZE)
				{
					*errorCode = MIDI_CLASS_DEVICE_BufferOverrun;
					return false;
				}
			}

			// Add last byte (247)
			counter++;
			*(Bytes+counter) = b;
			*bBytesProcessed = counter;
			
			// Clear out the endpoint. Otherwise there probably are bytes for the next midi command so leave them there.
			if (!(Endpoint_BytesInEndpoint()))
			{
				Endpoint_ClearOUT();
			}
			
			*errorCode = MIDI_CLASS_DEVICE_NoError;
			
			return true;

			break;
			default:
			*errorCode = MIDI_CLASS_DEVICE_NoError;
			return false;
		}
		

		if (!(Endpoint_BytesInEndpoint()))
		{
			Endpoint_ClearOUT();
		}
	}

	return false;
}

bool MIDI_Device_ReceiveEventPacket(USB_ClassInfo_MIDI_Device_t* const MIDIInterfaceInfo, MIDI_EventPacket_t* const Event)
{
	if (USB_DeviceState != DEVICE_STATE_Configured)
	{
		return false;
	}

	Endpoint_SelectEndpoint(MIDIInterfaceInfo->Config.DataOUTEndpoint.Address);

	if (!(Endpoint_IsOUTReceived()))
	{
		return false;
	}

	if (!(Endpoint_IsReadWriteAllowed()))
	{
		return false;
	}

	Endpoint_Read_Stream_LE(Event, sizeof(MIDI_EventPacket_t), NULL);

	if (!(Endpoint_IsReadWriteAllowed()))
	{
		Endpoint_ClearOUT();
	}

	return true;
}


#endif

