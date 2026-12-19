#include<avr/io.h>
#include<avr/interrupt.h>
#define MOSI 5
#define SCK 7
#define SS 4
int main()
{
	SREG|=0b10000000;
	DDRB=(1<<SS)|(1<<MOSI)|(1<<SCK);
	DDRA=0xFF;
	ADCSRA=0b10001101;
	ADMUX|=0b01100001;
	SPCR=(1<<SPE)|(1<<MSTR)|(1<<SPR0); 
	DDRB=0xFF;
	ADCSRA|= 0b01000000;
	PORTB&=0xEF; // Select SS

	while(1) 
	{
	}
}

ISR(ADC_vect)
{
	SPDR=ADCH; //start transmission
	while(!(SPSR&(1<<SPIF))); //wait transfer finish
	PORTA=SPDR;

	ADCSRA|= 0b01000000;
}








