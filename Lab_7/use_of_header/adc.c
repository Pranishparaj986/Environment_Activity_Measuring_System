#include <avr/io.h>
#include <avr/interrupt.h>
#include "adc.h"


volatile double adc_value=1.0;
volatile double sensor_temp=0.0;

void adc_and_interrupt_init(int mux3_bit, int mux2_bit, int mux1_bit, int mux0_bit ){
	ADCSRA|=(1<<ADEN);
	ADCSRA|=(1<<ADPS0)|(1<<ADPS1)|(1<<ADPS2);
	ADCSRA|=(1<<ADSC);
	ADCSRA|=(1<<ADIE);
	ADMUX=(1<<REFS0) | (mux3_bit<<MUX3)|(mux2_bit<<MUX2)|(mux1_bit<<MUX1)|(mux0_bit<<MUX0);//channel 2
	sei();
	
}


ISR(ADC_vect){
	adc_value=ADC;
	ADCSRA|=(1<<ADSC);
	
}
double adc_for_temp(){
	sensor_temp=adc_value*0.488;
		
	return sensor_temp;
}