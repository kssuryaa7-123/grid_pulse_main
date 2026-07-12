#include "relay.h"
#include "configuration.h"

static bool relay_states[3] = {false, false, false};

void relay_init(void) {
  pinMode(PIN_RELAY_R, OUTPUT);
  pinMode(PIN_RELAY_Y, OUTPUT);
  pinMode(PIN_RELAY_B, OUTPUT);

  // Active-HIGH relay module: Logic HIGH = relay ON (coil energized, contacts closed)
  relay_on(PHASE_R);
  relay_on(PHASE_Y);
  relay_on(PHASE_B);
}

void relay_on(int phase) {
  // Active-HIGH relay: HIGH = coil energized = contacts CLOSED = phase ON
  if (phase == PHASE_R) {
    digitalWrite(PIN_RELAY_R, HIGH);
    relay_states[PHASE_R] = true;
  } else if (phase == PHASE_Y) {
    digitalWrite(PIN_RELAY_Y, HIGH);
    relay_states[PHASE_Y] = true;
  } else if (phase == PHASE_B) {
    digitalWrite(PIN_RELAY_B, HIGH);
    relay_states[PHASE_B] = true;
  }
}

void relay_off(int phase) {
  // Active-HIGH relay: LOW = coil de-energized = contacts OPEN = phase TRIPPED
  if (phase == PHASE_R) {
    digitalWrite(PIN_RELAY_R, LOW);
    relay_states[PHASE_R] = false;
  } else if (phase == PHASE_Y) {
    digitalWrite(PIN_RELAY_Y, LOW);
    relay_states[PHASE_Y] = false;
  } else if (phase == PHASE_B) {
    digitalWrite(PIN_RELAY_B, LOW);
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

void reset_trip(int phase) {
  if (phase == -1) {
    relay_on(PHASE_R);
    relay_on(PHASE_Y);
    relay_on(PHASE_B);
  } else if (phase == PHASE_R) {
    relay_on(PHASE_R);
  } else if (phase == PHASE_Y) {
    relay_on(PHASE_Y);
  } else if (phase == PHASE_B) {
    relay_on(PHASE_B);
  }
}

bool relay_get_state(int phase) {
  if (phase >= 0 && phase < 3) {
    return relay_states[phase];
  }
  return false;
}
