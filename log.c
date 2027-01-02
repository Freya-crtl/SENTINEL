#include "log.h"
#include "hal_uart.h"
#include "hal_time.h"

#include <stdarg.h>
#include <stdio.h>

#define LOG_BUF_SIZE 128U

static const char *level_to_str(log_level_t level){
  switch (level){
    case LOG_DEBUG: return "DEBUG";
    case LOG_INFO: return "INFO";
    case LOG_WARN: return "WARN";
    case LOG_ERROR: return "ERROR";
    default: return "?";
  }
}

void log_init(uint32_t baud ){
  hal_uart_init(baud);
}

void log_write(log_level_t level, const char *fmt, ...){
  if(level< LOG_MIN_LEVEL){
    return;
  }

  char buf[LOG_BUF_SIZE];
  uint32_t now=time_ms();

  /* write the timestamp and the level prefix */
  int prefix_len=snprintf(buf, sizeof(buf),"[%lu ms] [%s]",(unsigned long)now, level_to_str(level));
  if(prefix_len<0|| (size_t)prefix_len >=sizeof(buf)){
    return;
  }

  /* 2. Append the caller's formatted message into the remaining space */
  va_list args;
  va_start(args,fmt);
  int msg_len=vsnprintf(buf+prefix_len,sizeof(buf)-(size_t)prefix_len,fmt,args);
  va_end(args);

  if(msg_len<0){
    return;
  }

  /* 3. Send prefix + message, then a newline */
  uart_write_str(buf);
  uart_write_str("\r\n");
}

static log_level_t g_log_level = LOG_MIN_LEVEL;

void log_set_level(log_level_t level) {
  g_log_level = level;
}



