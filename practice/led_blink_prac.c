#define RCC_BASE 0x40021000
#define APB2ENR *(volatile unsigned int *)(RCC_BASE + 0x18)

#define GPIOC_BASE 0x40011000
#define GPIOC_CRH *(volatile unsigned int *)(GPIOC_BASE + 0x04)
#define GPIOC_BSRR *(volatile unsigned int *)(GPIOC_BASE + 0x10)

void delay(void)
{
    for (volatile int i = 0; i < 500000; i++)
        ;
}

int main()
{
    APB2ENR |= 1u << 4;
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (1u << 21);
    while (1)
    {
        GPIOC_BSRR = (1u << 29); // LIGHT ON
        delay();
        GPIOC_BSRR = (1u << 13);
        delay();
    }
}