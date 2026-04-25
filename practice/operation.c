#include<stdint.h>
#define RCC_BASE      0x40021000
#define RCC_APB2ENR   (*(volatile unsigned int *)(RCC_BASE + 0x18))

#define GPIOC_BASE    0x40011000
#define GPIOC_CRH     (*(volatile unsigned int *)(GPIOC_BASE + 0x04))
#define GPIOC_BSRR    (*(volatile unsigned int *)(GPIOC_BASE + 0x10))

/* Simple delay */
void delay(void)
{
    for(volatile int i = 0; i < 5000; i++);
}

int main(void)
{
    /* Enable GPIOC clock */
    RCC_APB2ENR |= (1 << 4);

    /* Configure PC13 as output */
    GPIOC_CRH &= ~(0x00F00000);
    GPIOC_CRH |=  (1 << 21);//(2<<20)
    uint32_t apsr;
    while(1){
        __asm volatile ("MSR APSR_nzcvq, %0" : : "r"(0) : "cc");

        //code for negative flag N->1

        __asm volatile("MOV R0, #5  \n"
                       "MOV R1, #-6  \n"
                       "ADDS R2,R0,R1 \n"
                       "MRS %0, APSR  \n"
                       :"=r"(apsr)
                       :
                       :"cc"
        );

        if(apsr & 1<<31){
           GPIOC_BSRR= 1<<29; //light on
        }
        else{
            GPIOC_BSRR= 1<<13; //light off
        }
    }

}