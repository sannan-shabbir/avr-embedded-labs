/*
 * Lab3.c
 *
 * Created: 17/03/2022 23:43:13
 * Author : Sannan
 */ 

#include <avr/io.h>

int main()
{
	ADCSRA=0b10000110; //Enabling ADC
	ADMUX=0b01100000; //Reference voltage selection
	PORTB=0xFF; //Enabling port B as output
	PORTC=0xFF;	//Enabling Port C as output
	PORTD=0xFF; //Enabling Port D as output
	
	while(1) //Running a continuous loop to carry out conversion
	{
		ADC_CALC();
	}
}

void ADC_CALC()
{
	ADMUX&=0b11100000;
	ADCSRA|=0b01000000;
	while(ADCSRA&0x40)
	{
		if(ADCH<99)
		{
			PORTB=ADCH;
			PORTC=0x00;
			PORTD=0x00;
		}
		else if(ADCH<199)
		{
			PORTB=0x00;
			PORTC=ADCH;
			PORTD=0x00;
		}
		else
		{
			PORTB=0x00;
			PORTC=0x00;
			PORTD=ADCH;
		}	
	}
}