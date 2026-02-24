#include "stm32f051x8.h"

void SysTick_Init(void) {
    SysTick->CTRL = 0; // Disable SysTick
    SysTick->LOAD = 0x00FFFFFF; // Set reload register
    SysTick->VAL = 0; // Reset the SysTick counter value
    SysTick->CTRL = SysTick_CTRL_CLKSOURCE_Msk | SysTick_CTRL_TICKINT_Msk | SysTick_CTRL_ENABLE_Msk; // Enable SysTick
}

void SysTick_Wait(uint32_t delay) {
    if(delay<=1) {return;}
    SysTick->LOAD = delay-1; // Set the reload register
    SysTick->VAL = 0; // Reset the SysTick counter value
    while((SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk) == 0){} // Wait until the COUNTFLAG is set
}