#include "fsm_automatic.h"
#include "global.h"
#include "traffic_light.h"

static void show_lights(int lane1_color, int lane2_color) {
    display_LED_lane1(lane1_color);
    display_LED_lane2(lane2_color);
}

static void tick_counters(void) {
    counter_lane1--;
    counter_lane2--;
}

void fsm_automatic_run(void) {
    switch (status) {
        case INIT:
            status = AUTO_RED_GREEN;
            counter_lane1 = red_duration;
            counter_lane2 = green_duration;
            show_lights(RED, GREEN);
            break;

        case AUTO_RED_GREEN:
            tick_counters();
            if (counter_lane2 <= 0) {
                status = AUTO_RED_YELLOW;
                counter_lane2 = yellow_duration;
                show_lights(RED, YELLOW);
            }
            break;

        case AUTO_RED_YELLOW:
            tick_counters();
            if (counter_lane2 <= 0) {
                status = AUTO_GREEN_RED;
                counter_lane1 = green_duration;
                counter_lane2 = red_duration;
                show_lights(GREEN, RED);
            }
            break;

        case AUTO_GREEN_RED:
            tick_counters();
            if (counter_lane1 <= 0) {
                status = AUTO_YELLOW_RED;
                counter_lane1 = yellow_duration;
                show_lights(YELLOW, RED);
            }
            break;

        case AUTO_YELLOW_RED:
            tick_counters();
            if (counter_lane1 <= 0) {
                status = AUTO_RED_GREEN;
                counter_lane1 = red_duration;
                counter_lane2 = green_duration;
                show_lights(RED, GREEN);
            }
            break;

        default:
            break;
    }
}
