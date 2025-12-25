// Include
#include <ArduinoGraphics.h>
#include <Arduino_LED_Matrix.h>
#include <cstring>

ArduinoLEDMatrix matrix;

// Motor pins
const int motor1Pin = 3;
const int motor2Pin = 5;
const int motor3Pin = 6;
const int motor4Pin = 9;

// Sonar sensor pins
const int sensorTrig = 11;
const int sensorEcho = 12;

// Define limitations
const int maxSpeed = 25;
const int minDistance = 5;    
const int maxDistance = 50; 
const float maxRPM = (1.5/3) * 12800;

char scrollText[50] = ""; 
bool isScrolling = false;

void setup() {

  // setup for motor
  pinMode(motor1Pin, OUTPUT);
  pinMode(motor2Pin, OUTPUT);
  pinMode(motor3Pin, OUTPUT);
  pinMode(motor4Pin, OUTPUT);

  // setup for sonar
  pinMode(sensorTrig, OUTPUT);
  pinMode(sensorEcho, INPUT);

  // debug response
  Serial.begin(9600);

  // LED matrix
  matrix.begin();

  matrix.beginDraw();
  matrix.stroke(0xFFFFFFFF);
  const char text[] = "D_R_";
  matrix.textFont(Font_4x6);
  matrix.beginText(0, 1, 0xFFFFFF);
  matrix.println(text);
  matrix.endText();

  matrix.endDraw();

}

void loop() {

  // get distance
  float distance = readDistance();

  int speed;

  // determine speed based on distance
  if (distance <= minDistance) {
    speed = 0;
  } else if (distance >= maxDistance) {
    speed = maxSpeed;
  } else {
    speed = map(distance, minDistance, maxDistance, 5, maxSpeed);
  }

  // RPM estimation
  float estimatedRPM =  (speed / 255.0) * maxRPM;

  // print results
  Serial.print("Estimated RPM: ");
  Serial.print(estimatedRPM);
  Serial.println(" RPM");

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // adjust motor speeds
  analogWrite(motor1Pin, speed);
  analogWrite(motor2Pin, speed);
  analogWrite(motor3Pin, speed);
  analogWrite(motor4Pin, speed);


  // Only update matrix if text has changed

  String message = "D:" + String(distance) + " R:" + String((int)estimatedRPM);
  char text[50];  
  message.toCharArray(text, sizeof(text));
  
  if (text != scrollText || !isScrolling) {
    strcpy(scrollText, text); 

    matrix.beginDraw();

    matrix.stroke(0xFFFFFFFF);
    matrix.textScrollSpeed(50);

    matrix.textFont(Font_5x7);
    matrix.beginText(0, 1, 0xFFFFFF);
    matrix.println(text);
    matrix.endText(SCROLL_LEFT);

    matrix.endDraw();

    isScrolling = true;
  }

}

long readDistance() {
  digitalWrite(sensorTrig, LOW);
  delayMicroseconds(2);

  digitalWrite(sensorTrig, HIGH);
  delayMicroseconds(10);

  digitalWrite(sensorTrig, LOW);

  long duration = pulseIn(sensorEcho, HIGH, 30000);

  float distance = duration * 0.034 / 2;

  return distance;
}


