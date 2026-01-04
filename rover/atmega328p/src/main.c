#define ATMEGA328P
#include "init.h"

void __start() {
  __disable_wdt();
  __init_data();
  __init_bss();

  DDRB |= (1 << BLINK_BIT);
  while (1) {
    PORTB ^= (1 << BLINK_BIT);
    _delay_ms(100);
  }
}
