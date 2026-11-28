#include <Wire.h>
#include <Servo.h>
#include <math.h>

// Servo setup
Servo servo1;
Servo servo2;
Servo servo3;
Servo servo4;
Servo servos[4] = {servo1, servo2, servo3, servo4};
const int servoPins[4] = {6, 9, 10, 11};

// Snake movement
const float centerAngle = 130.0;
const float amplitude = 25.0;
const float frequency = 0.6;
const float phaseOffset = 0.9;  // radians
int direction[4] = {1, 1, 1, 1};

#define TRIG_PIN 7
#define ECHO_PIN 8
#define MPU_ADDR 0x68

unsigned long previousSensorTime = 0;

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < 4; i++) {
    servos[i].attach(servoPins[i]);
    servos[i].write(centerAngle);
  }

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Wire.begin();
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x6B);
  Wire.write(0);
  Wire.endTransmission();

  Serial.println("Snake Robot Started");
  delay(1000);
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;
}

void readMPU() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B);
  Wire.endTransmission(false);
  Wire.requestFrom(MPU_ADDR, 14, true);

  if (Wire.available() == 14) {
    int16_t ax = Wire.read() << 8 | Wire.read();
    int16_t ay = Wire.read() << 8 | Wire.read();
    int16_t az = Wire.read() << 8 | Wire.read();
    int16_t temp = Wire.read() << 8 | Wire.read();
    int16_t gx = Wire.read() << 8 | Wire.read();
    int16_t gy = Wire.read() << 8 | Wire.read();
    int16_t gz = Wire.read() << 8 | Wire.read();

    Serial.print("Accel: ");
    Serial.print(ax / 16384.0);
    Serial.print(", ");
    Serial.print(ay / 16384.0);
    Serial.print(", ");
    Serial.print(az / 16384.0);
    Serial.print(" | Gyro: ");
    Serial.print(gx / 131.0);
    Serial.print(", ");
    Serial.print(gy / 131.0);
    Serial.print(", ");
    Serial.print(gz / 131.0);
    Serial.print(" | Temp: ");
    Serial.println(temp / 340.0 + 36.53);
  }
}

void moveSnake() {
  float t = millis() / 1000.0;
  for (int i = 0; i < 4; i++) {
    float phase = (2.0 * PI * frequency * t) - (i * phaseOffset);
    float wave = sin(phase);
    float angle = centerAngle + direction[i] * amplitude * wave;
    angle = constrain(angle, 90, 170);
    servos[i].write((int)angle);
  }
}

void stopSnake() {
  for (int i = 0; i < 4; i++) {
    servos[i].write(centerAngle);
  }
}

void loop() {
  moveSnake();
  float distance = readDistance();
  if (distance > 0 && distance < 20) {
    stopSnake();
    Serial.println("Obstacle Detected!");
  } else {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  if (millis() - previousSensorTime >= 300) {
    previousSensorTime = millis();
    readMPU();
  }

  delay(20);
}
