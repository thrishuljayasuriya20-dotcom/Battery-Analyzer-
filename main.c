//#ifndef F_CPU
#define F_CPU 8000000UL // 8 MHz clock speed
//#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <stdio.h>




#define BAUDRATE	9600		//Transmit Baud Rate

//--- Proto Type Declaration ---//

void usart_init(void);		//--- Usart Initialize
void usart_tx(char x);		//--- Usart Transmit
char usart_rx(void);		//--- Usart Receive
void usart_msg(char *c);	//--- Usart Transmit String



volatile int16_t Value;   //global variable

int main(void)
{
	DDRB = 0xff;
	char buffer[8];
	uint8_t x;
	uint16_t ADC_bits;
	
	
	ADC_init();
	usart_init();						//--- Usart initializing
//	usart_msg("Test Run");	//--- Send a set of String
//	usart_tx(0x0d);						//--- Cmd to jump to next line
	
	
	
	while(1)
	{
		PORTB = 0xff;
		
		ADC_bits = ADC_Read(4);
		usart_msg("Voltage : ");
		Value = ADC_bits/204.6;
		
		utoa(Value, buffer, 10);
		x = 0;
		while (buffer[x]) {
			
			usart_tx(buffer[x++]);
		}    usart_tx('\r');
		usart_tx('\n');  
		_delay_ms(500);
		PORTB = 0x00;
		_delay_ms(500);
		
	}
}

void usart_init()
{
	UBRRH = 0x00;						//--- Initialize UBRR value for Baud Rate
	UBRRL = 51;						//--- Baud Rate Set as 9600 by Data Sheet
	UCSRA = 0b00000000;
	UCSRB = (1<<TXEN) | (1<<RXEN);		//--- Transmit and Receive Enable
	UCSRC = (1<<URSEL) | (3<<UCSZ0);	//--- 8 bit data and UCSRC is selected
}

void usart_tx(char x)
{
								//--- Move data to UDR Data Reg
	while (!(UCSRA & (1<<UDRE)));		//--- Check whether UDR is empty
	UDR = x;
}

char usart_rx()
{
	while (!(UCSRA & (1<<RXC)));		//--- Check whether Receive is complete
	return(UDR);						//--- Return Data from UDR
}

void usart_msg(char *c)
{
	while (*c != 0)						//--- Check for null
	usart_tx(*c++);					//--- Increment the pointer
}

void ADC_init()
{
	DDRA=0x00;			// Make ADC port as input
	ADCSRA = 0x87;
	//ADCSRA = (1<<ADEN)|(1<<ADPS2)|(1<<ADPS1)|(1<<ADPS0);
	ADMUX = 0x40;		//	 Vref: Avcc, ADC channel: 0
	
}

void ADC_Read( uint8_t channel )
{
	// Choose ADC-Channel
	ADMUX = (ADMUX & ~(0x1F)) | (channel & 0x1F);
	ADCSRA |= (1<<ADSC);            //   "single conversion "
	while (ADCSRA & (1<<ADSC) ) {}  // wait for conversion
	_delay_ms(10);
	return ADC;                    // return result
}
