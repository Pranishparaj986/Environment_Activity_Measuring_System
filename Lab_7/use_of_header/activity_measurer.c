#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdlib.h>
#include <avr/interrupt.h>
#include <util/delay.h>
#include "lcd.h"
#include "timers.h"
#include "temp_sensor.h"
#include "adc.h"

uint32_t previous_seconds_count=0;
double temperature_reading=0.0;
uint8_t motion_reading=0;
uint8_t sonar_reading=0;

double previous_temp_reading=0.0;
uint8_t previous_sonar_reading=0;

double average_temp=0.0;
uint8_t average_distance=0;
uint8_t average_motion=0;

double activity_percent=0.0;
char activity_percent_str[20];


uint32_t total_time=0;


void activity_measurer_init(){
	//TEMPERATURE
	lcd_init();
	timer0_init();
	adc_and_interrupt_init(0,0,0,0);
	//MOTION
	DDRD &= ~(1<<2);     // motion sensor
	

	PORTD |= (1<<2);
	//SONAR
	timer1_init();
	//timer0_init();
	//one pin high->delay->low : to send ultrasonic sound burst,
	//one pin to measure the time required for echo
	
	DDRD|=(1<<5);//trigger pin
	DDRD&=~(1<<3);//echo pin
	
	
	EICRA|=(1<<ISC10);
	EIMSK|=(1<<INT1);
	sei();
	
	//lcd_putcmd(LCD_SET_CURSOR|SECOND_ROW);
	//lcd_puts((uint8_t*)"hello");
	
}


void activity_measurer_main(){
	
	//TEMPERATURE
	temperature_reading=adc_for_temp();
	
	
	
	//MOTION
	uint8_t motion = (PIND & (1<<2));

	if(motion)
	{
		motion_reading=1;
		
	}
	

	else
	{
		motion_reading=0;
		
	}
	
	
	
	//SONAR
		if(echo_timer_state==0){
			PORTD|=(1<<5);
			_delay_us(10);
			PORTD&=~(1<<5);
			_delay_ms(50);
		}
		if(echo_timer_state==2){
		
			sonar_reading=(echo_time*0.5)/58;
			
			echo_timer_state=0;
		}
	if(((seconds_count-previous_seconds_count)>=5)&&(total_time<10)){
		total_time+=(seconds_count-previous_seconds_count);
		average_temp+=(temperature_reading-previous_temp_reading);
		average_motion+=motion_reading;
		average_distance+=(sonar_reading-previous_sonar_reading);
		
		previous_temp_reading=temperature_reading;
		previous_sonar_reading=sonar_reading;
		previous_seconds_count=seconds_count;
		
		
}


if(total_time>=10){
	//lcd_putcmd(LCD_SET_CURSOR|FIRST_ROW);
	//lcd_puts((uint8_t*)"MEASURED ACTIVITY");
	activity_percent=(average_temp+average_motion+average_distance)/180.0*100.0;
	dtostrf(activity_percent, 4, 2,activity_percent_str);
	lcd_putcmd(LCD_SET_CURSOR|SECOND_ROW);
	lcd_puts((uint8_t*)activity_percent_str);
	/*previous_seconds_count=0;
	total_time = 0;

	average_temp = 0;
	average_motion = 0;
	average_distance = 0;*/

}

}