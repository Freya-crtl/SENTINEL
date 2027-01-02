extern "C" {
  #include "hal_time.h"
  #include "hal_io.h"
  #include "hal_uart.h"
  #include "log.h"
  #include "monitor.h"
  #include "scheduler.h"
  #include "cli.h"
}

static const uint8_t PIN_SENSOR=PA0;
static const uint8_t PIN_ALARM=PA1;
static const uint8_t PIN_LED=LED_BUILTIN;

/* HAL Implementation */
extern "C" uint32_t time_ms(){
  return (uint32_t)millis();
}

extern "C" uint16_t io_read_sensor_raw(){
  return (uint16_t)analogRead(PIN_SENSOR);
}

extern "C" void io_set_alarm(uint8_t on){
  digitalWrite(PIN_ALARM, on? HIGH: LOW);
}

extern "C"  void hal_uart_init(uint32_t baud){
  Serial.begin(baud);
}

extern "C" void uart_write_str(const char *s){
  Serial.print(s);
}

extern "C" int hal_uart_read_byte(void) {
  if (Serial.available() > 0) {
    return Serial.read();
  }
  return -1;
}

/* Task */

static void task_heartbeat(void) {
    digitalWrite(PIN_LED, !digitalRead(PIN_LED));
}

/* Task table: scheduler runs these on their own periods */
static Task task[] = {
    { task_heartbeat, 500U, 0U },
    { monitor_step,    50U, 0U },
    /*{ task_uptime,    1000U, 0U },*/
    { cli_step, 20U, 0U }
};

static void task_uptime(void) {
  uint32_t sec = time_ms() / 1000U;
  log_write(LOG_DEBUG, "uptime=%lu s raw=%u",
            (unsigned long)sec,
            (unsigned)io_read_sensor_raw());
}

static const uint8_t TASK_COUNT = (uint8_t)(sizeof(task) / sizeof(task[0]));

void setup() {
    pinMode(PIN_LED, OUTPUT);
    pinMode(PIN_ALARM, OUTPUT);

    /* Switch STM32 ADC to full 12-bit resolution (0 to 4095) */
    analogReadResolution(12);

    /* Start UART logger and print boot banner */
    log_init(115200U);
    log_write(LOG_INFO, "SENTINEL boot | built %s %s", __DATE__, __TIME__);

    /* Ensure state machine and alarm LED start in sync (MON_OK, OFF) */
    monitor_init();
    cli_init();
}

void loop() {
    scheduler_run(task, TASK_COUNT);
}