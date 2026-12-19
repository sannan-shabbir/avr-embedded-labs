/*
 * Master_Code.c
 *
 * Created: 04/05/2022 21:07:07
 * Author : Sannan
 */ 

#include <avr/io.h>
#define MOSI 5
#define SS 4
#define SCK 7
	
int main(void)
{
    DDRB=(1<<MOSI)|(1<<SS)|(1<<SCK);
	DDRA=0xFF;
	SPCR=(1<<SPE)|(1<<MSTR)|(1<<SPR0);
	PORTB&=0xEF;
    while (1) 
    {
		SPDR=8;
		while(!(SPSR&(1<<SPIF)));
		PORTA=SPDR;
    }
}

		