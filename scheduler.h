#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

typedef void (*task_fn_t)(void);

typedef struct {
  task_fn_t fn;
  uint32_t period_ms;
  uint32_t last_run_ms;
} Task;

void scheduler_run(Task *task, uint32_t task_count);

#endif