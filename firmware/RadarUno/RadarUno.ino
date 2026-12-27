#include <Servo.h>
#include <Wire.h>
#include <U8x8lib.h>

// Pin definitions

#define SERVO_PIN 10
#define TRIG_PIN 8
#define ECHO_PIN 9
#define GREEN_LED 13
#define RED_LED 12
#define BUZZER 11

// OLED display

U8X8_SSD1306_128X64_NONAME_HW_I2C display(U8X8_PIN_NONE);

Servo radarServo;

// System settings

const int dangerDistance = 10;
const int warningDistance = 50;
const int maxDistance = 250;

const int servoSpeed = 20;
const int angleStep = 2;
const int clearReadings = 3;

// System states

const int SAFE = 0;
const int WARNING = 1;
const int DANGER = 2;

int currentAngle = 0;
int direction = 1;
int clearCount = 0;

bool displayReady = false;
bool targetLocked = false;

// Initialize OLED display

void initializeDisplay() {

  Wire.begin();

  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000, true);
  #endif

  for (byte address = 0x3C; address <= 0x3D; address++) {

    Wire.beginTransmission(address);

    if (Wire.endTransmission() == 0) {

      display.setI2CAddress(address * 2);
      display.begin();
      display.setPowerSave(0);

      display.setFont(u8x8_font_chroma48medium8_r);

      display.clearDisplay();

      displayReady = true;

      display.drawString(2, 1, "RADAR SYSTEM");
      display.drawString(2, 3, "INITIALIZING");
      display.drawString(2, 5, "PLEASE WAIT");

      return;
    }
  }

  Serial.println("OLED NOT FOUND");
}

// System setup

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  initializeDisplay();

  radarServo.attach(SERVO_PIN);
  radarServo.write(0);

  delay(2000);

  if (displayReady) {

    display.clearDisplay();

  }

  Serial.println("RADAR SYSTEM READY");
}

// Main loop

void loop() {

  int distance = readDistance();

  int state = getState(distance);

  setAlarm(state);

  updateDisplay(currentAngle, distance, state);

  sendSerialData(currentAngle, distance, state);

  if (targetLocked) {

    delay(65);

  }

  else {

    moveServo();

  }
}

// Determine system state

int getState(int distance) {

  if (distance <= 0 || distance > warningDistance) {

    return SAFE;

  }

  if (distance >= dangerDistance) {

    return WARNING;

  }

  return DANGER;
}

// Servo movement

void moveServo() {

  for (int i = 0; i < 3; i++) {

    if (currentAngle >= 180) {

      direction = -1;

    }

    if (currentAngle <= 0) {

      direction = 1;

    }

    currentAngle += direction * angleStep;

    radarServo.write(currentAngle);

    delay(servoSpeed);

  }
}

// Ultrasonic distance measurement

int readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 25000UL);

  if (duration == 0) {

    return -1;

  }

  int distance = round(duration * 0.0343 / 2.0);

  if (distance < 2 || distance > maxDistance) {

    return -1;

  }

  return distance;
}

// LED and buzzer control

void setAlarm(int state) {

  if (state == SAFE) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    digitalWrite(BUZZER, LOW);

  }

  else if (state == WARNING) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, LOW);

  }

  else if (state == DANGER) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);

  }

  // Target locking

  if (state == DANGER) {

    targetLocked = true;
    clearCount = 0;

  }

  else if (targetLocked) {

    clearCount++;

    if (clearCount >= clearReadings) {

      targetLocked = false;
      clearCount = 0;

    }
  }
}

// OLED display update

void updateDisplay(int angle, int distance, int state) {

  if (!displayReady) {

    return;

  }

  char line[17];

  // Display distance

  if (distance > 0) {

    snprintf(line, sizeof(line),
             "Distance:%3d cm ", distance);

    display.drawString(0, 0, line);

  }

  else {

    display.drawString(0, 0, "Distance: -- cm ");

  }

  // Display angle

  snprintf(line, sizeof(line),
           "Angle: %3d deg  ", angle);

  display.drawString(0, 2, line);

  // Display system status

  if (state == SAFE) {

    display.drawString(0, 4, "      SAFE      ");

  }

  else if (state == WARNING) {

    display.drawString(0, 4, "    WARNING     ");

  }

  else {

    display.drawString(0, 4, "     DANGER     ");

  }

  // Display servo status

  if (targetLocked) {

    display.drawString(0, 6, " TARGET LOCKED  ");

  }

  else {

    display.drawString(0, 6, "    SCANNING    ");

  }
}

// Send data to radar interface

void sendSerialData(int angle, int distance, int state) {

  Serial.print("Distance: ");

  if (distance > 0) {

    Serial.print(distance);
    Serial.print(" cm");

  }

  else {

    Serial.print("-- cm");

  }

  Serial.print(" | Angle: ");
  Serial.print(angle);
  Serial.print(" deg");

  Serial.print(" | Status: ");

  if (state == SAFE) {

    Serial.println("SAFE");

  }

  else if (state == WARNING) {

    Serial.println("WARNING");

  }

  else {

    Serial.println("DANGER");

  }
}
