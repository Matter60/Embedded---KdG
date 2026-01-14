#include <avr/interrupt.h>
#include <avr/io.h>
#include <util/delay.h>

#include <display.h>
#include <usart.h>
#include <button.h>
#include <buzzer.h>
#include <pot.h>
#include <stdlib.h>
#include <led.h>

// Bank systeem
#define MAX_CREDITS 999
#define START_CREDITS 100
#define MIN_BET 1
#define MAX_BET 10
volatile uint16_t currentCredits = START_CREDITS;
volatile uint8_t currentBet = 1;         // Default bet is 1
volatile uint8_t betAdjustRequested = 0; // Flag for bet adjustment via interrupt
volatile uint8_t betAdjustConfirm = 0;   // Flag for bet confirmation

int game = 0; // 0 = idle, 1 = slotmachine animation
#define VEELVOUD 250
volatile uint32_t counter = 0;

volatile uint32_t lastIdleUpdate = 0;
volatile uint8_t idlePosition = 0;
volatile uint8_t selectedNumber = 1; // chosen number for testing
volatile uint8_t testMode = 0;       // 0 = normal game, 1 = test mode

void idleAnimation()
{
  int frame = 0;
  int numb1 = 0, numb2 = 0, numb3 = 0;
  int frames = 50;
  if ((counter - lastIdleUpdate) >= 20) // every 20ms
  {
    lastIdleUpdate = counter;

    if (frame < frames - 20)
      numb1 = rand() % 9 + 1;
    if (frame < frames - 10)
      numb2 = rand() % 9 + 1;

    numb3 = rand() % 9 + 1;

    int number = numb1 * 100 + numb2 * 10 + numb3;

    clearDisplay();
    writeNumberAndWait(number, 50);

    frame++;
    if (frame >= frames)
      frame = 0; // reset animation
  }
}

void playWinAnimation()
{

  for (int i = 0; i < 4; i++)
  {
    lightUpLed(i);
    playToneDuration(800, 100);
    lightDownLed(i);
    _delay_ms(50);
  }

  for (int i = 3; i >= 0; i--)
  {
    lightUpLed(i);
    playToneDuration(600, 100);
    lightDownLed(i);
    _delay_ms(50);
  }

  lightUpAllLeds();
  playToneDuration(1000, 300);

  for (int i = 0; i < 3; i++)
  {
    lightDownAllLeds();
    playToneDuration(400, 100);
    _delay_ms(100);
    lightUpAllLeds();
    playToneDuration(800, 100);
    _delay_ms(100);
  }

  lightDownAllLeds();
  playToneDuration(523, 150);
  playToneDuration(659, 150);
  playToneDuration(784, 300);
}

// Timer interrupt init
void initTimer()
{
  TCCR2A &= ~_BV(WGM20);
  TCCR2A |= _BV(WGM21); // CTC mode (Clear Timer on Compare Match) 0b00000000
  TCCR2B &= ~_BV(WGM22);

  OCR2A = 249; // interrupt every 1ms (with prescaler 64)  250* 64 / 16000000 = 0.001 second so 1ms

  TIMSK2 |= _BV(OCIE2A); // Enable Compare match A interrupt
  sei();
}

void startTimer()
{
  // prescaler 64 (CS22=1 CS21=0 CS20=0)
  TCCR2B &= ~(_BV(CS22) | _BV(CS21) | _BV(CS20));
  TCCR2B |= _BV(CS22);
}

ISR(TIMER2_COMPA_vect)
{
  counter++;
  if (counter >= VEELVOUD)
  {
    counter = 0;
  }
}

void adjustBet()
{
  printf("\nAdjust your bet (1-10 credits)\n");
  printf("Current bet: %d credits\n", currentBet);
  printf("Use button 0 to decrease, button 1 to increase\n");
  printf("Press button 2 to confirm\n");

  betAdjustConfirm = 0; // Reset confirm flag

  while (!betAdjustConfirm) // Wait for confirmation via interrupt
  {

    if (buttonPushed(0) && currentBet > MIN_BET)
    {
      currentBet--;
      printf("Bet amount: %d credits    \r", currentBet);
      while (buttonPushed(0)) // otherwise bet changes too fast
      {
        _delay_ms(50);
      }
    }
    else if (buttonPushed(1) && currentBet < MAX_BET)
    {
      currentBet++;
      printf("Bet amount: %d credits    \r", currentBet);
      // Debounce
      while (buttonPushed(1))
      {
        _delay_ms(50);
      }
    }
    _delay_ms(50);
  }

  betAdjustRequested = 0; // Reset the request flag
  printf("\nBet confirmed: %d credits\n", currentBet);
}

// Interrupt handler for button 2
ISR(PCINT1_vect)
{
  if (buttonPushed(2))
  {
    if (!betAdjustRequested)
    {
      betAdjustRequested = 1;
    }
    else
    {
      betAdjustConfirm = 1;
    }
  }
}

// by value: copies the numbers to the function
int checkWin(int num1, int num2, int num3)
{
  return (num1 == num2 && num2 == num3);
}

// by reference: modifies the numbers directly via pointer
void generateNumbers(int *numbers, int frame, int frames)
{
  if (frame < frames - 20) // first 10 frames
    numbers[0] = rand() % 9 + 1;
  if (frame < frames - 10) // 20 frames change
    numbers[1] = rand() % 9 + 1;
  numbers[2] = rand() % 9 + 1;
}

void playGame()
{
  // check if there are enough credits
  if (currentCredits < currentBet)
  {
    printf("\nNot enough credits! Current balance: %d, Bet: %d\n", currentCredits, currentBet);
    return;
  }

  // subtract the bet
  currentCredits -= currentBet;
  printf("\nBetting %d credits. Remaining: %d\n", currentBet, currentCredits);

  int frames = 30;

  // dynamic memory for 3 numbers
  int *numbers = (int *)malloc(3 * sizeof(int)); // 12bytes
  if (numbers == NULL)
  {
    printf("\nMemory allocation failed!\n");
    writeStringAndWait("ERR", 1000);
    return;
  }

  // initialize the numbers
  if (testMode)
  {
    numbers[0] = numbers[1] = numbers[2] = selectedNumber;
  }
  else
  {
    numbers[0] = numbers[1] = numbers[2] = 0; // not needed, because we directly put numbers in anyway, takes time
  }

  for (int i = 0; i < frames; i++)
  {
    if (!testMode)
    {
      // by reference: modifies the numbers directly via pointer
      generateNumbers(numbers, i, frames);
    }

    int number = numbers[0] * 100 + numbers[1] * 10 + numbers[2];
    uint16_t potValue = readPotentiometer();
    int delay = 50 + (potValue * 250) / 1023; // delay between 50ms and 300ms
    //  see if delay works based on potentiometer

    if (numbers[0] == numbers[1])
      delay *= 2;

    writeNumberAndWait(number, delay);
  }

  clearDisplay();
  int number = numbers[0] * 100 + numbers[1] * 10 + numbers[2];
  writeNumberAndWait(number, 2000);

  // by value: copies the numbers to the function
  if (checkWin(numbers[0], numbers[1], numbers[2]))
  {
    clearDisplay();
    writeStringAndWait("WIN", 1000);
    // return 3x the bet
    uint16_t winAmount = currentBet * 3;
    currentCredits += winAmount;
    if (currentCredits > MAX_CREDITS)
    {
      currentCredits = MAX_CREDITS;
    }
    printf("\nWINNER! +%d credits! New balance: %d\n", winAmount, currentCredits);
    playWinAnimation();
  }
  else
  {
    writeStringAndWait("LOSE", 1000);
  }

  // Free heap memory
  free(numbers);
}

int main()
{
  initUSART();
  initDisplay();
  enableAllButtons();
  enableAllLeds();
  lightDownAllLeds();
  enableBuzzer();

  initTimer();
  startTimer();
  startPotentiometer();
  enableButtonInterrupt(2);
  sei();

  printf("\n");
  printf("==========================================\n");
  printf("    WELCOME TO THE ONE-ARMED THIEF!\n");
  printf("    Made By Matthias Wuyts \n");
  printf("==========================================\n");
  printf("How to play:\n");
  printf("- Press button 0 to start a game\n");
  printf("- Press button 2 to adjust your bet\n");
  printf("- Use buttons 0/1 to decrease/increase bet\n");
  printf("- Press button 2 again to confirm bet\n");
  printf("- Press button 1 to toggle test mode\n");
  printf("- Turn potentiometer to adjust spin speed\n");
  printf("\nStarting credits: %d\n", START_CREDITS);
  printf("==========================================\n");

  while (1)
  {
    if (game == 0)
    {
      idleAnimation();

      if (counter % 125 == 0)
      {
        printf("\nCredits: %d, Current bet: %d\n", currentCredits, currentBet); // every 125ms
      }

      // Check if bet adjustment is needed
      if (betAdjustRequested)
      {
        adjustBet(); // Perform bet adjustment
      }

      // Button 1: toggle between normal game and test mode
      if (buttonPushed(1))
      {
        testMode = !testMode;
        if (testMode)
        {
          writeStringAndWait("TEST", 500);
          writeNumberAndWait(selectedNumber, 500);
          printf("\nTest mode activated\n");
        }
        else
        {
          writeStringAndWait("NORM", 500);
          printf("\nNormal mode activated\n");
        }
        while (!buttonReleased(1))
        {
          _delay_ms(50);
        }
      }

      // Button 0: start game
      if (buttonPushed(0))
      {
        game = 1;
        playGame();
        game = 0;
        while (!buttonReleased(0))
        {
          _delay_ms(50);
        }
      }
    }
  }

  return 0;
}
