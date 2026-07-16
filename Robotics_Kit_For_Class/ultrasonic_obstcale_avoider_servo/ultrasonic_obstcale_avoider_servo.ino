#include <Servo.h>

// ---------------- Servo ----------------
Servo scanServo;

const int SERVO_PIN = 9;
const int SERVO_LEFT = 50;
const int SERVO_CENTER = 90;
const int SERVO_RIGHT = 130;

// ---------------- Ultrasonic ----------------
const int TRIG_PIN = 2;
const int ECHO_PIN = 12;

// ---------------- Motor Driver ----------------
const int ENA = 5;
const int IN1 = 3;
const int IN2 = 4;

const int ENB = 6;
const int IN3 = 7;
const int IN4 = 8;

// ---------------- Settings ----------------
const int SPEED = 180;
const int STOP_DISTANCE = 20;   // cm

//--------------------------------------------------

void setup() {

  scanServo.attach(SERVO_PIN);
  scanServo.write(SERVO_CENTER);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopRobot();

  Serial.begin(9600);

  delay(1000);
}

//--------------------------------------------------

void loop() {

  scanServo.write(SERVO_CENTER);
  delay(250);

  int front = getDistance();

  Serial.print("Front: ");
  Serial.println(front);

  if (front > STOP_DISTANCE || front == 0) {
    moveForward();
  }
  else {

    stopRobot();
    delay(200);

    moveBackward();
    delay(300);

    stopRobot();
    delay(200);

    // Look Left
    scanServo.write(SERVO_LEFT);
    delay(400);
    int left = getDistance();

    // Look Right
    scanServo.write(SERVO_RIGHT);
    delay(400);
    int right = getDistance();

    // Return Center
    scanServo.write(SERVO_CENTER);
    delay(200);

    Serial.print("Left: ");
    Serial.print(left);
    Serial.print(" Right: ");
    Serial.println(right);

    if (left > right) {
      turnLeft();
      delay(450);
    }
    else {
      turnRight();
      delay(450);
    }

    stopRobot();
    delay(150);
  }
}

//--------------------------------------------------

int getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0)
    return 0;

  return duration * 0.034 / 2;
}

//--------------------------------------------------

void moveForward() {

  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

//--------------------------------------------------

void moveBackward() {

  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

//--------------------------------------------------

void turnLeft() {

  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

//--------------------------------------------------

void turnRight() {

  analogWrite(ENA, SPEED);
  analogWrite(ENB, SPEED);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

//--------------------------------------------------

void stopRobot() {

  analogWrite(ENA, 0);
  analogWrite(ENB, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}