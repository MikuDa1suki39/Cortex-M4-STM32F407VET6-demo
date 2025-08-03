#ifndef _KEY_H
#define _KEY_H

typedef struct key_desc
{
    GPIO_TypeDef *port;
    uint16_t pin;
    uint32_t extiline;
    uint8_t extiport;
    uint8_t extipin;
} key_desc_t;

typedef void (*key_press_callback_t)(const key_desc_t *desc);

#define MAX_KEYS 16

void key_init(const key_desc_t *desc);
bool key_press(const key_desc_t *desc);
void wait_key(const key_desc_t *desc);
void key_register(key_press_callback_t callback);

#endif // ! _KEY_H