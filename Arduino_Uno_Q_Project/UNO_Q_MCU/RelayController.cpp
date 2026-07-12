#include "RelayController.h"

static bool relay_states[3] = {false, false, false};

void relay_init(void) {
  pinMode(RELAY_PIN_R, OUTPUT);
  pinMode(RELAY_PIN_Y, OUTPUT);
  pinMode(RELAY_PIN_B, OUTPUT);
  
  // Start with relays ON (normally closed/re-engaged state)
  reset_trip();
}

void relay_on(int phase) {
  if (phase == PHASE_R) {
    digitalWrite(RELAY_PIN_R, HIGH);
    relay_states[PHASE_R] = true;
  } else if (phase == PHASE_Y) {
    digitalWrite(RELAY_PIN_Y, HIGH);
    relay_states[PHASE_Y] = true;
  } else if (phase == PHASE_B) {
    digitalWrite(RELAY_PIN_B, HIGH);
    relay_states[PHASE_B] = true;
  }
}

void relay_off(int phase) {
  if (phase == PHASE_R) {
    digitalWrite(RELAY_PIN_R, LOW);
    relay_states[PHASE_R] = false;
  } else if (phase == PHASE_Y) {
    digitalWrite(RELAY_PIN_Y, LOW);
    relay_states[PHASE_Y] = false;
  } else if (phase == PHASE_B) {
    digitalWrite(RELAY_PIN_B, LOW);
    relay_states[PHASE_B] = false;
  }
}

void trip_phase_r(void) {
  relay_off(PHASE_R);
}

void trip_phase_y(void) {
  relay_off(PHASE_Y);
}

void trip_phase_b(void) {
  relay_off(PHASE_B);
}

void reset_trip(void) {
  relay_on(PHASE_R);
  relay_on(PHASE_Y);
  relay_on(PHASE_B);
}

bool relay_get_state(int phase) {
  if (phase >= 0 && phase < 3) {
    return relay_states[phase];
  }
  return false;
}
