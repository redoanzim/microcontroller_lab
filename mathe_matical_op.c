#define RCC_BASE 0x40021000
#define APB2ENR *(volatile unsigned int *)(RCC_BASE + 0x18)

#define GPIOC_BASE 0x40011000
#define GPIOC_CRH *(volatile unsigned int *)(GPIOC_BASE + 0x04)
#define GPIOC_BSRR *(volatile unsigned int *)(GPIOC_BASE + 0x10)

void delay(void)
{
    for (volatile int i = 0; i < 500000; i++);
}

int main()
{
    APB2ENR |= 1u << 4;
    GPIOC_CRH &= ~(0xF << 20);
    GPIOC_CRH |= (1u << 21);
    // while (1)
    // {
    //     GPIOC_BSRR = (1u << 29); // LIGHT ON
    //     delay();
    //     GPIOC_BSRR = (1u << 13);
    //     delay();
    // }
    unsigned int apsr;


    //addition operation
    __asm volatile(
        "MOV R0, #5     \n"
        "LDR R1, =-6    \n"
        "ADDS R2,R0,R1  \n"
        "MRS %0, APSR   \n"
        :"=r"(apsr)
        :
        :"cc"
    );
    if(apsr & 1u<<31){
            GPIOC_BSRR = (1u << 29); // LIGHT ON
            delay();
            GPIOC_BSRR = (1u << 13);
            delay();
            //  GPIOC_BSRR = (1u << 29); // LIGHT ON
            // delay();
            // GPIOC_BSRR = (1u << 13);
            // delay();
    }
    else{
         GPIOC_BSRR = (1u << 13);
    }
    //subtraction operartion
    unsigned int a,b,result;
    a=5, b=5;
    __asm volatile(
        "SUBS %0, %2, %3  \n"
        "MRS %1, APSR      \n"
        :"=r"(result),"=r"(apsr)
        :"r"(a),"r"(b)
        :"cc"
    );

    if(apsr & 1u<<30){
            GPIOC_BSRR = (1u << 29); // LIGHT ON
            delay();
            GPIOC_BSRR = (1u << 13);
            delay();
    }
    else{
        GPIOC_BSRR = (1u << 13);
    }

    //Multiplication operation
    __asm volatile(
        "MOV R0, #4   \n"
        "MOV R1, #5    \n"
        "MUl R2, R0, R1 \n"
        "CMP R2, #0   \n"
        "MRS %0, APSR  \n"
        :"=r"(apsr)
        :
        :"cc"
    );

    // DIVISION OPERATION
    __asm volatile(
        "MOV R0, #5     \n"
        "MOV R1, #4    \n"
        "SDIV R2,R0,R1  \n"
        "CMP R2,#0      \n"
        "MRS %0, APSR   \n"
        :"=r"(apsr)
        :
        :"cc"
    );

    //AND OPERATION
    __asm volatile(
        "MOV R0, #0x0F     \n"
        "MOV R1, #0xF0    \n"
        "ANDS R2,R0,R1  \n"
        "MRS %0, APSR   \n"
        :"=r"(apsr)
        :
        :"cc"
    );

    //ORR OPERATION
     __asm volatile(
        "MOV R0, #0x00     \n"
        "MOV R1, #0x00    \n"
        "ORRS R2,R0,R1  \n"
        "MRS %0, APSR   \n"
        :"=r"(apsr)
        :
        :"cc"
    );
} 
 
 
 
 
 