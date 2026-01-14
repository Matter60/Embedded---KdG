#define __DELAY_BACKWARD_COMPATIBLE__
#include <util/delay.h>
#include <avr/io.h>

#define NUMBER_OF_LEDS 4

void enableLed(int lednumber)
{
    if (lednumber < 0 || lednumber > NUMBER_OF_LEDS - 1)
        return;
    DDRB |= (1 << (lednumber + 2));
}

void enableLeds(uint8_t ledmask)
{
    DDRB |= (ledmask << 2);
}

void enableAllLeds()
{
    DDRB |= (0x0F << 2); // 0b00001111, 4 leds
}

void lightUpLed(int lednumber)
{
    if (lednumber < 0 || lednumber > NUMBER_OF_LEDS - 1)
        return;
    PORTB &= ~(1 << (lednumber + 2));
}

void lightUpLeds(uint8_t ledmask)
{
    PORTB &= ~(ledmask << 2);
}

void lightUpAllLeds()
{
    PORTB &= ~(0x0F << 2);
}

void lightDownLed(int lednumber)
{
    if (lednumber < 0 || lednumber > NUMBER_OF_LEDS - 1)
        return;
    PORTB |= (1 << (lednumber + 2));
}

void lightDownLeds(uint8_t ledmask)
{
    PORTB |= (ledmask << 2);
}

void lightDownAllLeds()
{
    PORTB |= (0x0F << 2);
}

void dimLed(int lednumber, int percentage, int duration)
{
    int cycles = duration / 10;           // 10 ms per cycle
    int onTime = (percentage * 10) / 100; // time on (ms)
    int offTime = 10 - onTime;            // time off (ms)

    for (int i = 0; i < cycles; i++)
    {
        lightUpLed(lednumber);
        _delay_ms(onTime);

        lightDownLed(lednumber);
        _delay_ms(offTime);
    }
}

void fadeInLed(int lednumber, int duration)
{
    for (int percentage = 0; percentage <= 100; percentage++)
    {
        dimLed(lednumber, percentage, duration / 100); // 100 steps
    }
}

void toggleLed(int lednumber)
{
    PORTB ^= (1 << (lednumber + 2));
}
