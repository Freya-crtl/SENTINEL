#include <hal_time.h>
#include <scheduler.h>

void scheduler_run(Task *task, uint32_t task_count){
  uint32_t now= time_ms();

  for (uint8_t i=0;i<task_count;i++){
    if((uint32_t)(now-task[i].last_run_ms)>=task[i].period_ms){
      task[i].last_run_ms=now;
      task[i].fn();
    }
  }
}


