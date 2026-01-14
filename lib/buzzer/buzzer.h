#include <avr/io.h>

extern void enableBuzzer();
extern void playToneDuration(float frequency, uint32_t duration);
extern void playTone(float frequency);