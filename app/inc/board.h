#ifndef BROAD_H
#define BROAD_H

#include "led.h"
#include "key.h"

extern const led_t led0;

extern const led_t led1;

extern const led_t led2;

extern const key_desc_t key3;

extern const key_desc_t key4;

void board_init(void);

void borad_func_init(void);

#endif // ! BROAD_H