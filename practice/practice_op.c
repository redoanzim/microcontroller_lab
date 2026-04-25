
#define RCC_BASE 0x40021000
#define APB2ENR *(volatile unsigned int *) (RCC_BASE+ 0x18)

#define GPIOC_BASE 0x40011000
#define GPIOC_CRH *(volatile unsigned int *) (GPIOC_BASE+ 0x04)
#define GPIOC_BSRR *(volatile unsigned int *) (GPIOC_BASE+ 0x10)

void delay(void){
    for(volatile int i=0; i<500000; i++);
}

int main(){
    APB2ENR |= (1u<<4);
    GPIOC_CRH &= ~(0xF<<20);
    GPIOC_CRH |=(1u<<21);

    unsigned int apsr;
    // summation operation
   __asm volatile("MOV R0, #5   \n"
		   	   	   "LDR R1, =-5  \n"
		   	   	   "ADDS R2,R0,R1  \n"
		   	   	   "MRS %0, APSR   \n"
		   	   	   :"=r"(apsr)
				   :
				   :"cc"

   );
   if(apsr & (1u<<30))
   {
       // Blink 1
       GPIOC_BSRR = (1u<<29); // ON
       delay();
       GPIOC_BSRR = (1u<<13); // OFF
       delay();

       // Blink 2
       GPIOC_BSRR = (1u<<29); // ON
       delay();
       GPIOC_BSRR = (1u<<13); // OFF
       delay();
   }
   else
   {
       GPIOC_BSRR = (1u<<13); // keep OFF
   }

   //checking overflow
   __asm volatile("MOV R0, #5    \n"
                "LDR R1, =10293736315 \n"
                "ADDS R2,R0,R1      \n"
                "MRS %0 , APSR        \n"
                :"=r"(apsr)
                :
                :"cc"
   );
   if(apsr & 1u<<29){
       GPIOC_BSRR = (1u<<29); // ON
       delay();
       GPIOC_BSRR = (1u<<13); // OFF
       delay();
   }

   //division operation

   __asm volatile("MOV R0, #20    \n"
                 "MOV R1, #4      \n"
                 "SDIV R2,R0,R1   \n"
                 "CMP R2, #0      \n"
                 "MRS %0, APSR    \n"
                 :"=r"(apsr)
                 :
                 :"cc"
   );
   if(!(apsr & 1u<<31) && !(apsr & 1u<<30) ){
        GPIOC_BSRR = (1u<<29); // ON
        delay();
        GPIOC_BSRR = (1u<<13); // OFF
        delay();
    }
    else{
        GPIOC_BSRR = (1u<<13); // OFF
        delay();
    }

    //AND operation
    __asm volatile(
                "MOV R0, #0x0F   \n"
                "MOV R1, #0xF0    \n"
                "ANDS R0,R0,R1    \n"
                "MRS %0, APSR    \n"
                :"=r"(apsr)
                :
                :"cc"
    );
    if(apsr & 1u<<30){
            GPIOC_BSRR = (1u<<29); // ON
            delay();
            GPIOC_BSRR = (1u<<13); // OFF
            delay();
    }
    else{
            GPIOC_BSRR = (1u<<13); // OFF
            delay();
    }
    // __asm volatile("MSR APSR_nzcvq, %0"::"r"(0):"cc");
    //OR operation

   
}
