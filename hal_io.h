#ifndef HAL_IO_H
#define HAL_IO_H

#include <stdint.h>

/* ADC Sensor reading */
uint16_t io_read_sensor_raw(void);

/* Alarm o/p 1=ON and 0=OFF */

void io_set_alarm(uint8_t on);

#endif
