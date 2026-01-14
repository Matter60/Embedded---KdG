# Slot Machine Project

## Project Information

This project was developed for the Embedded Systems course at Karel De grote Hogeschool. The assignment required creating a functional slot machine game using an Arduino Uno microcontroller and the WPSH209 shield.

**Author:** Matthias Wuyts  
**Course:** Embedded (J1)  
**Hardware:** Arduino Uno + WPSH209 Shield

## Description

This is a slot machine implementation featuring:

- Credit system (starting with 100 credits)
- Adjustable betting (1-10 credits per game)
- Animated spinning reels displayed on 7-segment display
- Audio feedback with buzzer
- LED animations for winning combinations
- Test mode for debugging specific number combinations
- Idle animation when not playing

## Hardware Requirements

- Arduino Uno
- WPSH209 Shield with:
  - 7-segment display
  - Push buttons
  - LEDs
  - Buzzer
  - Potentiometer
  - USART communication

## Software Requirements

- PlatformIO Or Arduino IDE

## Project Structure

```
.
├── src/
│   └── main.c           # Main application code
├── lib/                 # Custom libraries
│   ├── display/         # 7-segment display driver
│   ├── usart/           # Serial communication
│   ├── button/          # Button handling
│   ├── buzzer/          # Audio output
│   ├── pot/             # Potentiometer input
│   └── led/             # LED control
├── include/             # Header files
└── platformio.ini       # PlatformIO configuration
```

## Game Features

- **Starting Credits:** 100
- **Minimum Bet:** 1 credit
- **Maximum Bet:** 10 credits
- **Maximum Credits:** 999
- **Win Condition:** Three matching numbers
- **Test Mode:** Available for testing specific combinations

## Usage

1. The game starts in idle mode with an animated display
2. Adjust your bet using the designated button
3. Press the spin button to start the game
4. Watch the reels spin and stop one by one
5. Win credits if all three numbers match
6. Continue playing or adjust your bet for the next round

## License

This project was created for educational purposes as part of the Embedded Systems course.
