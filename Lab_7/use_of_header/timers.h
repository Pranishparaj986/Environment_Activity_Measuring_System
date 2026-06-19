#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>

extern volatile uint16_t seconds_count;
extern volatile uint16_t millis_count;


extern volatile uint16_t t2ms_count;
extern volatile uint16_t t2sec_count;

void timer0_init(void);
void timer2_init();

#endif