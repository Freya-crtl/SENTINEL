#include "monitor.h"
#include "hal_io.h"
#include "log.h"

static uint16_t alarm_high_raw = 3000U;
static uint16_t alarm_low_raw  = 2700U;
static monitor_state_t s_state=MON_OK;

uint16_t monitor_get_high(void) { return alarm_high_raw; }
uint16_t monitor_get_low(void)  { return alarm_low_raw;  }

uint8_t monitor_set_thresholds(uint16_t high, uint16_t low) {
  if (high <= low || high > 4095U) {
    return 0U;  /* Invalid: hysteresis requires high > low */
  }
  alarm_high_raw = high;
  alarm_low_raw  = low;
  return 1U;
}

const char *monitor_get_state_str(void) {
  return (s_state == MON_ALARM) ? "MON_ALARM" : "MON_OK";
}
void monitor_init(void){
  s_state=MON_OK;
  io_set_alarm(0);
}

void monitor_step(void){
  uint16_t raw=io_read_sensor_raw();

  if(s_state==MON_OK){
    if(raw>=alarm_high_raw){
      s_state=MON_ALARM;
      io_set_alarm(1U);
      log_write(LOG_WARN,"MON_OK->MON_ALARM (raw=%u)", (unsigned)raw);
    }
  }

  else{
    if(raw<=alarm_low_raw){
      s_state=MON_OK;
      io_set_alarm(0U);
      log_write(LOG_INFO, "MON_ALARM->MON_OK (raw=%u)", (unsigned)raw);
    }
  }
}

monitor_state_t monitor_get_state(void){
  return s_state;
}

