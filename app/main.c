#include "main.h"

#define stacksize 128
#define taskpriority 1
TaskHandle_t taskhandle;
void task(void *paraeter);

#define stacksize1 32
#define taskpriority1 2
TaskHandle_t taskhandle1;
void task1(void *paraeter);

#define stacksize2 32
#define taskpriority2 2
TaskHandle_t taskhandle2;
void task2(void *paraeter);

#define stacksize3 32
#define taskpriority3 7
TaskHandle_t taskhandle3;
void task3(void *paraeter);

const char str1[] = "task1";
const char str2[] = "task2";
const char str3[] = "suspendtask1";
const char str4[] = "resumetask1";

int ret = 0;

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

	taskEXIT_CRITICAL();

	vTaskDelete(NULL);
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

static void keycallback(const key_desc_t *key)
{
	if (key == &key3)
	{
		ret = 3;
	}
	else if (key == &key4)
	{
		ret = 4;
	}
}

void task3(void *paraeter)
{
	while (1)
	{
		if (ret == 3)
		{
		usart_send_string(str3);
		usart_send_string("\r\n");
		vTaskSuspend(taskhandle1);
		ret=0;
		}
		else if (ret == 4)
		{
			usart_send_string(str4);
			usart_send_string("\r\n");
			vTaskResume(taskhandle1);
			ret = 0;
		}
		vTaskDelay(10);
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

	freertos_task();

	while (1)
	{
	}
}