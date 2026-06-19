
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <avr/interrupt.h>

#include "lcd.h"
#include "adc.h"
#include "sensors.h"
#include "timers.h"


volatile uint8_t temp_button=0;
volatile uint8_t motion_button=0;
volatile uint8_t sonar_button=0;

uint8_t current_lcd_state=0;
uint8_t previous_lcd_state=0;
uint8_t motion_pressed_counter=0;

uint16_t clock_start=0;


char sec_str[20];
char min_str[20];
char hour_str[20];

void myclock(){
	uint16_t passed_time = t2sec_count - clock_start;
	uint16_t seconds  =  passed_time % 60;
	uint16_t minutes  = (passed_time / 60) % 60;
	uint16_t hours =  passed_time / 3600;

	sprintf(sec_str, "%02d:%02d:%02d", hours, minutes, seconds);
	lcd_putcmd(LCD_SET_CURSOR | 0xC8);
	lcd_puts((uint8_t *)sec_str);
}


int main(void) 
{
	lcd_init();
	timer2_init();
	
	DDRC &= ~(1 << 3);
	
	DDRC &= ~(1 << 4);
	
	DDRC &= ~(1 << 5);

	PORTC |= (1 << 3) | (1 << 4) | (1 << 5);
	
	PCICR |= (1 << PCIE1);
	PCMSK1 |= (1 << PCINT11) | (1 << PCINT12) | (1 << PCINT13);
	sei();
	
	lcd_putcmd(LCD_SET_CURSOR|FIRST_ROW);
	lcd_puts((uint8_t*)"PUT ME TO WORK");

while(1){
if (temp_button)
{
	current_lcd_state = 1;
	
	

if ((current_lcd_state != previous_lcd_state) &&
(current_lcd_state != 2) &&
(current_lcd_state != 3))
{
	lcd_clear_row(FIRST_ROW);
	lcd_clear_row(SECOND_ROW);
	temp_sensor_init();
	clock_start = t2sec_count;  
	previous_lcd_state = current_lcd_state;
	
}
}


if (current_lcd_state == 1)
{
	myclock();
	temp_sensor_main();
}

//MOTION
if (motion_button)
{
	current_lcd_state = 2;


if ((current_lcd_state != previous_lcd_state) &&
(current_lcd_state != 1) &&
(current_lcd_state != 3))
{
	lcd_clear_row(FIRST_ROW);
	lcd_clear_row(SECOND_ROW);
	motion_sensor_init();
	clock_start = t2sec_count;  
	previous_lcd_state = current_lcd_state;
}
}
if (current_lcd_state == 2)
{
	myclock();
	motion_sensor_main();
}




//SONAR
if (sonar_button)
{
	current_lcd_state = 3;



if ((current_lcd_state != previous_lcd_state) &&
(current_lcd_state != 1) &&
(current_lcd_state != 2))
{
	lcd_clear_row(FIRST_ROW);
	lcd_clear_row(SECOND_ROW);
	sonar_sensor_init();
	clock_start = t2sec_count;  
	previous_lcd_state = current_lcd_state;
	
}
}

if (current_lcd_state == 3)
{
	myclock();
	sonar_sensor_main();
}

}
}

ISR(PCINT1_vect)
{
	if (!(PINC & (1 << 3)))
	{
		
		temp_button=1;
		motion_button=0;
		sonar_button=0;
		
	}

	if (!(PINC & (1 << 4)))
	{
		// A4 button pressed
		motion_button=1;
		temp_button=0;
		sonar_button=0;
	}

	if (!(PINC & (1 << 5)))
	{
		sonar_button=1;
		temp_button=0;
		motion_button=0;
	}
}
