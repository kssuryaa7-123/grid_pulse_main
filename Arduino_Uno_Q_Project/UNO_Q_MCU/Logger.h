#ifndef __LOGGER_H__
#define __LOGGER_H__

#include "SensorManager.h"

// Initialize logging interface (e.g. Serial at 115200)
void logger_init(void);

// Print once every second sensor data and relay states to debug Serial
void logger_print_data(const SensorData &data);

#endif /* __LOGGER_H__ */
