#ifndef LOG_H
#define LOG_H

#include <stdint.h>

typedef enum{
  LOG_DEBUG=0,
  LOG_INFO=1,
  LOG_WARN=2,
  LOG_ERROR=3
} log_level_t;

/* Compile-time filter: messages below this level are dropped */
#ifndef LOG_MIN_LEVEL
#define LOG_MIN_LEVEL LOG_DEBUG
#endif

void log_init(uint32_t baud);
void log_write(log_level_t level, const char *fmt, ...);
void log_set_level(log_level_t level);

#endif