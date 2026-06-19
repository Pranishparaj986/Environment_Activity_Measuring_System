#define F_CPU 16000000UL
#include <avr/io.h>
#include <stdlib.h>
#include <util/delay.h>
#include <math.h>
#include "lcd.h"
#include "adc.h"
#include "timers.h"
#include "sensors.h"
volatile double temperature=0.0;

char temp_buffer[20];
uint8_t temp_error_counter = 0;
uint8_t temp_ok_counter = 0;
uint8_t temp_error_active = 0;
char seconds_str[3];

uint32_t previous_millis_for_temp=0;

double previous_temp=0.0;


void temp_sensor_init(){
	timer0_init();
	adc_and_interrupt_init(0,0,0,0);
	lcd_putcmd(LCD_SET_CURSOR|FIRST_ROW);
	lcd_puts((uint8_t*)"TEMPERATURE");
	lcd_putcmd(LCD_SET_CURSOR|0xC5);
	lcd_putc((char)223);
	lcd_putcmd(LCD_SET_CURSOR|0xC6);
	lcd_putc((char)67);
	DDRC|=(1<<1);//BLUE
	DDRD|=(1<<7);//RED
}
void temp_sensor_main(){
	temperature=adc_for_temp();
	
	if ((millis_count - previous_millis_for_temp) >= 400)
	{
		if ((fabs(previous_temp - temperature) >= 10.0)||(adc_for_temp()>1020)||(temperature<0))
		{
			 temp_ok_counter = 0;

			 if (temp_error_counter < 4)
			 temp_error_counter++;

			 if (temp_error_counter >= 4)
			 temp_error_active = 1;
		}
		else
		{
			temp_error_counter = 0;

			if (temp_ok_counter < 4)
			temp_ok_counter++;

			if (temp_ok_counter >= 4)
			temp_error_active = 0;
		}

		dtostrf(temperature, 4, 2, temp_buffer);
		lcd_putcmd(LCD_SET_CURSOR | SECOND_ROW);
		lcd_puts((uint8_t *)temp_buffer);

		previous_temp = temperature;
		previous_millis_for_temp = millis_count;
		
		if (temp_error_active)
			{
				PORTD |= (1 << 7);     // red ON
				PORTC &= ~(1 << 1);    // blue OFF
			}
			else
			{
				PORTC |= (1 << 1);     // blue ON
				PORTD &= ~(1 << 7);    // red OFF
			}
	}
	
		
}
	