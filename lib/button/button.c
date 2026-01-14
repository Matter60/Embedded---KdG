#define __DELAY_BACKWARD_COMPATIBLE__
#include <avr/io.h>
#include <util/delay.h>

void enableButton(int button)
{
    if (button < 0 || button > 2)
        return;
    DDRC &= ~_BV(PC1 + button);

    PORTC |= _BV(PC1 + button);
}

int buttonPushed(int button)
{
    if (bit_is_clear(PINC, PC1 + button))
    {
        _delay_ms(20); // double check for debouncing
        if (bit_is_clear(PINC, PC1 + button))
        {
            return 1; // button is pressed
        }
    }
    return 0; // button is not pressed
}

int buttonReleased(int button)
{
    if (bit_is_set(PINC, PC1 + button))
    {
        _delay_ms(20); // double check for debouncing
        if (bit_is_set(PINC, PC1 + button))
        {
            return 1; // button is released
        }
    }
    return 0; // button is not released
}

void enableAllButtons()
{
    enableButton(0);
    enableButton(1);
    enableButton(2);
}

void enableButtonInterrupt(int button)
{
    PCICR |= (1 << PCIE1);
    PCMSK1 |= (1 << PC1 + button);
}

void enableAllButtonInterrupts()
{
    PCICR |= (1 << PCIE1);
    for (int i = 0; i < 3; i++)
    {
        PCMSK1 |= (1 << (PC1 + i));
    }
}