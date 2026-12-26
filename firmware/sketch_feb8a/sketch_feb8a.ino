#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// Define the number of PCA9685 boards you are using
#define NUM_PCA 1

// Initialize the PCA9685 board
Adafruit_PWMServoDriver pwm[NUM_PCA];

// Define servo motor pins
#define NUM_SERVOS 6 // Number of servo motors
#define SERVO_MIN 100 // Minimum pulse length in microseconds
#define SERVO_MAX 500 // Maximum pulse length in microseconds
#define SERVO_STEP 10 // Step size for servo movement

// Define servo positions
int servoPositions[NUM_SERVOS] = {0, 0, 0, 0, 0, 0}; // Initial servo positions

// Function to move a servo to a specific position
void moveServo(int servoNum, int targetPos) {
  // Ensure target position is within bounds
  targetPos = constrain(targetPos, 0, 180);

  // Map target position to pulse length
  int pulseLength = map(targetPos, 0, 180, SERVO_MIN, SERVO_MAX);

  // Set servo pulse length
  pwm[servoNum / 16].setPWM(servoNum % 16, 0, pulseLength);

  // Update servo position
  servoPositions[servoNum] = targetPos;
}

// Function to move each servo motor 50 cm sequentially
void moveServos() {
  for (int i = 0; i < NUM_SERVOS; i++) {
    int targetPos = servoPositions[i] + 50; // Move 50 cm
    moveServo(i, targetPos);
    delay(1000); // Delay 1 second (adjust as needed)
  }
}

void setup() {
  // Initialize serial communication
  Serial.begin(9600);

  // Initialize PCA9685 boards
  for (int i = 0; i < NUM_PCA; i++) {
    pwm[i].begin();
    pwm[i].setPWMFreq(60);  // Analog servos run at ~60 Hz updates
  }

  // Move servos to initial positions
  for (int i = 0; i < NUM_SERVOS; i++) {
    moveServo(i, servoPositions[i]);
  }
}

void loop() {
  // Move servos sequentially
  moveServos();

  // Delay 10 seconds before repeating
  delay(10000); // 10 seconds
}
