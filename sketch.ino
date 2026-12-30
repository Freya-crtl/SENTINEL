extern "C"{
  #include "hal_time.h"
  #include "scheduler.h"
}

// Implementing the HAl: time_ms->millis
extern "C"  uint32_t time_ms(void){
  return millis();
}

// Define two tasks
void task_heartbeat(void){
  digitalWrite(PA5,!digitalRead(PA5));
}

void task_placeholder(void){

}

static Task task[]={
  {task_heartbeat,500,0},
  {task_placeholder,1000,0}
};

static const uint8_t TASK_COUNT=sizeof(task)/sizeof(task[0]);

void setup(){
  pinMode(PA5, OUTPUT);
}

void loop(){
  scheduler_run(task,TASK_COUNT);
}