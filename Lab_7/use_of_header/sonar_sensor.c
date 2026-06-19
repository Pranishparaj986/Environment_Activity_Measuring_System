#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "lcd.h"
#include "timers.h"

volatile uint8_t echo_timer_state=0;
volatile uint16_t start=0;
volatile uint16_t end=0;
volatile uint16_t echo_time=0;
uint16_t distance=0;
char str[20];

uint32_t previous_millis_for_sonar=0;
uint32_t last_echo_millis = 0;  


uint16_t sonar_error_counter=0;
uint16_t previous_distance=0;

void timer1_init(){
	TCCR1A=0;
	TCCR1B |= (1<<CS11);  //prescaler 8
	
}
void sonar_sensor_init(void){
	timer1_init();
	timer0_init();
	
	DDRD|=(1<<5);//trigger pin
	DDRD&=~(1<<3);//echo pin
	
	
	EICRA|=(1<<ISC10);
	EIMSK|=(1<<INT1);
	sei();
	
	DDRC|=(1<<1);//BLUE
	DDRD|=(1<<7);//RED
	
	lcd_putcmd(LCD_SET_CURSOR | FIRST_ROW);
	lcd_puts((uint8_t *)"DISTANCE");
}
	void sonar_sensor_main(){
		if(echo_timer_state==0){
			PORTD|=(1<<5);
			_delay_us(10);
			PORTD&=~(1<<5);
			_delay_ms(50);
		}
		if(echo_timer_state==2){
			if(echo_time>50000){
				lcd_putcmd(LCD_SET_CURSOR | SECOND_ROW);
				lcd_puts((uint8_t *)"NOT DETECTED");
			}
			
			if ((millis_count - previous_millis_for_sonar) >= 400)
			{
				distance=(echo_time*0.5)/58;
				sprintf(str, "%3dcm", distance);
				lcd_putcmd(LCD_SET_CURSOR | SECOND_ROW);
				lcd_puts((uint8_t *)str);
				previous_millis_for_sonar = millis_count;

			}
			echo_timer_state=0;

		}
		if ((millis_count - last_echo_millis) >= 10000)  // no echo in 10 seconds
		{
			PORTD |= (1 << 7);    // red - sensor dead/no power
			PORTC &= ~(1 << 1);
		}
		else
		{
			PORTC |= (1 << 1);    // blue - sensor alive
			PORTD &= ~(1 << 7);
		}
	
}

ISR(INT1_vect){
	if(echo_timer_state==0){
		start=TCNT1;
		echo_timer_state=1;
	}
	else if(echo_timer_state==1) {
		end=TCNT1;
		echo_time=end-start;
		echo_timer_state=2;
		last_echo_millis=millis_count;
	}
	
}