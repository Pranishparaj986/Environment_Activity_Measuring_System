#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>



volatile uint16_t seconds_count=0;
volatile uint16_t millis_count=0; 


volatile uint16_t t2ms_count = 0;
volatile uint16_t t2sec_count = 0;

void timer2_init()
{
	TCCR2A |= (1 << WGM21); // CTC mode

	OCR2A = 249; // 1 ms

	TCCR2B |= (1 << CS22); // prescaler 64

	TIMSK2 |= (1 << OCIE2A); // compare interrupt

	sei();
}


void timer0_init()
{
	TCCR0A |= (1 << WGM01); // CTC mode

	OCR0A = 249; // 1 ms

	TCCR0B |= (1 << CS01) | (1 << CS00); // prescaler 64

	TIMSK0 |= (1 << OCIE0A); // compare interrupt

	sei();
}

ISR(TIMER0_COMPA_vect)
{
	 static uint16_t ms = 0;

	 millis_count++;

	 ms++;

	 if (ms >= 1000)
	 {
		 ms = 0;
		 seconds_count++;
	 }
}

ISR(TIMER2_COMPA_vect)
{
	static uint16_t t2ms = 0;

	t2ms_count++;

	t2ms++;

	if (t2ms >= 1000)
	{
		t2ms = 0;
		t2sec_count++;
	}
}