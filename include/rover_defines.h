#ifndef __DEFINES_H__
#define __DEFINES_H__

#ifdef __cplusplus
extern "C" {
#endif

#define _SFR_MEM8(_address) (*(volatile uint8_t *)(_address))
#define _SFR_MEM16(_address) (*(volatile uint16_t *)(_address))
#define SET(port, bit) ((port) |= (uint8_t)(1u << (bit)))
#define CLR(port, bit) ((port) &= ~(uint8_t)(1u << (bit)))

#ifdef ATMEGA328P

#define WDTCSR _SFR_MEM8(0x60)
#define RAMPZ _SFR_MEM8(0x5B)

#define PORTB _SFR_MEM8(0x25)
#define DDRB _SFR_MEM8(0x24)
#define BLINK_BIT (5)
#define CPU_FZ 16000000

#endif

#ifdef __cplusplus
}
#endif

#endif
