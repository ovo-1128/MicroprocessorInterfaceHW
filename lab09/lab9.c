#include <reg51.h>
#include <intrins.h>

sbit SW1 = P2^7;
sbit SW2 = P2^6;
sbit SW3 = P2^5;
sbit SW4 = P2^4;
sbit SW5 = P2^3;
sbit SW6 = P2^2;
sbit SW7 = P2^1;
sbit SW8 = P2^0;

unsigned char	a, b, c, bottom;
int i,j;
unsigned char seg15[] = {0xC0,0x0F9,0xA4,0xB0,0x99,0x92,0x82,0x0F8,0x80,0x90,0x88,0x83,0xC6,0xA1,0x86,0x8E};

void delay10ms(int count)   //set time
{
	int i, j;
	for(i=0; i<count; i++)
		for(j=0; j<1940; j++);
}

void main(){
	P0 = 0xFF;
	while(1){
		if(SW1 & SW2){
			a = P2 & 0x0F;
			P0 = seg15[a];
			delay10ms(10);
		}
		else if(SW1 & ~SW2){
			b = P2 & 0x38;
			c = P2 & 0x07;
			b = (b>>3);
			bottom = b + c;
			P0 = seg15[bottom];
			delay10ms(10);
		}
		else if(~SW1 & SW2){
				for(i=0; i <= a; i++){
					P0 = seg15[i];
					delay10ms(50);
				}
		}
		else if(~SW1 & ~SW2){
				for(j=bottom ; j >= 0; j--){
					P0 = seg15[j];
					delay10ms(50);
				}
		}
		else{
			P0 = 0xFF;
		}
	}
}
