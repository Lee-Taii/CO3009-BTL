#include "button.h"
#include "main.h"

typedef struct {
    GPIO_TypeDef  *port;
    uint16_t       pin;
    unsigned char  last;
    unsigned char  filtered;
    uint8_t        pressed_flag;
    uint8_t        hold_flag;
    uint16_t       hold_counter;
} Button;

static Button buttons[NO_OF_BUTTONS] = {
    [BTN_MODE_IDX]   = { BTN_MODE_GPIO_Port,   BTN_MODE_Pin,   BUTTON_IS_RELEASED, BUTTON_IS_RELEASED },
    [BTN_SELECT_IDX] = { BTN_SELECT_GPIO_Port, BTN_SELECT_Pin, BUTTON_IS_RELEASED, BUTTON_IS_RELEASED },
    [BTN_INC_IDX]    = { BTN_INC_GPIO_Port,    BTN_INC_Pin,    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED },
    [BTN_DEC_IDX]    = { BTN_DEC_GPIO_Port,    BTN_DEC_Pin,    BUTTON_IS_RELEASED, BUTTON_IS_RELEASED },
};

void button_reading(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        Button *b = &buttons[i];
        unsigned char raw = HAL_GPIO_ReadPin(b->port, b->pin);

        if (b->last == raw) {
            if (b->filtered == BUTTON_IS_RELEASED && raw == BUTTON_IS_PRESSED) {
                b->pressed_flag = 1;
            }
            b->filtered = raw;
        }
        b->last = raw;

        if (b->filtered == BUTTON_IS_PRESSED) {
            if (b->hold_counter < DURATION_FOR_AUTO_INCREASING) {
                b->hold_counter++;
            } else {
                b->hold_flag = 1;
            }
        } else {
            b->hold_counter = 0;
            b->hold_flag    = 0;
        }
    }
}

int is_button_pressed(unsigned char index) {
    if (index >= NO_OF_BUTTONS) return 0;

    if (buttons[index].pressed_flag == 1) {
        buttons[index].pressed_flag = 0;
        return 1;
    }
    return 0;
}

int is_button_press_1s(unsigned char index) {
    if (index >= NO_OF_BUTTONS) return 0;
    return buttons[index].hold_flag;
}
