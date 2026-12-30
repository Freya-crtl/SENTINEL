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

#endif