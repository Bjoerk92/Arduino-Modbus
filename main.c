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
#include "Uart.h"
#include "RegisterMonitor.h"


#define SEC_1_Counter       (61U) // 61 * 16.384ms = 1.000064s
#define REGISTER_MONITOR_SIZE   (8U)  // number of registers in the register monitor


static uint8_t counter = 0;

static uint32_t register_list[REGISTER_MONITOR_SIZE] = {0};
static Register_flag_t flags[REGISTER_MONITOR_SIZE] =
{
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false},
    {.callback_number = 0, .readable = true, .writeable = true, .Write_callback = false}
};


static void setuppins()
{
    Pin_set_direction(LED_BUILDIN, PIN_DIR_OUTPUT);
    Pin_write(LED_BUILDIN, PIN_LOW);
}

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

static void setupUart()
{
    uart_config_t config = 
    {
        .id = USART0,
        .enable = USART_ENABLE_ALL,
        .baudrate = 115200UL,
        .polarity = Rising_edge,
        .parity = Disabled,
        .mode = Asynchronous_double,
        .stop_bits = STOPBIT_1,
        .irq_mask = UART_RX_COMPLETE_IRQ,
        .bitsize = bitsize_8
    };

    uart_init(&config);
}

int main(void)
{
    setuppins();
    setupTimer();
    setupUart();
    RegMon_Init(register_list, NULL, NULL, NULL, flags, REGISTER_MONITOR_SIZE);
    RegMon_write_register(0, 0x12345678);
    RegMon_write_register(1, 0xFF000000);

    __enable_IRQ();
    while(1) {}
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