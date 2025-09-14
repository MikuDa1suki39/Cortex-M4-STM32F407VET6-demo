#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "st7789.h"
#include "ui.h"
#include "font.h"
#include "image.h"

#pragma anon_unions

typedef enum
{
    UI_FILL_COLOR,
    UI_WRITE_STRING,
    UI_DRAW_IMAGE,
} ui_action_t;

typedef struct
{
    ui_action_t ui_act;
    union
    {
        struct
        {
            uint16_t x;
            uint16_t y;
            uint16_t width;
            uint16_t height;
            uint16_t color;
        } fillcolor;

        struct
        {
            uint16_t x;
            uint16_t y;
            const char *str;
            uint16_t color;
            uint16_t bg_color;
            const font_t *font;
        } write_sting;

        struct
        {
            uint16_t x;
            uint16_t y;
            const image_t *image;
        } drawimage;
    };
} ui_msg_t;

static QueueHandle_t ui_queue;

static void ui_func(void *parameter)
{
    ui_msg_t ui_msg;

    st7789_init();

    while (1)
    {
        xQueueReceive(ui_queue, &ui_msg, portMAX_DELAY);

        switch (ui_msg.ui_act)
        {
        case UI_FILL_COLOR:
            st7789_fill_color(ui_msg.fillcolor.x,
                              ui_msg.fillcolor.y,
                              ui_msg.fillcolor.width,
                              ui_msg.fillcolor.height,
                              ui_msg.fillcolor.color);
            break;

        case UI_WRITE_STRING:
            st7789_write_string(ui_msg.write_sting.x,
                                ui_msg.write_sting.y,
                                ui_msg.write_sting.str,
                                ui_msg.write_sting.color,
                                ui_msg.write_sting.bg_color,
                                ui_msg.write_sting.font);
            vPortFree((void *)ui_msg.write_sting.str);
            break;

        case UI_DRAW_IMAGE:
            st7789_draw_image(ui_msg.drawimage.x,
                              ui_msg.drawimage.y,
                              ui_msg.drawimage.image);
            break;

        default:
            break;
        }
    }
}

void ui_init(void)
{
    ui_queue = xQueueCreate(16, sizeof(ui_msg_t));
    configASSERT(ui_queue);

    xTaskCreate(ui_func, "ui", 1024, NULL, 8, NULL);
}

void ui_fill_color(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint16_t color)
{
    ui_msg_t msg;
    msg.ui_act = UI_FILL_COLOR;
    msg.fillcolor.x = x;
    msg.fillcolor.y = y;
    msg.fillcolor.width = width;
    msg.fillcolor.height = height;
    msg.fillcolor.color = color;

    xQueueSend(ui_queue, &msg, 0);
}

void ui_write_string(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg_color, const font_t *font)
{
    char *pstr = pvPortMalloc(strlen(str) + 1);
    if (pstr==NULL)
    {
        printf("ui write string failed:%s",str);
        return;
    }

    strcpy(pstr,str);

    ui_msg_t msg;

    msg.ui_act = UI_WRITE_STRING;
    msg.write_sting.x = x;
    msg.write_sting.y = y;
    msg.write_sting.str = pstr;
    msg.write_sting.bg_color = bg_color;
    msg.write_sting.color = color;
    msg.write_sting.font = font;

    xQueueSend(ui_queue, &msg, 0);
}

void ui_draw_image(uint16_t x, uint16_t y, const image_t *image)
{
    ui_msg_t msg;
    msg.ui_act = UI_DRAW_IMAGE;
    msg.drawimage.x = x;
    msg.drawimage.y = y;
    msg.drawimage.image = image;

    xQueueSend(ui_queue, &msg, 0);
}