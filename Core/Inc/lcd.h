#ifndef INC_LCD_H_
#define INC_LCD_H_

#include "main.h"
#include <stdint.h>

void lcd_init(void);
void lcd_clear(void);
void lcd_goto(int row, int col);
void lcd_str(const char *s);
void lcd_put_number(int row, int col, int value, int digits);

#endif /* INC_LCD_H_ */
