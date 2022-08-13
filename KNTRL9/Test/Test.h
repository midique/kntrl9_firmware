/*
 * Test.h
 *
 * Created: 27.07.2022 18:55:55
 *  Author: Koen
 */ 


#ifndef TEST_H_
#define TEST_H_

#define PIND4 4
#define PIND5 5
#define PIND6 6

void eeprom_busy_wait()
{
	
}

void eeprom_update_block (const void *__src, void *__dst, size_t __n)
{
	// TODO Write to file for testing purposes
}

void eeprom_read_block (void *__dst, const void *__src, size_t __n)
{
	// TODO Read from file 
}


#endif /* TEST_H_ */