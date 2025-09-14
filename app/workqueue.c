#include "stdint.h"
#include "stdbool.h"
#include "string.h"
#include <stdlib.h>

#include "stm32f4xx.h" // Device header
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"

#include "workqueue.h"

typedef struct
{
    work_t work;
    void *parameter;
} work_msg_t;

static QueueHandle_t work_msg_queue;

static void work_func(void *parameter)
{
    work_msg_t msg;

    while (1)
    {
        xQueueReceive(work_msg_queue, &msg, portMAX_DELAY);
        msg.work(msg.parameter);
    }
}

void workqueue_init(void)
{
    work_msg_queue = xQueueCreate(16, sizeof(work_msg_t));
    configASSERT(work_msg_queue);

    xTaskCreate(work_func, "workqueue", 1024, NULL, 5, NULL);
}

void workqueue_run(work_t work, void *parameter)
{
    configASSERT(work_msg_queue);

    work_msg_t msg = {work, parameter};

    xQueueSend(work_msg_queue, &msg, portMAX_DELAY);
}