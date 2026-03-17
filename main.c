#include <avr/io.h>

int main(void) {
  DDRD = 0xFF;    // Set PORTD as output.
  PORTD |= 0xFF;  // Set all pins of PORTD to HIGH (turn on LEDs).

  while (1) {
  }

  return 0;
}