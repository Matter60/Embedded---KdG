#include <avr/io.h>
#include <stdint.h>

void startPotentiometer()
{
    ADMUX |= (1 << REFS0);                                // set reference voltage. 5V
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // set ADC clock speed. 125KHz
    ADCSRA |= (1 << ADEN);                                // Enable the ADC
}

uint16_t readPotentiometer()
{
    ADCSRA |= (1 << ADSC);                 // start the analog to digital conversion
    loop_until_bit_is_clear(ADCSRA, ADSC); // wait until conversion is done
    uint16_t value = ADC;                  // read the result, we use ADC because it contains both (ADCL and ADCH)
    return value;
}
