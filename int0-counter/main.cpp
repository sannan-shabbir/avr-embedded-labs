/*
 * GccApplication1.cpp
 *
 * Created: 09/03/2022 22:24:22
 * Author : Sannan
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>
unsigned char z;
int main(void)
{
    PORTA=0xFF;
	GICR=(1<<INT0);
	MCUCR=(0<<ISC11|1<<ISC10);
	SREG=0b10000000;
	
	
    while (1) 
    {
		PORTA=z;
    }
}

ISR(INT0_vect)
{
	z++;
}
