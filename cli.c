#include "cli.h"
#include "hal_io.h"
#include "hal_uart.h"
#include "log.h"
#include "monitor.h"
#include "ring_buf.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define CLI_RX_BUF_SIZE  64U
#define CLI_LINE_MAX     48U

static uint8_t    g_rx_mem[CLI_RX_BUF_SIZE];
static ring_buf_t g_rx_rb;
static char       g_line[CLI_LINE_MAX];
static uint8_t    g_line_len = 0U;

static void cli_exec_line(char *line) {
  while (*line == ' ') {
    line++;}
  if (strcmp(line, "help") == 0) {
    log_write(LOG_INFO, "cmds: help | status | set high <n> | set low <n> | log <debug|info|warn|error>");
  } else if (strcmp(line, "status") == 0) {
    log_write(LOG_INFO, "state=%s raw=%u high=%u low=%u",
              monitor_get_state_str(),
              (unsigned)io_read_sensor_raw(),
              (unsigned)monitor_get_high(),
              (unsigned)monitor_get_low());
  } else if (strncmp(line, "set high ", 9) == 0) {
    long val = strtol(line + 9, NULL, 10);
    if (val >= 0 && val <= 4095 &&
        monitor_set_thresholds((uint16_t)val, monitor_get_low())) {
      log_write(LOG_INFO, "thresholds updated: high=%u low=%u",
                (unsigned)monitor_get_high(), (unsigned)monitor_get_low());
    } else {
      log_write(LOG_WARN, "invalid high threshold (must be > low and <= 4095)");
    }
  } else if (strncmp(line, "set low ", 8) == 0) {
    long val = strtol(line + 8, NULL, 10);
    if (val >= 0 && val <= 4095 &&
        monitor_set_thresholds(monitor_get_high(), (uint16_t)val)) {
      log_write(LOG_INFO, "thresholds updated: high=%u low=%u",
                (unsigned)monitor_get_high(), (unsigned)monitor_get_low());
    } else {
      log_write(LOG_WARN, "invalid low threshold (must be < high and >= 0)");
    }
  } else if (strcmp(line, "log debug") == 0) {
    log_set_level(LOG_DEBUG);
    log_write(LOG_INFO, "log level set to DEBUG");
  } else if (strcmp(line, "log info") == 0) {
    log_set_level(LOG_INFO);
    log_write(LOG_INFO, "log level set to INFO");
  } else if (strcmp(line, "log warn") == 0) {
    log_set_level(LOG_WARN);
    log_write(LOG_INFO, "log level set to WARN");
  } else if (strcmp(line, "log error") == 0) {
    log_set_level(LOG_ERROR);
    log_write(LOG_ERROR, "log level set to ERROR");
  } else if (line[0] != '\0') {
    log_write(LOG_WARN, "unknown cmd: %s (try 'help')", line);
  }
}

void cli_init(void) {
  ring_buf_init(&g_rx_rb, g_rx_mem, CLI_RX_BUF_SIZE);
  g_line_len = 0U;
}

void cli_step(void) {
  /* 1. Drain UART RX into the ring buffer */
  int ch = hal_uart_read_byte();
  while (ch >= 0) {
    (void)ring_buf_push(&g_rx_rb, (uint8_t)ch);
    ch = hal_uart_read_byte();
  }

  /* 2. Consume bytes from the ring buffer and assemble lines */
  uint8_t byte = 0U;
  while (ring_buf_pop(&g_rx_rb, &byte)) {
    if (byte == '\r' || byte == '\n') {
      uart_write_str("\r\n");  /* Echo newline */
      if (g_line_len > 0U) {
        g_line[g_line_len] = '\0';
        cli_exec_line(g_line);
        g_line_len = 0U;
      }
    } else if (byte == '\b' || byte == 0x7FU) {
      /* Support Backspace */
      if (g_line_len > 0U) {
        g_line_len--;
        uart_write_str("\b \b");
      }
    } else if (g_line_len < (CLI_LINE_MAX - 1U)) {
      g_line[g_line_len++] = (char)byte;
      /* Echo typed character back to terminal */
      char echo[2] = { (char)byte, '\0' };
      uart_write_str(echo);
    } else {
      /* Line overflow: reset safely */
      g_line_len = 0U;
      log_write(LOG_WARN, "cli line too long, dropped");
    }
  }
}