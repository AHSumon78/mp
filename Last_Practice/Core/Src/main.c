#define RCC_BASE    0x40021000
#define GPIOC_BASE  0x40011000
#define TIM2_BASE	0x40000000


#define RCC_APB2ENR (*(volatile unsigned int* )(RCC_BASE + 0x18))
#define RCC_APB1ENR (*(volatile unsigned int* )(RCC_BASE + 0x1C))

#define GPIOC_CRH  (*(volatile unsigned int* )(GPIOC_BASE + 0x04))
#define GPIOC_ODR  (*(volatile unsigned int* )(GPIOC_BASE + 0x0C))

#define TIM2_CR1   (*(volatile unsigned int* )(TIM2_BASE + 0x00))
#define TIM2_SR	   (*(volatile unsigned int* )(TIM2_BASE + 0x10))
#define TIM2_PSC   (*(volatile unsigned int* )(TIM2_BASE + 0x28))
#define TIM2_ARR   (*(volatile unsigned int* )(TIM2_BASE + 0x2C))


void delay(unsigned int ms){
	TIM2_ARR =ms-1;
	while(1){
		if(TIM2_SR & (1U << 0)){
			TIM2_SR &= ~(1U << 0);
			break;
		}
	}
}

int main(void){

	RCC_APB2ENR |= 0x10;//enable GPIO
	RCC_APB1ENR |= 0x1;

	GPIO_CRH &= 0xFF0FFFFF;
	GPIO_CRH |= 0x00200000; // setting pin 13 to max 2 MHZ

	TIM2_PSC = 7999;// making timer 2 1 KHZ
	TIM2_ARR =50;// initial auto reload
	TIM2_CR1 |=0x1;

	while(1){
		GPIOC_ODR ^= 0x2000;
		delay(1000);
	}



}
