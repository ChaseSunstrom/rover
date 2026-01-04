
#ifndef __INIT_H__
#define __INIT_H__

#include "rover_defines.h"
#include "rover_types.h"

#ifdef __cplusplus
extern "C" {
#endif

// Used in all initialization of all binaries
extern uint8_t __data_start;
extern uint8_t __data_load_start;
extern uint8_t __data_end;
extern uint8_t __bss_start;
extern uint8_t __bss_end;

static inline uint8_t __pgm_read_u8_far(uint32_t addr) {
  uint8_t b;
  RAMPZ = (uint8_t)(addr >> 16);
  uint16_t lo = (uint16_t)addr;
  __asm__ __volatile__("mov r30, %A1\n\t" // ZL
                       "mov r31, %B1\n\t" // ZH
                       "elpm %0, Z\n\t"   // read from flash via RAMPZ:Z
                       : "=r"(b)
                       : "r"(lo)
                       : "r30", "r31");
  return b;
}

static inline void __init_data(void) {
  uint8_t *dst = &__data_start;
  uint16_t n = (uint16_t)(&__data_end - &__data_start);
  uint32_t src = (uint32_t)&__data_load_start; // flash LMA
  for (uint16_t i = 0; i < n; ++i) {
    dst[i] = __pgm_read_u8_far(src + i);
  }
}

static inline void __init_bss(void) {
  for (uint8_t *p = &__bss_start; p < &__bss_end; ++p)
    *p = 0;
}

static inline void __disable_wdt() {
  WDTCSR = (1 << 4) | (1 << 3);
  WDTCSR = 0x00;
}

static inline void _delay_ms(uint32_t time) {
  while (time--) {
    for (volatile uint16_t i = 0; i < (CPU_FZ / 4000); i++)
      ;
  }
}

#ifdef __cplusplus
}
#endif

#endif
