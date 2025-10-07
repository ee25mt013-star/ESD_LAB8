#include <stdint.h>
#include "tm4c123gh6pm.h"

#define SYSCLK      16000000UL   // Default clock after reset (16 MHz)
#define PWM_FREQ    50000UL      // 50 kHz
#define DUTY_STEP   5

volatile int duty_percent = 50;

//------------------------------------------------------
// Update PWM duty cycle
//------------------------------------------------------
void UpdatePWMDuty(void) {
    uint32_t load = SYSCLK / PWM_FREQ;      // Period in ticks
    TIMER0_TAILR_R = load - 1;              // Timer period
    uint32_t match = (load * (100 - duty_percent)) / 100;
    if (match >= load) match = load - 1;
    TIMER0_TAMATCHR_R = match;              // Set duty
}

//------------------------------------------------------
// GPIOF interrupt handler (buttons)
//------------------------------------------------------
void GPIOF_Handler(void) {
    if (GPIO_PORTF_RIS_R & 0x01) { // PF0 (SW2)
        GPIO_PORTF_ICR_R = 0x01;
        if (duty_percent <= 100 - DUTY_STEP) duty_percent += DUTY_STEP;
        UpdatePWMDuty();
    }
    if (GPIO_PORTF_RIS_R & 0x10) { // PF4 (SW1)
        GPIO_PORTF_ICR_R = 0x10;
        if (duty_percent >= DUTY_STEP) duty_percent -= DUTY_STEP;
        UpdatePWMDuty();
    }
}

//------------------------------------------------------
// Main
//------------------------------------------------------
int main(void) {
    // 1. Enable clocks
    SYSCTL_RCGCGPIO_R |= (1<<1) | (1<<5); // Port B + Port F
    SYSCTL_RCGCTIMER_R |= (1<<0);         // Timer0
    while((SYSCTL_PRGPIO_R & (1<<1))==0){}
    while((SYSCTL_PRGPIO_R & (1<<5))==0){}
    while((SYSCTL_PRTIMER_R & (1<<0))==0){}

    // 2. Configure PB6 as T0CCP0 (Timer0A PWM output)
    GPIO_PORTB_AFSEL_R |= (1<<6);
    GPIO_PORTB_PCTL_R &= ~(0xF << 24);
    GPIO_PORTB_PCTL_R |= (0x7 << 24);   // PB6 = T0CCP0
    GPIO_PORTB_DEN_R |= (1<<6);
    GPIO_PORTB_DIR_R |= (1<<6);

    // 3. Configure Timer0A for PWM
    TIMER0_CTL_R &= ~0x01;          // disable Timer0A
    TIMER0_CFG_R = 0x04;            // 16-bit mode
    TIMER0_TAMR_R = 0x0A;           // periodic, PWM mode
    TIMER0_CTL_R |= 0x40;           // enable CCP output (PWM)
    UpdatePWMDuty();
    TIMER0_CTL_R |= 0x01;           // enable Timer0A

    // 4. Configure buttons PF0 & PF4
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= 0x01;        // unlock PF0
    GPIO_PORTF_LOCK_R = 0;
    GPIO_PORTF_DIR_R &= ~(0x11);
    GPIO_PORTF_DEN_R |= 0x11;
    GPIO_PORTF_PUR_R |= 0x11;

    // 5. Configure GPIOF interrupts
    GPIO_PORTF_IS_R &= ~(0x11);     // edge-sensitive
    GPIO_PORTF_IBE_R &= ~(0x11);    // single edge
    GPIO_PORTF_IEV_R &= ~(0x11);    // falling edge
    GPIO_PORTF_ICR_R = 0x11;        // clear any prior flags
    GPIO_PORTF_IM_R |= 0x11;        // unmask
    NVIC_EN0_R |= (1<<30);          // enable IRQ30 (Port F)

    // 6. Infinite loop (PWM runs in hardware)
    while(1) {
        // Idle, all work is done in hardware and ISR
    }
}
