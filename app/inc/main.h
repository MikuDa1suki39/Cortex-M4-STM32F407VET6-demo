#include "stdint.h"
#include "stdbool.h"
#include "string.h"
#include <stdlib.h>

#include "stm32f4xx.h" // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "workqueue.h"

#include "shell.h"
#include "elog.h"
#include "ringbuffer8.h"
#include "mem_mgnt.h"

#include "board.h"
#include "tim_delay.h"
#include "led.h"
#include "key.h"
#include "usart.h"
#include "timer.h"
#include "rtc.h"

#include "dht11.h"
#include "at24c_i2c.h"
#include "st7789.h"
#include "ui.h"
#include "esp_at.h"
#include "app.h"
#include "page.h"



