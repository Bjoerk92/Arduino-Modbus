/**
 * @file main.c
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2025-12-28
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "Arduino_uno.h"
#include "Pins.h"
#include "Timers.h"


#define SEC_1_Counter       (61U) // 61 * 16.384ms = 1.000064s

static uint8_t counter = 0;

static void setupTimer()
{
    Timer_cfg_t timer_cfg = {
        .timer_id               = timer_0,
        .Wave                   = TIMER_8BIT_WGM_NORMAL,
        .prescaler              = clk_div_1024,
        .cmp_mode[Channel_A]    = Normal_mode,
        .cmp_mode[Channel_B]    = Normal_mode,
        .cmp_value[Channel_A]   = 0,
        .cmp_value[Channel_B]   = 0,
        .IRQ_bit_en.timer_8_bit.b.TOIE = true,
    };

    Timer_Init(&timer_cfg);
}


int main(void)
{
    setupTimer();
    Pin_set_direction(LED_BUILDIN, PIN_DIR_OUTPUT);
    
    Pin_write(LED_BUILDIN, PIN_HIGH);
    __enable_IRQ();
    while(1) 
    {
        
    }
    // should never happen that we reach this point, but if we do, return 0 to indicate failure.
    return 0;
}


__IRQ void TIMER0_OVF_IRQ()
{
    counter++;
    if (counter == SEC_1_Counter)
    {
        counter = 0;
        Pin_Toggle(LED_BUILDIN);
    }
}