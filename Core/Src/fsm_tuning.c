#include "fsm_tuning.h"
#include "fsm_manual.h"
#include "button.h"
#include <stdio.h>
#include "softwaretimer.h"
#include "global.h"
#include "traffic_light.h"
#include "lcd.h"
#include "dht20.h"

#define BLINK_TIMER         1
#define REPEAT_TIMER        2
#define BLINK_PERIOD_MS     250
#define REPEAT_PERIOD_MS    200
#define TIME_MIN            1
#define TIME_MAX            99

typedef struct {
    int         lcd_number;
    const char *lcd_name;
    void      (*blink)(void);
    Mode_t      next_mode;
} TuningMode;

static const TuningMode tuning_modes[] = {
    [MODE_RED]   = { 2, "RED   ", blinkyRed,   MODE_AMBER  },
    [MODE_AMBER] = { 3, "YEL   ", blinkyAmber, MODE_GREEN  },
    [MODE_GREEN] = { 4, "GREEN ", blinkyGreen, MODE_MANUAL },
};

Mode_t mode = MODE_NORMAL;
int temp_time = 0;

static uint8_t lcd_dirty = 1;

static void lcd_clear_screen(void) {
    lcd_goto(0, 0); lcd_str("                ");
    lcd_goto(1, 0); lcd_str("                ");
}

static void display_tuning_lcd(const TuningMode *m, int value) {
    static int last_mode = -1, last_value = -1;
    static float last_temp = -999.0f, last_humi = -999.0f;

    if (!lcd_dirty && last_mode == m->lcd_number && last_value == value
        && last_temp == dht20_temp && last_humi == dht20_humi) {
        return;
    }

    lcd_dirty  = 0;
    last_mode  = m->lcd_number;
    last_value = value;
    last_temp  = dht20_temp;
    last_humi  = dht20_humi;

    char line1[17];
    char line2[17];

    snprintf(line1, sizeof(line1), "MODE %d:%s%02ds", m->lcd_number, m->lcd_name, value);
    snprintf(line2, sizeof(line2), "T:%4.1fC  H:%4.1f%%", dht20_temp, dht20_humi);

    lcd_goto(0, 0);
    lcd_str(line1);
    lcd_goto(1, 0);
    lcd_str(line2);
}

static void enter_mode(Mode_t m) {
    mode = m;
    switch (m) {
        case MODE_RED:   temp_time = red_duration;    break;
        case MODE_AMBER: temp_time = yellow_duration; break;
        case MODE_GREEN: temp_time = green_duration;  break;
        default: break;
    }

    clearAllLEDs();
    timer_flag[BLINK_TIMER]  = 1;
    timer_flag[REPEAT_TIMER] = 1;

    lcd_clear_screen();
    lcd_dirty = 1;

    is_button_pressed(BTN_SELECT_IDX);
    is_button_pressed(BTN_INC_IDX);
    is_button_pressed(BTN_DEC_IDX);

    if (m == MODE_MANUAL) fsm_manual_enter();
}

static void increase_temp(void) {
    temp_time++;
    if (temp_time > TIME_MAX) temp_time = TIME_MIN;
}

static void decrease_temp(void) {
    temp_time--;
    if (temp_time < TIME_MIN) temp_time = TIME_MAX;
}

static void repeat_step(void (*step)(void)) {
    if (timer_flag[REPEAT_TIMER] == 1) {
        setTimer(REPEAT_TIMER, REPEAT_PERIOD_MS);
        step();
    }
}

static void save_value(Mode_t current_mode) {
    if (current_mode == MODE_RED) {
        if (temp_time <= yellow_duration)
            temp_time = yellow_duration + 1;
        red_duration   = temp_time;
        green_duration = red_duration - yellow_duration;
    }
    else if (current_mode == MODE_AMBER) {
        if (temp_time < 1) temp_time = 1;
        if (temp_time >= red_duration)
            temp_time = red_duration - 1;
        yellow_duration = temp_time;
        green_duration  = red_duration - yellow_duration;
    }
    else if (current_mode == MODE_GREEN) {
        if (temp_time < 1) temp_time = 1;
        if (temp_time + yellow_duration > 99)
            temp_time = 99 - yellow_duration;
        green_duration = temp_time;
        red_duration   = green_duration + yellow_duration;
    }
    lcd_dirty = 1;
}

static void handle_modify(Mode_t current_mode) {
    if (is_button_pressed(BTN_INC_IDX)) increase_temp();
    if (is_button_pressed(BTN_DEC_IDX)) decrease_temp();

    if (is_button_press_1s(BTN_INC_IDX)) {
        repeat_step(increase_temp);
    } else if (is_button_press_1s(BTN_DEC_IDX)) {
        repeat_step(decrease_temp);
    }

    if (is_button_pressed(BTN_SELECT_IDX)) {
        save_value(current_mode);
    }
}

static void run_tuning_mode(Mode_t current_mode) {
    const TuningMode *m = &tuning_modes[current_mode];

    handle_modify(current_mode);
    if (timer_flag[BLINK_TIMER] == 1) {
        setTimer(BLINK_TIMER, BLINK_PERIOD_MS);
        m->blink();
    }
    display_tuning_lcd(m, temp_time);
    if (is_button_pressed(BTN_MODE_IDX)) enter_mode(m->next_mode);
}

void fsm_for_input_processing(void) {
    switch (mode) {
        case MODE_NORMAL:
            if (is_button_pressed(BTN_MODE_IDX)) enter_mode(MODE_RED);
            is_button_pressed(BTN_SELECT_IDX);
            is_button_pressed(BTN_INC_IDX);
            is_button_pressed(BTN_DEC_IDX);
            break;

        case MODE_RED:
        case MODE_AMBER:
        case MODE_GREEN:
            run_tuning_mode(mode);
            break;

        case MODE_MANUAL:
            if (fsm_manual_run()) {
                enter_mode(MODE_NORMAL);
                status = INIT;
                clearAllLEDs();
            }
            break;

        default:
            break;
    }
}
