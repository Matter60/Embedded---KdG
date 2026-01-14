#include <avr/io.h>
#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>

void enableBuzzer()
{
    DDRD |= (1 << PD3);  // Set PD3 as output
    PORTD |= (1 << PD3); // Ensure output is LOW (off)
}

void playToneDuration(float frequency, uint32_t duration)
{
    uint32_t periodInMicro = (uint32_t)(1000000.0 / frequency);
    uint32_t durationInMicro = duration * 1000;
    for (uint32_t time = 0; time < durationInMicro; time += periodInMicro)
    {
        PORTD &= ~(1 << PD3);
        _delay_us(periodInMicro / 2);
        PORTD |= (1 << PD3);
        _delay_us(periodInMicro / 2);
    }
}

void playTone(float frequency)
{
    uint32_t periodInMicro = (uint32_t)(1000000.0 / frequency);
    PORTD &= ~(1 << PD3);
    _delay_us(periodInMicro / 2);
    PORTD |= (1 << PD3);
    _delay_us(periodInMicro / 2);
}