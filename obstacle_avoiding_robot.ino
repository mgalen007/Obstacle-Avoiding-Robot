#include <AFMotor.h>
#include <Servo.h>

// Motor Setup
AF_DCMotor motor1(1); // Motor on M1
AF_DCMotor motor3(3); // Motor on M3

// Servo and Sensor Pins
const int SERVO_PIN = 10;
const int TRIG_PIN = A0;
const int ECHO_PIN = A1;

// Thresholds
const int DISTANCE_THRESHOLD = 15; // cm
const int SPEED = 180;             // Motor speed (0-255)

Servo myServo;

void setup() {
  Serial.begin(9600);
  
  // Initialize Servo
  myServo.attach(SERVO_PIN);
  myServo.write(90); // Center the servo (adjust if your 180 is front)
  
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  
  // Initial delay to let you place the robot down
  delay(2000);
}

void loop() {
  int distance = getDistance();

  if (distance > 0 && distance <= DISTANCE_THRESHOLD) {
    moveStop();
    delay(200);
    moveBackward();
    delay(400); // Back up a bit
    moveStop();
    
    decidePath();
  } else {
    moveForward();
  }
}

// --- Movement Functions ---

void moveForward() {
  motor1.setSpeed(SPEED);
  motor3.setSpeed(SPEED);
  motor1.run(FORWARD);
  motor3.run(FORWARD);
}

void moveBackward() {
  motor1.setSpeed(SPEED);
  motor3.setSpeed(SPEED);
  motor1.run(BACKWARD);
  motor3.run(BACKWARD);
}

void turnLeft() {
  motor1.setSpeed(SPEED);
  motor3.setSpeed(SPEED);
  motor1.run(BACKWARD);
  motor3.run(FORWARD);
  delay(500); // Adjust time to get a ~90 degree turn
  moveStop();
}

void turnRight() {
  motor1.setSpeed(SPEED);
  motor3.setSpeed(SPEED);
  motor1.run(FORWARD);
  motor3.run(BACKWARD);
  delay(500); // Adjust time to get a ~90 degree turn
  moveStop();
}

void moveStop() {
  motor1.run(RELEASE);
  motor3.run(RELEASE);
}

// --- Logic & Sensing ---

int getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  
  long duration = pulseIn(ECHO_PIN, HIGH);
  int distance = duration * 0.034 / 2;
  
  return (distance == 0) ? 250 : distance; // Return 250 if no reading
}

void decidePath() {
  myServo.write(0);   // Look Right
  delay(500);
  int rightDist = getDistance();
  
  myServo.write(180); // Look Left
  delay(700);
  int leftDist = getDistance();
  
  myServo.write(90);  // Back to center
  delay(300);

  if (leftDist >= rightDist) {
    turnLeft();
  } else {
    turnRight();
  }
}