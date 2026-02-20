#include <Servo.h> 
Servo Myservo;

#define trigPin 9
#define echoPin 8

// Motor pins (as currently wired)
#define MLa 4   // left motor 1st pin
#define MLb 5   // left motor 2nd pin
#define MRa 6   // right motor 1st pin
#define MRb 7   // right motor 2nd pin

long duration, distance;

void setup() {
  Serial.begin(9600);

  pinMode(MLa, OUTPUT);     
  pinMode(MLb, OUTPUT);
  pinMode(MRa, OUTPUT);
  pinMode(MRb, OUTPUT);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  Myservo.attach(10);
  Myservo.write(90);
  delay(200);
}

void loop() {
  distance = getDistance();  // get average distance

  if(distance > 15){   // no obstacle
    moveForward();
    Myservo.write(90);
  } else if(distance > 0 && distance <= 15){  // obstacle detected
    handleObstacle();
  }
}

// --- Functions ---

// Get averaged distance for stability
long getDistance(){
  long d1 = readPing();
  delay(10);
  long d2 = readPing();
  delay(10);
  long d3 = readPing();

  long avg = (d1 + d2 + d3) / 3;
  return avg;
}

// Single ultrasonic ping
long readPing(){
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  long cm = duration / 58.2;
  if(cm == 0) cm = 200;  // no echo detected
  return cm;
}

// Move forward (corrected for your wiring)
void moveForward(){
  digitalWrite(MLa, HIGH);  // left motor forward
  digitalWrite(MLb, LOW);
  digitalWrite(MRa, HIGH);  // right motor forward
  digitalWrite(MRb, LOW);
}

// Move backward (corrected for your wiring)
void moveBackward(){
  digitalWrite(MLa, LOW);   // left motor backward
  digitalWrite(MLb, HIGH);
  digitalWrite(MRa, LOW);   // right motor backward
  digitalWrite(MRb, HIGH);
}

// Stop both motors
void moveStop(){
  digitalWrite(MLa, LOW);
  digitalWrite(MLb, LOW);
  digitalWrite(MRa, LOW);
  digitalWrite(MRb, LOW);
}

// Handle obstacle: backward, scan, and turn
void handleObstacle(){
  moveStop();
  delay(100);

  // Move backward
  moveBackward();
  delay(400);
  moveStop();
  delay(100);

  // Scan left and right
  Myservo.write(0);
  delay(400);
  long leftDistance = getDistance();

  Myservo.write(180);
  delay(400);
  long rightDistance = getDistance();

  Myservo.write(90);  // return to center
  delay(200);

  // Turn to side with more space
  if(leftDistance > rightDistance){
    turnLeft();
  } else {
    turnRight();
  }
}

// Turn left in place
void turnLeft(){
  // left motor backward
  digitalWrite(MLa, LOW);
  digitalWrite(MLb, HIGH);
  // right motor forward
  digitalWrite(MRa, HIGH);
  digitalWrite(MRb, LOW);
  delay(400);
  moveForward();
}

// Turn right in place
void turnRight(){
  // left motor forward
  digitalWrite(MLa, HIGH);
  digitalWrite(MLb, LOW);
  // right motor backward
  digitalWrite(MRa, LOW);
  digitalWrite(MRb, HIGH);
  delay(400);
  moveForward();
}
