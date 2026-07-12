#ifndef __RELAY_H__
#define __RELAY_H__

#include <Arduino.h>

// Phase definitions
#define PHASE_R 0
#define PHASE_Y 1
#define PHASE_B 2

// Initialize Relay Module (sets pins to output, engages relays by default)
void relay_init(void);

// Basic control functions
void relay_on(int phase);
void relay_off(int phase);

// Trip execution handlers
void trip_phase_r(void);
void trip_phase_y(void);
void trip_phase_b(void);

// Reset/re-engage tripped relays (-1 resets all, 0=R, 1=Y, 2=B)
void reset_trip(int phase);

// Getter for active relay states (true=ON, false=TRIPPED)
bool relay_get_state(int phase);

#endif /* __RELAY_H__ */
