#include "stdint.h"
#include "stdbool.h"
#include "string.h"
#include "lvgl.h"
#include "src/drivers/display/ili9341/lv_ili9341.h"

static lv_display_t* lv_ili9341_disp;

static void gui_ili9341_send_cmd(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, const uint8_t *param, size_t param_size)
{
}

static void gui_ili9341_send_color(lv_display_t *disp, const uint8_t *cmd, size_t cmd_size, const uint8_t *param, size_t param_size)
{
}

void gui_lv_ili9341_init()
{
    lv_ili9341_disp = lv_ili9341_create(240, 320, 0, gui_ili9341_send_cmd, gui_ili9341_send_color);
}
