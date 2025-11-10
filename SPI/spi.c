#include<LPC21XX.h>
void SPI_INIT(void);
float read_ADC_MCP3204(int );
unsigned char SPIO(unsigned char );
int main()
{
	float f;
	SPI_INIT();
	IOPIN0=1<<7;
	while(1)
	{
		f=read_ADC_MCP3204(0);
	}
}
void SPI_INIT()
{
	PINSEL0=0x1500;
	S0SPCCR=150;
	S0SPCR|=1<<3|1<<4|1<<5;
	IODIR0=1<<7;
	IOSET0=1<<7;
}
float read_ADC_MCP3204(int n)
{
	unsigned char lbyte,hbyte;
	unsigned int adcvalue=0;
	IOCLR0=1<<7;
	SPIO(0x06);
	hbyte=SPIO(n<<6);
	lbyte=SPIO(0x00);
	IOSET0=1<<7;
	adcvalue=((hbyte&0x0f)<<8)|lbyte;
	return ((adcvalue*3.3)/4096);
	
}
unsigned char SPIO(unsigned char data)
{
	unsigned char stat;
	stat=S0SPSR;
	S0SPDR=data;
	while(((S0SPSR>>7)&1)==0);
	return S0SPDR;
}