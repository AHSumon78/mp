#define RCC_base   0x40021000
#define GPIOC_base  0x40011000


#define RCC_APB2ENR (*(volatile unsigned int*)(RCC_base + 0x18))
#define GPIOC_CRH ( *(volatile unsigned int*)(GPIOC_base + 0x04))
#define GPIOC_ODR ( *(volatile unsigned int*)(GPIOC_base + 0x0C))


void delay(unsigned int ms){
	ms *=1000;
while(ms){
	ms--;
}
}

 int main(void){

	//enable peripheral clock

	RCC_APB2ENR |= 0x10;

	// output mode set at 2MHZ 10
	GPIOC_CRH &= 0xFF0FFFFF;
	GPIOC_CRH |= 0XFF2FFFFF;

	while(1){
		GPIOC_ODR ^= 0x2000;
		delay(1000);
	}



}

