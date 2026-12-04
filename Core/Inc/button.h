#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include "main.h"

#define NO_OF_BUTTONS 4

#define BTN_MODE_IDX    0
#define BTN_SELECT_IDX  1
#define BTN_INC_IDX     2
#define BTN_DEC_IDX     3

#define DURATION_FOR_AUTO_INCREASING 100

#define BUTTON_IS_PRESSED  GPIO_PIN_RESET
#define BUTTON_IS_RELEASED GPIO_PIN_SET

void button_reading(void);
int is_button_pressed(unsigned char index);
int is_button_press_1s(unsigned char index);

#endif /* INC_BUTTON_H_ */
