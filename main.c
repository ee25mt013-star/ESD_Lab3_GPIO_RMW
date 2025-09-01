#include <stdint.h>

// ----------- System Control -----------
#define SYSCTL_RCGCGPIO_R   (*((volatile uint32_t *)0x400FE608))
#define SYSCTL_PRGPIO_R     (*((volatile uint32_t *)0x400FEA08))

// ----------- GPIO Port F -----------
#define GPIO_PORTF_LOCK_R   (*((volatile uint32_t *)0x40025520))
#define GPIO_PORTF_CR_R     (*((volatile uint32_t *)0x40025524))
#define GPIO_PORTF_DIR_R    (*((volatile uint32_t *)0x40025400))
#define GPIO_PORTF_DEN_R    (*((volatile uint32_t *)0x4002551C))
#define GPIO_PORTF_PUR_R    (*((volatile uint32_t *)0x40025510))
#define GPIO_PORTF_DATA_R   (*((volatile uint32_t *)0x400253FC))

// ----------- Bit Definitions -----------
#define RED_LED   (1U << 1)
#define BLUE_LED  (1U << 2)
#define GREEN_LED (1U << 3)
#define SW1       (1U << 4)
#define PORTF_CLOCK 0x20
#define ALL_PINS   (RED_LED | BLUE_LED | GREEN_LED | SW1)

int main(void) {
    // 1. Enable clock
    SYSCTL_RCGCGPIO_R |= PORTF_CLOCK;
    while ((SYSCTL_PRGPIO_R & PORTF_CLOCK) == 0);

    // 2. Unlock PF0 if required
    GPIO_PORTF_LOCK_R = 0x4C4F434B;
    GPIO_PORTF_CR_R |= ALL_PINS;

    // 3. Configure directions
    GPIO_PORTF_DIR_R |= RED_LED;    // LED output
    GPIO_PORTF_DIR_R &= ~SW1;       // Switch input

    // 4. Digital enable and pull-up
    GPIO_PORTF_DEN_R |= (RED_LED | SW1);
    GPIO_PORTF_PUR_R |= SW1;

    // 5. Main loop
    while (1) {
        if ((GPIO_PORTF_DATA_R & SW1) == 0) {
            GPIO_PORTF_DATA_R |= RED_LED;  // Turn on LED
        } else {
            GPIO_PORTF_DATA_R &= ~RED_LED; // Turn off LED
        }
    }
}
