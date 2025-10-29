#include <reg51.h>
#define KBINP P2
void delay1ms(int count){
	int i,j;
	for(i=0;i<count;i++)
		for(j=0;j<122;j++);
}
code unsigned char Sevensegment[] = {
    0xC0, 0xF9, 0xA4, 0xB0, 0x99, 0x92, 0x82, 0xF8, 0x80, 0x90, 0x88, 0x83, 0xC6, 0xA1, 0x86, 0x8E
};
int kbscan()
{
	unsigned char kbp;
	unsigned char scanln[]={0xfe,0xfd,0xfb,0xf7};
	unsigned char row, col,kbtemp;
	kbp=0xff;
	for(row=0;row < 4;row++){
		KBINP=scanln[row];
		kbtemp=KBINP&0xf0;
		if(kbtemp !=0xf0){
			delay1ms(20);
			for(col=0;col<4;col++){
				if(kbtemp==((scanln[col]&0x0f)*16)){
					kbp=row*4+col;
					while((KBINP&0xf0)!=0xf0);
				}
			}
		}
		}
	return kbp;
}
int a=0;
int first=-1;
int second=-1;
int tmp=0;
int flag=0;
void main(){
	P0 = 0xc0;
	while(1){
		a = kbscan();
		if(a != 0xff){
			if(a>=0 && a<=9){
				P0 = Sevensegment[a];
			if(first == -1)
				first = a;
			else
				second = a;
			}
		if(a == 12){
			flag = 1;
		}
		if(a == 13){
			flag = 2;
		}
		if(a == 14){
			flag = 3;
		}
		if(a == 15){
			flag = 4;
		}
		if(a == 10){
			if(flag == 1){
			tmp = first + second;
			}
			else if(flag == 2){
			tmp = first - second;
			}
			else if(flag == 3){
			tmp = first * second;
			}
			else if(flag == 4){
			tmp = first / second;
			}
			if(tmp < 0 || tmp >15){
			P0 = 0x48;}
			else
			P0 = Sevensegment[tmp];
		}
		if(a == 11){
		  P0 = Sevensegment[0];
			first = -1;
			second = -1;
		}
}
}
}
