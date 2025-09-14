#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "stm32f4xx.h" // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "cpu_tick.h"

#define AT24C02_PAGE_SIZE 128
#define AT24C_address 0xA0

void at24c_init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    memset(&GPIO_InitStructure, 0, sizeof(GPIO_InitTypeDef));

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_8; // SDA and CLK pins
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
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
            /*cpu_delay_ms(10);*/                           \
            vTaskDelay(pdMS_TO_TICKS(1));                   \
            timeout -= 1000;                                \
        }                                                   \
        if (timeout <= 0)                                   \
        {                                                   \
            return false;                                   \
        }                                                   \
    } while (0)

bool at24c_page_write(uint32_t ramaddress, uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C1, ENABLE);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, AT24C_address, I2C_Direction_Transmitter);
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

    return true;
}

bool at24c_page_read(uint32_t ramaddress, uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C1, ENABLE);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, AT24C_address, I2C_Direction_Transmitter);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 1000);

    I2C_SendData(I2C1, (ramaddress >> 8) & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    I2C_SendData(I2C1, ramaddress & 0xff);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);

    I2C_GenerateSTART(I2C1, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);

    I2C_Send7bitAddress(I2C1, AT24C_address, I2C_Direction_Receiver);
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

bool at24c_ramdom_write(uint8_t ramaddress, uint8_t data[], uint32_t length)
{
    uint32_t available_size = AT24C02_PAGE_SIZE - (ramaddress % AT24C02_PAGE_SIZE);
    uint32_t write_size = length > available_size ? available_size : length;

    while (length > 0)
    {
        if (at24c_page_write(ramaddress, data, write_size) == false) // 进行页写操作
            return false;
        ramaddress += write_size;
        data += write_size;
        length -= write_size;
        write_size = length < AT24C02_PAGE_SIZE ? length : AT24C02_PAGE_SIZE;

        // cpu_delay_ms(10); // 等待页写完成，然后写下一页
        vTaskDelay(pdMS_TO_TICKS(10));
    }

    return true;
}

bool at24c_ramdom_read(uint8_t ramaddress, uint8_t data[], uint32_t length)
{
    uint32_t available_size = AT24C02_PAGE_SIZE - (ramaddress % AT24C02_PAGE_SIZE);
    uint32_t read_size = length > available_size ? available_size : length;

    while (length > 0)
    {
        if (at24c_page_read(ramaddress, data, read_size) == false)
            return false;
        ramaddress += read_size;
        data += read_size;
        length -= read_size;
        read_size = length < AT24C02_PAGE_SIZE ? length : AT24C02_PAGE_SIZE;
    }

    return true;
}