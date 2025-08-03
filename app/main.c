#include "main.h"

#define stacksize 128
#define taskpriority 1
TaskHandle_t taskhandle;
void task(void *paraeter);

#define stacksize1 32
#define taskpriority1 1
TaskHandle_t taskhandle1;
void task1(void *paraeter);

#define stacksize2 32
#define taskpriority2 2
TaskHandle_t taskhandle2;
void task2(void *paraeter);

#define stacksize3 32
#define taskpriority3 2
TaskHandle_t taskhandle3;
void task3(void *paraeter);

#define stacksize4 32
#define taskpriority4 3
TaskHandle_t taskhandle4;
void task4(void *paraeter);

const char str1[] = "task1";
const char str2[] = "task2";
const char str3[] = "task3";
const char str4[] = "task4";

void freertos_task(void)
{
	xTaskCreate((TaskFunction_t)task,
				(char *)"task",
				(configSTACK_DEPTH_TYPE)stacksize,
				(void *)NULL,
				(UBaseType_t)taskpriority,
				(TaskHandle_t *)&taskhandle);
	vTaskStartScheduler();
}

void task(void *paraeter)
{
	taskENTER_CRITICAL();

	xTaskCreate((TaskFunction_t)task1,
				(char *)"task1",
				(configSTACK_DEPTH_TYPE)stacksize1,
				(void *)NULL,
				(UBaseType_t)taskpriority1,
				(TaskHandle_t *)&taskhandle1);

	xTaskCreate((TaskFunction_t)task2,
				(char *)"task2",
				(configSTACK_DEPTH_TYPE)stacksize2,
				(void *)NULL,
				(UBaseType_t)taskpriority2,
				(TaskHandle_t *)&taskhandle2);

	xTaskCreate((TaskFunction_t)task3,
				(char *)"task3",
				(configSTACK_DEPTH_TYPE)stacksize3,
				(void *)NULL,
				(UBaseType_t)taskpriority3,
				(TaskHandle_t *)&taskhandle3);

	xTaskCreate((TaskFunction_t)task4,
				(char *)"task4",
				(configSTACK_DEPTH_TYPE)stacksize4,
				(void *)NULL,
				(UBaseType_t)taskpriority4,
				(TaskHandle_t *)&taskhandle4);

	vTaskDelete(NULL);

	taskEXIT_CRITICAL();
}

void task1(void *paraeter)
{
	while (1)
	{
		usart_send_string(str1);
		usart_send_string("\r\n");
		led_toggle(&led0);
		vTaskDelay(1000 * 1);
	}
}

void task2(void *paraeter)
{
	while (1)
	{
		usart_send_string(str2);
		usart_send_string("\r\n");
		led_toggle(&led1);
		vTaskDelay(1000 * 2);
	}
}

void task3(void *paraeter)
{
	while (1)
	{
		usart_send_string(str3);
		usart_send_string("\r\n");
		led_toggle(&led2);
		vTaskDelay(1000 * 3);
	}
}

void task4(void *paraeter)
{
	while (1)
	{
		usart_send_string(str4);
		usart_send_string("\r\n");

		vTaskDelay(1000 * 3);
	}
}

static void keycallback(const key_desc_t *key)
{
	if (key == &key3)
	{
		usart_send_string(strkey3);
		led_toggle(&led0);
	}
	else if (key == &key4)
	{
		usart_send_string(strkey4);
		led_toggle(&led1);
	}
}

int main(void)
{
	board_init();
	usart_init();
	key_init(&key3);
	key_init(&key4);
	key_register(keycallback);

	led_init(&led0);
	led_init(&led1);
	led_init(&led2);
	// freertos_task();

	while (1)
	{
	}
}