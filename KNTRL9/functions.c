#include "functions.h"

bool compareMidiMessage(uint8_t *a, uint8_t *b, int n)
{
	int ii;
	
	for(ii = 1; ii <= n; ii++)
	{
		if (a[ii] != b[ii]) return false;
	}
	
	return true;
}
