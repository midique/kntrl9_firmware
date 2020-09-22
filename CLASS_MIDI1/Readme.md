/*
 * Readme.md
 *
 * Created: 7/19/2020 01:20:54
 *  Author: Koen
 */
 
 *avrdude write executable*
 "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -carduino -PCOM9 -U flash:w:"$(OutputDirectory)\CLASS_MIDI1.hex":i -b19200

 *avrdude write EEPROM*
 "C:\Program Files (x86)\Arduino\hardware\tools\avr/bin/avrdude" -C"C:\Program Files (x86)\Arduino\hardware\tools\avr/etc/avrdude.conf" -v -patmega32u4 -carduino -PCOM9 -U eeprom:w:"$(OutputDirectory)\CLASS_MIDI1.eep":i -b19200


