#include<stdint.h>
#define RCC_BASE 0x40021000
#define APB2ENR *(volatile unsigned int *) (RCC_BASE+ 0x18)

#define GPIOC_BASE 0x40011000
#define GPIOC_CRH *(volatile unsigned int *) (GPIOC_BASE+ 0x04)
#define GPIOC_BSRR *(volatile unsigned int *) (GPIOC_BASE+ 0x10)

void delay(void){
    for(volatile int i=0; i<5000; i++);
}

int main(){
    APB2ENR |= (1u<<4);
    GPIOC_CRH &= ~(0xF<<20);
    GPIOC_CRH |=(1u<<21);

    uint32_t apsr;

    while (1)
    {
        __asm volatile("MSR APSR_nzcvq, %0": :"r"(0) :"cc");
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
             GPIOC_BSRR = (1u<<29);
             delay();
        }
        else{
            GPIOC_BSRR = (1u<<13);
            delay();
        }



        //zero flag

        __asm volatile(
            "MOV R0, #5     \n"
            "LDR R1, =-5    \n"
            "ADDS R2,R0,R1  \n"
            "MRS %0, APSR   \n"
            :"=r"(apsr)
            :
            :"cc"
        );

        if(apsr & 1u<<30){
             GPIOC_BSRR = (1u<<29);
             delay();
        }
        else{
            GPIOC_BSRR = (1u<<13);
            delay();
        }
       /* =====================================================
           MULTIPLICATION (using MULS)
           Result: 10 * 2 = 20 (Z=0, N=0)
        ===================================================== */
        __asm volatile(
            "MOV R0, #10      \n"
            "MOV R1, #2       \n"
            "MULS R0, R1, R0  \n" // R0 = R1 * R0. Updates Z and N.
            "MRS %0, APSR     \n"
            : "=r"(apsr) :: "r0", "r1", "cc"
        );

        // Turn LED ON if result > 0 (Z=0 and N=0)
        if(!(apsr & (1u << 30)) && !(apsr & (1u << 31))) {
             GPIOC_BSRR = (1u << 29); delay();
        }


      /* --- DIVISION TEST (SDIV) --- */
        __asm volatile(
            "MOV R0, #20      \n"  // Dividend
            "MOV R1, #5       \n"  // Divisor
            "SDIV R2, R0, R1  \n"  // R2 = 20 / 5 = 4
            "CMP R2, #0       \n"  // MANUALLY update flags (Z=0, N=0)
            "MRS %0, APSR     \n"  // Read flags into 'apsr' variable
            : "=r"(apsr)           // Output
            :                      // No inputs
            : "r0", "r1", "r2", "cc" // Clobber list
        );

        // If (Z == 0) and (N == 0), the result (4) is > 0
        if(!(apsr & (1u << 30)) && !(apsr & (1u << 31))) {
             GPIOC_BSRR = (1u << 29); // LED ON
             delay();
        } else {
             GPIOC_BSRR = (1u << 13); // LED OFF
             delay();
        }


        /* --- LOGICAL AND TEST --- */
        __asm volatile(
            "MOV R0, #0x0F    \n"  // 0000 1111
            "MOV R1, #0xF0    \n"  // 1111 0000
            "ANDS R2, R0, R1  \n"  // Result = 0x00 (Updates Z=1)
            "MRS %0, APSR     \n"
            : "=r"(apsr) :: "r0", "r1", "r2", "cc"
        );

        // Check Z flag (Bit 30): LED ON if result is exactly zero
        if(apsr & (1u << 30)) {
             GPIOC_BSRR = (1u << 29); // LED ON
             delay();
        } else {
             GPIOC_BSRR = (1u << 13); // LED OFF
             delay();
        }
        /* --- LOGICAL OR TEST --- */
        __asm volatile(
            "MOV R0, #0x01    \n"  // 0000 0001
            "MOV R1, #0x02    \n"  // 0000 0010
            "ORRS R2, R0, R1  \n"  // Result = 0x03 (Updates Z=0, N=0)
            "MRS %0, APSR     \n"
            : "=r"(apsr) :: "r0", "r1", "r2", "cc"
        );

        // Check Z flag: LED OFF because 0x03 is NOT zero
        if(!(apsr & (1u << 30))) {
             GPIOC_BSRR = (1u << 29); // LED ON
             delay();
        }


    }
    
}