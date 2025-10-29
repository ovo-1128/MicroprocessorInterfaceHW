#include <reg51.h>
#include <intrins.h>


void delay1ms(int count);

sbit SW1=P2^0;
sbit SW2=P2^1;
sbit SW3=P2^2;
sbit SW4=P2^3;
sbit SW5=P2^4;
sbit SW6=P2^5;
sbit SW7=P2^6;
sbit SW8=P2^7;
sbit Button=P1^0;

unsigned char a;
unsigned char b;
unsigned char temp,result;
int cnt= 0;


void main()
{
	P0 = 0xFF;
	
	while(1){
		
		a = P2 & 0xF0;
		b = P2 & 0x0F;
		
		while(Button == 0){
		delay1ms(10);
			if(Button == 0){
				cnt += 1;
				while(Button == 0);
				delay1ms(10);
				while(Button == 0);
			}
	}
		if((cnt%4)==1){
			result = (a>>4) + b;
			temp = result / 10;
			result = result % 10;
			result += (temp<<4);
			P0=~result;
			//continue;
		}
		else if((cnt%4)==2){
			if((a>>4)> b){
				result = (a>>4) - b;
				temp = result / 10;
				result = result % 10;
				result += (temp<<4);
				P0=~result;
			}
			else if(b > (a>>4)){
				result = b - (a>>4);
				temp = result / 10;
				result = result % 10;
				result += (temp<<4);
				result = result | 0x80;
				P0=~result;
			} 
			else{
					P0 = 0xFF;
			}
			//continue;
		}
		else if((cnt%4) == 3){
			result = (a>>4) & b;
			P0 = ~result;
			//continue;
		}
		else if((cnt%4) == 0){
			result = (a>>4) | b;
			P0 = ~result;
		//continue;
		}
		else{
			P0 = 0xFF;
		}
		
			//continue;
	}
}

void delay1ms(int count){
	int i,j;
	for(i = 0; i < count; i++){
		for(j = 0; j < 1940; j++);
	}
}