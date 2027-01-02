#ifndef MONITOR_H
#define MONITOR_H

#include <stdint.h>

typedef enum{
  MON_OK=0,
  MON_ALARM=1
} monitor_state_t;

void monitor_init(void);
void monitor_step(void);
monitor_state_t monitor_get_state(void);

uint16_t monitor_get_high(void);
uint16_t monitor_get_low(void);
uint8_t  monitor_set_thresholds(uint16_t high, uint16_t low);
const char *monitor_get_state_str(void);

#endif