#include "signal_generator.h"

//static const char *TAG = "SIGNAL_GEN";



int16_t sinus_16bits(long unsigned int i,uint32_t frequency)
{
	return ((int16_t) (sin(2 * M_PI * i * frequency / _SAMPLE_RATE) * 32767));
}

int16_t cosinus_16bits(long unsigned int i,uint32_t frequency)
{
	return ((int16_t) (cos(2 * M_PI * i * frequency / _SAMPLE_RATE) * 32767));
}
int16_t ramp_16bits(long unsigned int i,uint32_t frequency)
{
	return (int16_t) ((2 / M_PI) * asin(sin(2 * M_PI * frequency * i))*32767);
}













