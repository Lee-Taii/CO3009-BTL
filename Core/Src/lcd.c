#include "lcd.h"
#include "main.h"

extern I2C_HandleTypeDef hi2c1;

#define LCD_RS   0x01
#define LCD_RW   0x02
#define LCD_EN   0x04
#define LCD_BL   0x08

static uint16_t lcd_i2c_addr = (0x27 << 1);
#define LCD_I2C_ADDR  lcd_i2c_addr

static void lcd_find_addr(void) {
    for (uint8_t a = 0x20; a <= 0x3F; a++) {
        if (a > 0x27 && a < 0x39) continue;
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(a << 1), 2, 10) == HAL_OK) {
            lcd_i2c_addr = (uint16_t)(a << 1);
            return;
        }
    }
}

static void lcd_write_nibble(uint8_t nib, uint8_t rs) {
    uint8_t d = (nib & 0xF0) | LCD_BL | rs;
    uint8_t b[2] = { (uint8_t)(d | LCD_EN), d };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, b, 2, 10);
}

static void lcd_send(uint8_t val, uint8_t rs) {
    uint8_t hi = (val & 0xF0)        | LCD_BL | rs;
    uint8_t lo = ((val << 4) & 0xF0) | LCD_BL | rs;
    uint8_t b[4] = {
        (uint8_t)(hi | LCD_EN), hi,
        (uint8_t)(lo | LCD_EN), lo
    };
    HAL_I2C_Master_Transmit(&hi2c1, LCD_I2C_ADDR, b, 4, 10);
}

static void lcd_cmd(uint8_t cmd)   { lcd_send(cmd, 0);       }
static void lcd_data(uint8_t data) { lcd_send(data, LCD_RS); }

void lcd_init(void) {
    lcd_find_addr();
    HAL_Delay(50);

    lcd_write_nibble(0x30, 0); HAL_Delay(5);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x30, 0); HAL_Delay(1);
    lcd_write_nibble(0x20, 0); HAL_Delay(1);

    lcd_cmd(0x28);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_clear();
}

void lcd_clear(void) {
    lcd_cmd(0x01);
    HAL_Delay(2);
}

void lcd_goto(int row, int col) {
    uint8_t addr = (row == 0 ? 0x00 : 0x40) + (uint8_t)col;
    lcd_cmd(0x80 | addr);
}

void lcd_str(const char *s) {
    while (*s) lcd_data((uint8_t)*s++);
}

void lcd_put_number(int row, int col, int value, int digits) {
    char buf[8];
    if (value < 0) value = 0;
    if (digits > 7) digits = 7;

    for (int i = digits - 1; i >= 0; i--) {
        if (value > 0 || i == digits - 1) {
            buf[i] = '0' + (value % 10);
            value /= 10;
        } else {
            buf[i] = ' ';
        }
    }
    buf[digits] = '\0';

    lcd_goto(row, col);
    lcd_str(buf);
}
