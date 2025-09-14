#include "stm32f4xx.h" // Device header
#include "main.h"

const led_t led0 =
    {
        .clk = RCC_AHB1Periph_GPIOE,
        .port = GPIOE,
        .pin = GPIO_Pin_5,
        .on = Bit_RESET,
        .off = Bit_SET,
};

const led_t led1 = {
    .clk = RCC_AHB1Periph_GPIOE,
    .port = GPIOE,
    .pin = GPIO_Pin_6,
    .on = Bit_RESET,
    .off = Bit_SET,
};

const led_t led2 = {
    .clk = RCC_AHB1Periph_GPIOC,
    .port = GPIOC,
    .pin = GPIO_Pin_13,
    .on = Bit_RESET,
    .off = Bit_SET,
};

const key_desc_t key4 = {
    .port = GPIOE,
    .pin = GPIO_Pin_0,
    .extiport = EXTI_PortSourceGPIOE,
    .extipin = EXTI_PinSource0,
    .extiline = EXTI_Line0,
};

const key_desc_t key3 = {
    .port = GPIOE,
    .pin = GPIO_Pin_1,
    .extiport = EXTI_PortSourceGPIOE,
    .extipin = EXTI_PinSource1,
    .extiline = EXTI_Line1,
};

void board_init(void)
{
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_SYSCFG, ENABLE);

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);

    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2, ENABLE);

    // 启用PWR和备份域时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_PWR, ENABLE);
    PWR_BackupAccessCmd(ENABLE);

    // 配置LSE时钟
    RCC_LSEConfig(RCC_LSE_ON);
    while (RCC_GetFlagStatus(RCC_FLAG_LSERDY) == RESET)
        ; // 等待LSE就绪
    RCC_RTCCLKConfig(RCC_RTCCLKSource_LSE);
}

void borad_func_init(void)
{
    board_init();
    cpu_tick_init();
    usart_init();

    printf("[SYS] Build Date: %s %s\n", __DATE__, __TIME__);

    esp_at_init();

    rtc_init();
    st7789_init();
}