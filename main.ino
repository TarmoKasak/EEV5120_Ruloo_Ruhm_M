// Looja: Tarmo Kasak
// Kuupaev: 28.11.2026
// Teema :Ruloo Kood arduiinole
// Kirjeldus: See on koik naidiskood ja demo arduiinole.
//

#include <Wire.h>
#include <AccelStepper.h>
#include <TMCStepper.h>

// =====================================================
// 1. HARDWARE CONFIGURATION
// =====================================================

// Motor 1: DIMMING BLIND
#define M1_STEP 2
#define M1_DIR  5
#define M1_EN   8

// Motor 2: BLACKOUT BLIND
#define M2_STEP 3
#define M2_DIR  6
#define M2_EN   9

// Buttons
#define BUTTON_S1 22
#define BUTTON_S2 23

// I2C multiplexer
#define TCA_ADDRESS 0x70

// AS5600 sensor
#define AS5600_ADDRESS 0x36
#define AS5600_ANGLE_REGISTER 0x0C

// TMC2209 configuration
#define R_SENSE 0.11f
#define MOTOR_CURRENT 1000
#define MICROSTEPS 16

// UART addresses (one driver per serial port)
#define DRIVER1_ADDRESS 0b00
#define DRIVER2_ADDRESS 0b00

TMC2209Stepper driver1(&Serial1, R_SENSE, DRIVER1_ADDRESS);
TMC2209Stepper driver2(&Serial2, R_SENSE, DRIVER2_ADDRESS);

// =====================================================
// 2. MOTOR CONFIGURATION
// =====================================================

#define MOTOR_STEPS_PER_REV 200
#define MICROSTEP_VALUE 16

const float STEPS_PER_REV =
  MOTOR_STEPS_PER_REV * MICROSTEP_VALUE;

const float STEPS_PER_DEGREE =
  STEPS_PER_REV / 360.0f;

// Maximum blind travel in degrees.
// CHANGE THESE VALUES AFTER MEASURING YOUR SYSTEM.

const float TRAVEL_DEGREE_1 = 270.0f;
const float TRAVEL_DEGREE_2 = 270.0f;

// Maximum motor speed in steps per second
const float MAX_SPEED_1 = 600.0f;
const float MAX_SPEED_2 = 600.0f;

// Homing speed
const float HOMING_SPEED_1 = 150.0f;
const float HOMING_SPEED_2 = 150.0f;

// Direction used to find the upper/home position.
// Use +1 or -1 depending on your wiring.

const int HOME_DIRECTION_1 = -1;
const int HOME_DIRECTION_2 = -1;

// Direction relationship between motor movement
// and AS5600 angle increase.
//
// Change to -1 if the measured position decreases
// when the
