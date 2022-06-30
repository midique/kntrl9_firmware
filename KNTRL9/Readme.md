*IMPORTANT*
This code has been offered to Ampersand for a job application. This is actual production code.

THIS CODE MAY NOT BE COPIED, PUBLISHED OR USED FOR ANY PURPOSE OTHER THAN TO EVALUATE MY CODING SKILLS!

AFTER EVALUATING, PLEASE DELETE THIS CODE FROM ALL DEVICES.

If you would like to see the code working, I will happily show it in person.

Feedback is of course very much welcome :)

This code is a living document, is made and maintained by me (Koen Schepens) alone and is due for refactoring. However, since I'm close to release, a full feature stop 
is active. A refactoring round is planned after the first release.

For the same reason, not all code has been properly documented. When working in a team I tend to document my code better.

*Programming and debugging instructions*

There are three different programmers that I use:
- The Atmel ICE using ISP (-catmelice_isp -Pusb). JTAG can also be used for debugging using Microchip Studio.
- USBasp (-cusbasp -Pusb) https://www.fischl.de/usbasp/
- An arduino with the Arduino as ISP bootloader (-carduino -PCOM? / -cstk500v1 -PCOM?) 
- The bootloader that comes with the atmega using Flip (-p m32u4 -cflip1 -Pusb)

*ATMega bootloader*
When using the ATMega bootloader, you can program the KNTRL9 over USB directly without the need for a programmer. Before programming, you need to enter the bootloader by 
sending the following MIDI SYSEX command (using Pocket MIDI for instance):

F0 00 50 01 60 F7

When succesfull, the controller should blink and the first LED will be green. 

avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\OneDrive\Documents\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200
 
OutputDirectory: "C:\Users\Koen\iCloudDrive\Documents\Midique\Code\KNTRL9\KNTRL9\Release"
 
avrdude -v -patmega32u4 -carduino -PCOM5 -U flash:w:"$(OutputDirectory)\KNTRL9.hex":i -b19200

*Write executable*
avrdude -v -patmega32u4 -carduino -PCOM9 -U flash:w:"$(OutputDirectory)\KNTRL9.hex":i -b19200
avrdude -v -patmega32u4 -carduino -PCOM9 -U flash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200
avrdude -v -p m32u4 -cflip1 -Pusb -U flash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\Release\KNTRL9.hex":i -b19200

*Write EEPROM*
avrdude -v -patmega32u4 -carduino -PCOM9 -U eeprom:w:"$(OutputDirectory)\KNTRL9.eep":i -b19200

*Write bootloader using ICE*
1. You first have to set the lock bits to allow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xF3:m -v

2. Then write the boot loader
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -Ulock:w:0x2F:m -b19200avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Program Files (x86)\Arduino\hardware\arduino\avr/bootloaders/caterina/Caterina-Leonardo.hex":i -Ulock:w:0x2F:m -b19200

3. Then set the lock back to disallow writing to the boot sector
avrdude -catmelice -p m32u4 -B 8 -u -e -U lock:w:0xCF:m -v

4. Fuses
avrdude -v -patmega32u4 -catmelice -Pusb -U lfuse:w:0xFF:m 	-U hfuse:w:0x11:m 	-U efuse:w:0xF8:m

Finally upload the normal program (over USB!)

Or... all in one go:
avrdude -v -patmega32u4 -catmelice -Pusb -Uflash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200 -Ulock:w:0x0F:m 
*Write bootloader using arduino ISP*
When using ISP, the ICE seems not to be working. In this case use the Arduino with ISP loaded.

avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -U lfuse:w:0xFF:m 	-U hfuse:w:0x11:m 	-U efuse:w:0xF8:m
avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -u -e -U lock:w:0xF3:m -v
avrdude -v -pm32u4 -cstk500v1 -PCOM3 -Uflash:w:"C:\Users\Koen\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex":i -b19200
avrdude -cstk500v1 -PCOM3 -pm32u4 -b19200 -u -e -U lock:w:0x0F:m -v

avrdude: safemode: lfuse reads as FF
avrdude: safemode: hfuse reads as D0
avrdude: safemode: efuse reads as CB
avrdude: safemode: Fuses OK (E:CB, H:D0, L:FF)

*Reading fuses*
Read fuses using ICE
avrdude -v -patmega32u4 -catmelice -Pusb -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:i -U lock:r:-:iRead fuses using Arduino
avrdude -v -patmega32u4 -carduino -PCOM3 -U efuse:r:-:i -U lfuse:r:-:i -U hfuse:r:-:i -U lock:r:-:i -b19200Output should be:avrdude: safemode: lfuse reads as 5E
avrdude: safemode: hfuse reads as 91
avrdude: safemode: efuse reads as F3
avrdude: safemode: Fuses OK (E:F3, H:91, L:5E)Read entire Flash and write to fileavrdude -v -patmega32u4 -catmelice -Pusb -U flash:r:theworkingflash.hex:r -b19200

avrdude -v -patmega32u4 -cusbasp -Pusb -b19200 -U hfuse:w:0x91:m 

hexmate "C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_c\KNTRL9\bootloaders\ATMega32U4-usbdevice_dfu-1_0_0.hex" "$(OutputDirectory)\KNTRL9.hex" -Ocombined.hex --edf="C:\Users\Koen\OneDrive\Documents\Midique\Code\kntrl9_bootloader\dat\en_msgs.txt"

avrdude -p m32u4 -cflip1 -Pusb

FUSES
avrdude -v -patmega32u4 -catmelice -Pusb -U lfuse:w:0xFF:m 	-U hfuse:w:0x11:m 	-U efuse:w:0xF8:m
As found on 13.3.2022
-U lfuse:w:0x5E:m 	-U hfuse:w:0x91:m 	-U efuse:w:0xF3:m 

Lock op bootloader
 -U lock:w:0xCF:m 