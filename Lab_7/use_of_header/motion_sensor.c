#define F_CPU 16000000UL
#include <util/delay.h>
#include <avr/io.h>
#include "lcd.h"
#include "timers.h"

uint8_t current_state=0;
uint8_t previous_state=0;
uint8_t counter=0;


uint32_t previous_millis_for_motion=0;

uint16_t motion_error_counter=0;
uint8_t previous_motion=0;


void motion_sensor_init(void)
{ 
	
	

	DDRD |= (1<<6); //LED
	DDRD |= (1<<4);       // buzzer

	DDRD &= ~(1<<2);     // motion sensor
   

	PORTD |= (1<<2);     // pull-up
	
	DDRC |= (1<<1);			//blue led
	DDRD |= (1<<7);       // red LED output
	DDRC &= ~(1<<2);      // PC5 as input
	PORTC &= ~(1<<2);
	
	lcd_putcmd(LCD_SET_CURSOR|FIRST_ROW);
	lcd_puts((uint8_t*)"MOTION?");
}
	void motion_sensor_main()
	{
		
		uint8_t motion = (PIND & (1<<2));

		if(motion)
		{
				current_state=1;
			
				lcd_putcmd(LCD_SET_CURSOR|SECOND_ROW);
				lcd_puts((uint8_t*)"ALERT!!");

				
				while(counter<4){
					
					PORTD ^= (1<<4);
					PORTD ^= (1<<6);
					_delay_ms(200);
					counter++;
				}
				counter=0;
				
			}
			

		else
		{
			current_state=0;
			PORTD &= ~(1<<6);
			PORTD &= ~(1<<4);

			lcd_putcmd(LCD_SET_CURSOR|SECOND_ROW);
			lcd_puts((uint8_t*)"WAITING");
			
		}
		if(current_state!=previous_state){
			lcd_clear_row(SECOND_ROW);
			previous_state=current_state;
			
		}
		if (!(PINC & (1 << 2)))  // VCC tap pin
		{
			PORTC &= ~(1 << 1);   // power unavailable->red led on
			PORTD |= (1<<7);
		}
		else
		{
			PORTC |= (1 << 1); // power available->blue led on
			PORTD &= ~(1<<7);
		}
	
	
}