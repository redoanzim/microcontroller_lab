#define GPIO_BASE 0x40011000 
#define RCC_BASE 0x40021000
#define APB2ENR *(volatile unsigned int*) (RCC_BASE+ 0x18)
#define GPIOC_CRH *(volatile unsigned int*) (GPIO_BASE+ 0x04)
#define GPIOC_BSRR *(volatile unsigned int*) (GPIO_BASE+ 0x10)
#define DELAY 50000

int main(){
    APB2ENR |= (1U<<4);
    GPIOC_CRH &= ~(0xF<<20);
    // GPIOC_CRH &= ~(1U<<20);
    GPIOC_CRH |= (1U<<21);

    while(1){
        GPIOC_BSRR = (1U<<13);
        for(volatile int i=0; i<DELAY; i++);
      
        GPIOC_BSRR = (1U<<29);
        for(volatile int i=0; i<DELAY; i++);
    }
}