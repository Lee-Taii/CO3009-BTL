#ifndef INC_SOFTWARETIMER_H_
#define INC_SOFTWARETIMER_H_

#define MAX_TIMERS 10
#define TIMER_TICK_MS 10

extern int timer_flag[MAX_TIMERS];

void setTimer(int index, int duration);
void timerRun(void);

#endif /* INC_SOFTWARETIMER_H_ */
