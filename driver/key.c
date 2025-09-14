
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "stm32f4xx.h"

#include "key.h"
#include "tim_delay.h"

static key_press_callback_t key_press_callback;

static const key_desc_t *key_descriptors[MAX_KEYS];

static uint32_t count_trailing_zeros(uint32_t value)
{
    if (value == 0)
        return 0; // 安全处理

    uint32_t count = 0;
    while ((value & 1) == 0)
    {
        count++;
        value >>= 1;
    }
    return count;
}

static void key_io(const key_desc_t *desc)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    memset(&GPIO_InitStruct, 0, sizeof(GPIO_InitTypeDef));
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IN;
    GPIO_InitStruct.GPIO_Pin = desc->pin;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(desc->port, &GPIO_InitStruct);
    SYSCFG_EXTILineConfig(desc->extiport, desc->extipin);
}

static void key_exti(const key_desc_t *desc)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    memset(&EXTI_InitStructure, 0, sizeof(EXTI_InitTypeDef));
    EXTI_InitStructure.EXTI_Line = desc->extiline;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);
}

static void key_nvic(uint8_t irq_channel)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    memset(&NVIC_InitStructure, 0, sizeof(NVIC_InitTypeDef));
    NVIC_InitStructure.NVIC_IRQChannel = irq_channel;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_Init(&NVIC_InitStructure);
}

// 注册按键到全局数组
void key_init(const key_desc_t *desc)
{
    key_io(desc);
    key_exti(desc);

    // 根据中断线号确定NVIC通道
    uint8_t irq_channel;
    switch (desc->extiline)
    {
    case EXTI_Line0:
        irq_channel = EXTI0_IRQn;
        break;
    case EXTI_Line1:
        irq_channel = EXTI1_IRQn;
        break;
    default:
        return; // 不支持的线路
    }
    key_nvic(irq_channel);

    // 注册描述符：用中断线作为数组索引
    uint32_t line_index = count_trailing_zeros(desc->extiline); // 计算中断线号（0-15）
    if (line_index < MAX_KEYS)
    {
        key_descriptors[line_index] = desc;
    }
}

bool key_press(const key_desc_t *desc)
{
    return (GPIO_ReadInputDataBit(desc->port, desc->pin) == Bit_RESET);
}

void wait_key(const key_desc_t *desc)
{
    while (key_press(desc))
        ;
}

void key_register(key_press_callback_t callback)
{
    key_press_callback = callback;
}

static void handle_key_interrupt(uint32_t line)
{
    uint32_t line_index = count_trailing_zeros(line);
    const key_desc_t *desc = (line_index < MAX_KEYS) ? key_descriptors[line_index] : NULL;

    if (desc && EXTI_GetITStatus(line) == SET)
    {
        if (key_press(desc))
        {
            tim_delay_ms(10);
            if (key_press(desc) && key_press_callback)
            {
                key_press_callback(desc);
                wait_key(desc);
                tim_delay_ms(10);
            }
        }
        EXTI_ClearITPendingBit(line);
    }
}

void EXTI0_IRQHandler()
{
    handle_key_interrupt(EXTI_Line0);
}

void EXTI1_IRQHandler()
{
    handle_key_interrupt(EXTI_Line1);
}