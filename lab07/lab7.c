#include<reg51.h>
#include<intrins.h>
//#include"BIO.H"

unsigned char _crol_(unsigned char c, unsigned char b);
unsigned char _cror_(unsigned char c, unsigned char b);

#define RR(x)_cror_(x,1);
#define RL(x)_crol_(x,1);


sbit SW1 = P2^7;
sbit SW4 = P2^4;
sbit SW8 = P2^0;


void LED8_RR(int x,y,z);
void LED8_RL(int x,y,z);
void delay10ms(int count);
void delay1ms(int count);

char table[]={0xFF, 0xFE, 0xFC, 0xF8, 0xF0, 0xE0, 0xC0, 0x80, 0x00, 0x01,0x03, 0x07, 0x0F, 0x1F, 0x3F, 0x7F, 0xFF};

void delay10ms(int count){
	int i,j;
	for(i=0;i<count;i++)
				for(j=0;j<1940;j++);
}

void main(){
	while(1){
		//switch(P2){
			//case 0x01 :
		P0 = 0xFF;
		if(~SW1&~SW4&~SW8){
			//case 0x89 :
				int i, j, k, l, m;
				P0 = 0x7F;
				for(i=0; i<8; i++){
					P0 = RL(P0);
					delay10ms(20);
				}
				for(j=1; j<8; j++){
					P0 = RR(P0);
					delay10ms(20);
				}
				P0 = 0x01;
				for(k=0; k<17; k++){
					P0 = table[k];
					delay10ms(20);
				}
				for(l=16; l>=0; l--){
					P0 = table[l];
					delay10ms(20);
				}
				
				P0 = 0x00;
				delay10ms(20);
				P0 = 0xFF;
				delay10ms(20);
				P0 = 0x00;
				delay10ms(20);
				P0 = 0xFF;
				delay10ms(20);
				P0 = 0x00;
				delay10ms(20);
				P0 = 0xFF;
				delay10ms(20);
				
				break;
			}
		else if(~SW1){
				//P2=0x01;
				int i, j;
				P0 = 0x7F;
				for(i=0; i<8; i++){
					P0 = RL(P0);
					delay10ms(20);
				}
				//while(1){
					for(j=1; j<8; j++){
						P0 = RR(P0);
						delay10ms(20);
					}
					//for(i=1; i<8; i++){
					//	P0 = RR(P0);
						//delay10ms(10);
					//}
					//break;
				//}
				break;
			}
			//case 0x08 :
		else if(~SW4){
				//while(1){
					int i,j;
					P0 = 0x01;
					for(i=0; i<16; i++){
						P0 = table[i];
						delay10ms(20);
					}
					for(j=15; j>=0; j--){
						P0 = table[j];
						delay10ms(20);
					}
				//}
				break;
			}
		else if(~SW8){
			//int i;
			//for(i=0; i<2; i++){
			//case 0x80 :
				P0 = 0x00;
				delay10ms(20);
				P0 = 0xFF;
				delay10ms(20);
				P0 = 0x00;
				delay10ms(20);
				break;
			//}
		}		
			//default:
		else{
			P0=0xFF;
		}
	}	
}
