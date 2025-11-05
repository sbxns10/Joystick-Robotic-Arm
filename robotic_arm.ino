#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

// === PCA9685 Setup ===
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver(); 

// Servo PWM pulse range (depends on your servo)
#define SERVO_MIN  150 // Min pulse length out of 4096
#define SERVO_MAX  600 // Max pulse length out of 4096

// === Joystick pins ===
const int joy1X = A0;
const int joy1Y = A1;
const int joy2X = A2;
const int joy2Y = A3;

// === Servo setup ===
const int servoChannels[4] = {0, 3, 2, 1}; // PCA9685 channels for 4 servos
int servoPos[4] = {90, 70, 90, 90};        // start at center

// === Thresholds ===
const int DEADZONE = 100;   // joystick deadzone around center
const int STEP_SIZE = 4;    // degrees to increment/decrement
const int MOVE_DELAY = 50;  // delay between steps when held (ms)

// === Helper: Map angle (0–180) to PCA9685 pulse ===
void setServoAngle(int channel, int angle) {
  int pulseLen = map(angle, 0, 180, SERVO_MIN, SERVO_MAX);
  pwm.setPWM(channel, 0, pulseLen);
}

void setup() {
  Serial.begin(9600);
  pwm.begin();
  pwm.setPWMFreq(50); // Analog servos run at ~50 Hz
  
  // Initialize servos at starting position
  for (int i = 0; i < 4; i++) {
    setServoAngle(servoChannels[i], servoPos[i]);
  }

  Serial.println("Joystick + PCA9685 Incremental Servo Controller Ready!");
}

void loop() {
  // Read joystick values
  int j1x = analogRead(joy1X);
  int j1y = analogRead(joy1Y);
  int j2x = analogRead(joy2X);
  int j2y = analogRead(joy2Y);

  // Joystick 1 X → Servo 1
  if (j1x > 512 + DEADZONE) {
    servoPos[0] = constrain(servoPos[0] - STEP_SIZE, 30, 150);
    setServoAngle(servoChannels[0], servoPos[0]);
    delay(MOVE_DELAY);
  } else if (j1x < 512 - DEADZONE) {
    servoPos[0] = constrain(servoPos[0] + STEP_SIZE, 30, 150);
    setServoAngle(servoChannels[0], servoPos[0]);
    delay(MOVE_DELAY);
  }

  // Joystick 1 Y → Servo 2
  if (j1y > 512 + DEADZONE) {
    servoPos[1] = constrain(servoPos[1] + STEP_SIZE, 62, 80);
    setServoAngle(servoChannels[1], servoPos[1]);
    delay(MOVE_DELAY);
  } else if (j1y < 512 - DEADZONE) {
    servoPos[1] = constrain(servoPos[1] - STEP_SIZE, 62, 80);
    setServoAngle(servoChannels[1], servoPos[1]);
    delay(MOVE_DELAY);
  }

  // Joystick 2 X → Servo 3
  if (j2x > 512 + DEADZONE) {
    servoPos[2] = constrain(servoPos[2] + STEP_SIZE, 0, 180);
    setServoAngle(servoChannels[2], servoPos[2]);
    delay(MOVE_DELAY);
  } else if (j2x < 512 - DEADZONE) {
    servoPos[2] = constrain(servoPos[2] - STEP_SIZE, 0, 180);
    setServoAngle(servoChannels[2], servoPos[2]);
    delay(MOVE_DELAY);
  }

  // Joystick 2 Y → Servo 4
  if (j2y > 512 + DEADZONE) {
    servoPos[3] = constrain(servoPos[3] + STEP_SIZE, 0, 155);
    setServoAngle(servoChannels[3], servoPos[3]);
    delay(MOVE_DELAY);
  } else if (j2y < 512 - DEADZONE) {
    servoPos[3] = constrain(servoPos[3] - STEP_SIZE, 0, 155);
    setServoAngle(servoChannels[3], servoPos[3]);
    delay(MOVE_DELAY);
  }

  // Debug output
  Serial.print("S1: "); Serial.print(servoPos[0]);
  Serial.print(" | S2: "); Serial.print(servoPos[1]);
  Serial.print(" | S3: "); Serial.print(servoPos[2]);
  Serial.print(" | S4: "); Serial.println(servoPos[3]);
}
