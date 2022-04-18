There are three different programmers that I use:
- The Atmel ICE (-catmelice_isp -Pusb)
- USBasp (-cusbasp -Pusb) https://www.fischl.de/usbasp/
- An arduino with the Arduino as ISP bootloader (-carduino -PCOM?)
- The bootloader that comes with the atmega using Flip (-p m32u4 -cflip1 -Pusb)

*ATMega bootloader*
When using the ATMega bootloader, you can program the KNTRL9 over USB directly without the need for a programmer. Before programming, you need to enter the bootloader by 
sending the following MIDI SYSEX command (using Pocket MIDI for instance):

F0 00 50 01 60 F7

When succesfull, the controller should blink and the first LED will be green. 

avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\Documents\Code\kntrl9_c\CLASS_MIDI1\Release\CLASS_MIDI1.hex":i -b19200
 

OutputDirectory: "C:\Users\Koen\iCloudDrive\Documents\Midique\Code\CLASS_MIDI1\CLASS_MIDI1\Release"
 
avrdude -v -patmega32u4 -carduino -PCOM5 -U flash:w:"$(OutputDirectory)\CLASS_MIDI1.hex":i -b19200

*Write executable*
avrdude -v -patmega32u4 -carduino -PCOM9 -U flash:w:"$(OutputDirectory)\CLASS_MIDI1.hex":i -b19200
avrdude -v -patmega32u4 -carduino -PCOM9 -U flash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\Release\CLASS_MIDI1.hex":i -b19200
avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\Release\CLASS_MIDI1.hex":i -b19200

*Write EEPROM*
avrdude -v -patmega32u4 -carduino -PCOM9 -U eeprom:w:"$(OutputDirectory)\CLASS_MIDI1.eep":i -b19200

*Write bootloader*
1. You first have to set the lock bits to allow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xF3:m -v

2. Then write the boot loader
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -Ulock:w:0x2F:m -b19200avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Program Files (x86)\Arduino\hardware\arduino\avr/bootloaders/caterina/Caterina-Leonardo.hex":i -Ulock:w:0x2F:m -b19200

3. Then set the lock back to disallow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xCF:m -v

4. Finally upload the normal program (over USB!)

Or... all in one go:
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200 -Ulock:w:0x0F:m 
avrdude: safemode: lfuse reads as FF
avrdude: safemode: hfuse reads as D0
avrdude: safemode: efuse reads as CB
avrdude: safemode: Fuses OK (E:CB, H:D0, L:FF)

Read fuses using ICE
avrdude -v -patmega32u4 -catmelice -Pusb -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:i -U lock:r:-:iRead entire Flash and write to fileavrdude -v -patmega32u4 -catmelice -Pusb -U flash:r:theworkingflash.hex:r -b19200

avrdude -v -patmega32u4 -cusbasp -Pusb -b19200 -U hfuse:w:0x91:m 


hexmate "C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\CLASS_MIDI1\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex" "$(OutputDirectory)\CLASS_MIDI1.hex" -Ocombined.hex --edf="C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_bootloader\dat\en_msgs.txt"


avrdude -p m32u4 -cflip1 -Pusb

FUSES
avrdude -v -patmega32u4 -catmelice -Pusb -U lfuse:w:0xFF:m 	-U hfuse:w:0x11:m 	-U efuse:w:0xF8:m
As found on 13.3.2022
-U lfuse:w:0x5E:m 	-U hfuse:w:0x91:m 	-U efuse:w:0xF3:m 

Lock op bootloader
 -U lock:w:0xCF:m 