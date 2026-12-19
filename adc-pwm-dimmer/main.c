/*
 * GccApplication3.c
 *
 * Created: 06/04/2022 09:23:46
 * Author : Sannan
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>


//int main(void)
//{
	//DDRA=0x00;
	//DDRB=0xFF;
	//TCCR0=0b01100011;
    //while (1) 
    //{
		//OCR0=PINB;
    //}
//}

int main(void)
{
	DDRB=0xFF;
	TCCR0=0b01101011;
	SREG|=0b10000000;
	ADCSRA=0b10001101;
	ADMUX|=0b01100000;
	ADCSRA|= 0b01000000;
	while(1) 
	{
		
	}
}
ISR(ADC_vect)
{
	OCR0 = ADCH;
	ADCSRA|= 0b01000000;
}


