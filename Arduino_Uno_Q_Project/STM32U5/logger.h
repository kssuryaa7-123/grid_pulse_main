#ifndef __LOGGER_H__
#define __LOGGER_H__

#include "sensor_manager.h"

// Initialize hardware debug Serial at 115200 baud
void logger_init(void);

// Print structured diagnostic report of all sensor readings, relay states, and health states
void logger_print_data(const SensorData &data);

#endif /* __LOGGER_H__ */
