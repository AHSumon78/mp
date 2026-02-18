#define RCC_BASE (0x40023800)
#define GPIOB_BASE (0x40020400)
#define I2C1_BASE (0x40005400)

#define RCC_AHB1ENR (*(volatile unsigned int*)(RCC_BASE+ 0x30))
#define RCC_APB1ENR (*(volatile unsigned int*)(RCC_BASE+ 0x40))
#define GPIOB_MODER (*(volatile unsigned int*)(GPIOB_BASE + 0x00))
#define GPIOB_OTYPER (*(volatile unsigned int*)(GPIOB_BASE + 0x04))
#define GPIOB_PUPDR (*(volatile unsigned int*)(GPIOB_BASE + 0x0C))
#define GPIOB_AFRH (*(volatile unsigned int*)(GPIOB_BASE + 0x24))

#define I2C1_CR1  (*(volatile unsigned int*)(I2C1_BASE+ 0x00))
#define I2C1_CR2  (*(volatile unsigned int*)(I2C1_BASE+ 0x4))
#define I2C1_OAR1  (*(volatile unsigned int*)(I2C1_BASE+ 0x08))
#define I2C1_DR  (*(volatile unsigned int*)(I2C1_BASE+ 0x10))
#define I2C1_SR1  (*(volatile unsigned int*)(I2C1_BASE+ 0x14))
#define I2C1_SR2  (*(volatile unsigned int*)(I2C1_BASE+ 0x18))
#define I2C1_CCR  (*(volatile unsigned int*)(I2C1_BASE+ 0x1C))
#define I2C1_TRISE  (*(volatile unsigned int*)(I2C1_BASE+ 0x20))

void I2C1_INIT();
void I2C1_Read(int n,char *str);

int main(){
    I2C1_INIT();
    char str[6];
    while(1){
        I2C1_Read(6,str);
    }
}

void I2C1_INIT(){
    RCC_AHB1ENR |=(1<<1);
    GPIOB_MODER &= ~(0xF<<16);
    GPIOB_MODER |= (0xA<<16);

    GPIOB_OTYPER |=(3<<8);

    GPIOB_PUPDR &=~(0xF <<16);
    GPIOB_PUPDR |=(0x5<<16);

    GPIOB_AFRH  &=~(0xFF<<0);
    GPIOB_AFRH |= (0x44<<0);

    RCC_APB1ENR |=(1<<21);

    I2C1_CR1 |=(1<<15);
    I2C1_CR1 &=~(1<<15);

    I2C1_CR2 |=(1<<4);
    I2C1_OAR1 = (0x12<<1);
    I2C1_OAR1 |=(1<<14);
   
    I2C1_CR1 |=(1<<0);
}

void I2C1_Read(int n, char *str){

     I2C1_CR1 |=(1<<10);

     while(!(I2C1_SR1 & (1<<1))){}
     (void)I2C1_SR2;
     for(int i=0;i<n;i++){
       while(!(I2C1_SR1 & (1<<6))){}
        str[i] = I2C1_DR;
     }

     I2C1_CR1 &=~(1<<10);
     while(!(I2C1_SR1 & (1<<4))){}
    
    (void)I2C1_SR1;
    I2C1_CR1 |= (1<<0);

}












