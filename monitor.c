#include "monitor.h"
#include "hal_io.h"
#include "log.h"

#define  ALARM_HIGH_RAW 3000U
#define  ALARM_LOW_RAW  2700U

static monitor_state_t s_state=MON_OK;

void monitor_init(void){
  s_state=MON_OK;
  io_set_alarm(0);
}

void monitor_step(void){
  uint16_t raw=io_read_sensor_raw();

  if(s_state==MON_OK){
    if(raw>=ALARM_HIGH_RAW){
      s_state=MON_ALARM;
      io_set_alarm(1U);
      log_write(LOG_WARN,"MON_OK->MON_ALARM (raw=%u)", (unsigned)raw);
    }
  }

  else{
    if(raw<=ALARM_LOW_RAW){
      s_state=MON_OK;
      io_set_alarm(0U);
      log_write(LOG_INFO, "MON_ALARM->MON_OK (raw=%u)", (unsigned)raw);
    }
  }
}

monitor_state_t monitor_get_state(void){
  return s_state;
}

