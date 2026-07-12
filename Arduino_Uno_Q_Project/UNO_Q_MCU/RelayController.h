#ifndef __RELAY_CONTROLLER_H__
#define __RELAY_CONTROLLER_H__

#include <Arduino.h>

// Phase Indexes
#define PHASE_R   0
#define PHASE_Y   1
#define PHASE_B   2

// Arduino GPIO pin mappings for relays
#define RELAY_PIN_R   8  // Arduino Pin D8
#define RELAY_PIN_Y   9  // Arduino Pin D9
#define RELAY_PIN_B   10 // Arduino Pin D10

// Relay Control API
void relay_init(void);
void relay_on(int phase);
void relay_off(int phase);
void trip_phase_r(void);
void trip_phase_y(void);
void trip_phase_b(void);
void reset_trip(void);

// Read relay states
bool relay_get_state(int phase);

#endif /* __RELAY_CONTROLLER_H__ */
