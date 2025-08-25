#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "stm32f4xx.h" // Device header
#include "delay.h"

void i2c_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    memset(&GPIO_InitStructure, 0, sizeof(GPIO_InitTypeDef));

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8; // SDA and CLK pins
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;

    GPIO_Init(GPIOB, &GPIO_InitStructure);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource9, GPIO_AF_I2C1); // SDA
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource8, GPIO_AF_I2C1); // SCL

    I2C_InitTypeDef I2C_InitStructure;
    memset(&I2C_InitStructure, 0, sizeof(I2C_InitTypeDef));
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_InitStructure.I2C_ClockSpeed = 100 * 1000;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;

    I2C_Init(I2C1, &I2C_InitStructure);
    I2C_Cmd(I2C1, ENABLE);
}

#define I2C_CHECK_EVENT(EVENT, TIMEOUT)                     \
    do                                                      \
    {                                                       \
        uint32_t timeout = TIMEOUT;                         \
        while (!I2C_CheckEvent(I2C1, EVENT) && timeout > 0) \
        {                                                   \
            delay_ms(10);                                   \
            timeout -= 10;                                  \
        }                                                   \
                                                            \
        if (timeout <= 0)                                   \
            return false;                                   \
    } while (0)

bool i2c_write(uint16_t deviceaddress, uint16_t ramaddress, uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C1, ENABLE);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, deviceaddress, I2C_Direction_Transmitter);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 1000);

    I2C_SendData(I2C1, (ramaddress >> 8) & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    I2C_SendData(I2C1, ramaddress & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    if (length > 0)
    {
        for (uint32_t i = 0; i < length; i++)
        {
            I2C_SendData(I2C1, data[i]);
            I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);
        }
    }

    I2C_GenerateSTOP(I2C1, ENABLE);

    delay_ms(5);

    return true;
}

bool i2c_read(uint16_t deviceaddress, uint16_t ramaddress, uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C1, ENABLE);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, deviceaddress, I2C_Direction_Transmitter);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 1000);

    I2C_SendData(I2C1, (ramaddress >> 8) & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    I2C_SendData(I2C1, ramaddress & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    I2C_AcknowledgeConfig(I2C1, ENABLE);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, deviceaddress, I2C_Direction_Receiver);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED, 1000);

    if (length > 0)
    {
        for (uint32_t i = 0; i < length; i++)
        {
            if (i == length - 1)
            {
                I2C_AcknowledgeConfig(I2C1, DISABLE);
            }
            while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED))
                ;
            data[i] = I2C_ReceiveData(I2C1);
        }
    }

    I2C_GenerateSTOP(I2C1, ENABLE);

    return true;
}
