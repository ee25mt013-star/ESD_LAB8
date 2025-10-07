//*****************************************************************************
//
// Startup code for TM4C123GH6PM with CCS
// Modified for Timer0A PWM + GPIOF button interrupts
//
//*****************************************************************************

#include <stdint.h>

// Forward declaration of handlers
void ResetISR(void);
static void NmiSR(void);
static void FaultISR(void);
static void IntDefaultHandler(void);

// Application ISRs
extern void GPIOF_Handler(void);  // Your ISR in main.c

// C runtime init
extern void _c_int00(void);

// Top of stack (defined in linker script)
extern uint32_t __STACK_TOP;

//*****************************************************************************
//
// Vector Table
//
//*****************************************************************************
#pragma DATA_SECTION(g_pfnVectors, ".intvecs")
void (* const g_pfnVectors[])(void) =
{
    (void (*)(void))((uint32_t)&__STACK_TOP), // Initial stack pointer
    ResetISR,            // Reset handler
    NmiSR,               // NMI handler
    FaultISR,            // Hard fault handler
    IntDefaultHandler,   // MPU fault
    IntDefaultHandler,   // Bus fault
    IntDefaultHandler,   // Usage fault
    0,0,0,0,             // Reserved
    IntDefaultHandler,   // SVCall
    IntDefaultHandler,   // Debug monitor
    0,                   // Reserved
    IntDefaultHandler,   // PendSV
    IntDefaultHandler,   // SysTick

    // External interrupts
    IntDefaultHandler,   // GPIO Port A
    IntDefaultHandler,   // GPIO Port B
    IntDefaultHandler,   // GPIO Port C
    IntDefaultHandler,   // GPIO Port D
    IntDefaultHandler,   // GPIO Port E
    IntDefaultHandler,   // UART0
    IntDefaultHandler,   // UART1
    IntDefaultHandler,   // SSI0
    IntDefaultHandler,   // I2C0
    IntDefaultHandler,   // PWM Fault
    IntDefaultHandler,   // PWM Gen 0
    IntDefaultHandler,   // PWM Gen 1
    IntDefaultHandler,   // PWM Gen 2
    IntDefaultHandler,   // Quadrature Encoder 0
    IntDefaultHandler,   // ADC0 Seq 0
    IntDefaultHandler,   // ADC0 Seq 1
    IntDefaultHandler,   // ADC0 Seq 2
    IntDefaultHandler,   // ADC0 Seq 3
    IntDefaultHandler,   // Watchdog
    IntDefaultHandler,   // Timer0A
    IntDefaultHandler,   // Timer0B
    IntDefaultHandler,   // Timer1A
    IntDefaultHandler,   // Timer1B
    IntDefaultHandler,   // Timer2A
    IntDefaultHandler,   // Timer2B
    IntDefaultHandler,   // Analog Comparator 0
    IntDefaultHandler,   // Analog Comparator 1
    IntDefaultHandler,   // Analog Comparator 2
    IntDefaultHandler,   // System Control
    IntDefaultHandler,   // Flash Control
    GPIOF_Handler,       // GPIO Port F <-- mapped here
    IntDefaultHandler,   // GPIO Port G
    IntDefaultHandler,   // GPIO Port H
    IntDefaultHandler,   // UART2
    IntDefaultHandler,   // SSI1
    IntDefaultHandler,   // Timer3A
    IntDefaultHandler,   // Timer3B
    IntDefaultHandler,   // I2C1
    IntDefaultHandler,   // Quadrature Encoder 1
    IntDefaultHandler,   // CAN0
    IntDefaultHandler,   // CAN1
    0,0,                 // Reserved
    IntDefaultHandler,   // Hibernate
    IntDefaultHandler,   // USB0
    IntDefaultHandler,   // PWM Gen 3
    IntDefaultHandler,   // uDMA SW
    IntDefaultHandler,   // uDMA Error
    IntDefaultHandler,   // ADC1 Seq0
    IntDefaultHandler,   // ADC1 Seq1
    IntDefaultHandler,   // ADC1 Seq2
    IntDefaultHandler,   // ADC1 Seq3
    // The rest can remain as IntDefaultHandler if not used
};

//*****************************************************************************
//
// Reset handler: jumps to C runtime init
//
//*****************************************************************************
void ResetISR(void)
{
    __asm("    .global _c_int00\n"
          "    b.w     _c_int00");
}

//*****************************************************************************
//
// Default exception handlers
//
//*****************************************************************************
static void NmiSR(void) { while(1) {} }
static void FaultISR(void) { while(1) {} }
static void IntDefaultHandler(void) { while(1) {} }
