#include<lpc21xx.h>
#define pins 0xff
#define rs 1<<8
#define enable 1<<9
void init(void);
void cmd(unsigned char md);
void data(unsigned char d);
void cgram(void);

unsigned char a[]={0x00,0x06,0x0f,0x0f,0x0f,0x06,0x00,0x00};
 unsigned char address[]={0xc0,0x81,0xc2,0x83,0xc4,0x85,0xc6,0x87,0xc8,0x89,0xca,0x8b,0xcc,0x8d,0xce,0x8f};
void delay(unsigned char ms)
{
  T0PR=15000-1;
	T0TCR=0x01;
	while(T0TC<ms);
	T0TCR=0x03;
	T0TCR=0x00;
}

int main()
{ 
	int i=0,count=0;
  IODIR0=pins|rs|enable;
	init();
	cgram();
	//cmd(0x80);
	while(1)
	{
     cmd(address[i]);
		 data(0);
		 delay(1500);
		 cmd(0x01);
	  if(count<15)
			i++;
		else
		 i--;
     count++;
       if(count==30)
          count=0;				 
}

}

void init(void)
{
  cmd(0x01);
	cmd(0x02);
	cmd(0x0c);
	cmd(0x80);
	cmd(0x38);
 }

void cmd(unsigned char md)
{
  IOCLR0=pins;
	IOSET0=md;
	IOCLR0=rs;
	IOSET0=enable;
	delay(2);
	IOCLR0=enable;
}

void data(unsigned char d)
 {
	IOCLR0=pins;
	IOSET0=d;
	IOSET0=rs;
	IOSET0=enable;
	delay(2);
	IOCLR0=enable;
 }

void cgram()
{
 int i=0;
	cmd(0x40);
	for(i=0;i<8;i++)
	 data(a[i]);
}


/*void small()
{
 IOCLR0=pins;
	IOSET0=0x01;
	
	*/

