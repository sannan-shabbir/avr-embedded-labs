/*
 * Slave.c
 *
 * Created: 05/05/2022 00:23:22
 * Author : Sannan
 */ 

#include <avr/io.h>
#define MISO 6

int main(void)
{
    DDRB=(1<<MISO);
	DDRA=0xFF;
	SPCR=(1<<SPE);
	
    while (1) 
    {
		SPDR=31;
		while(!(SPSR&(1<<SPIF)));
		PORTA=SPDR;
    }
}

