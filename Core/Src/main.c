#include "stm32f4xx.h"
#include "main.h"

#define GPIOCEN (1U << 2)
#define GPIOAEN (1U << 0)

#define LED_SET (1U << 13)
#define LED_RESET (1U << 29)

#define BUTTON (1U << 0) // PA0

int main(void)
{
  // Enable GPIOA and GPIOC clocks
  RCC->AHB1ENR |= GPIOCEN | GPIOAEN;

  // PC13 = output
  GPIOC->MODER &= ~(3U << 26);
  GPIOC->MODER |= (1U << 26);

  // PA0 = input
  GPIOA->MODER &= ~(3U << 0);

  // PA0 = pull-up
  GPIOA->PUPDR &= ~(3U << 0);
  GPIOA->PUPDR |= (1U << 0);

  while (1)
  {
    if (!(GPIOA->IDR & BUTTON))
    {
      // Button pressed
      GPIOC->BSRR = LED_RESET;
    }
    else
    {
      // Button released
      GPIOC->BSRR = LED_SET;
    }
  }
}