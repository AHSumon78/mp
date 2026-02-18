#define RCC_BASE (0x40023800)
#define GPIOA_BASE (0x40020000)
#define UART1_BASE (0x40011000)

#define RCC_AHB1ENR (*(volatile unsigned int*)(RCC_BASE+0x30))
#define GPIOA_MODER (*(volatile unsigned int*)(GPIOA_BASE +0x00))
#define GPIOA_AFRH (*(volatile unsigned int*)(GPIO_BASE +0x24))

#define UART1_SR (*(volatile unsigned int*)(UART1_BASE +0x00))
#define UART1_DR (*(volatile unsigned int*)(UART1_BASE + 0x04))
#define UART1_BRR (*(volatile unsigned int*)(UART1_BASE +0x08))
#define UART1_CR1 (*(volatile unsigned int*)(UART1_BASE +0x0c))


#define SYSCLK 16000000U
#define BAUD_RATE 9600U

void UART1_INIT();
unsigned char receive_char();
void receive_string(int n,char *str);

int main(){
  UART1_INIT();
   char str[7];
   char start_char = '0';
   while(start_char!='#'){
    start_char = receive_char();
   }
   receive_string(6,str);
   str[6]='\0';

}
void UART1_INIT(){
  RCC_AHB1ENR |=(1<<0);
  GPIOA_MODER &= ~(1<<20);
  GPIOA_MODER |= (1<<21);

  GPIOA_AFRH &= ~(0xF<<8);
  GPIOA_AFRH |=(0x7<<8);

  RCC_APB2ENR |= (1<<4);

  UART1_BRR = ((SYSCLK + (BAUD_RATE/2))/BAUD_RATE);

  UART1_CR1 |= (1<<2);
  UART1_CR1 |=(1<<13);
}

unsigned char receive_char(){
  while(!(UART1_SR & (1<<5))){}
  return (unsigned char)UART1_DR;
}
void receive_string(int n ,char *str){
  for(int i=0;i<n;i++){
    str[i]=receive_char();
  }
}