#include <Servo.h>

const int trigLeft = 4;
const int echoLeft = 3;

const int trigRight = 11;
const int echoRight = 10;

Servo servo;
const int servoPin = 9;

float distSensors = 0.12;
float triggerDist = 20.0;

unsigned long t1 = 0;
unsigned long t2 = 0;

bool firstGateTriggered = false;
bool speedCalculated = false;

float getDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration <= 0) return -1;

  return duration * 0.034 / 2;
}

float mapFloat(float x, float in_min, float in_max, float out_min, float out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

void setup() {
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);

  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);

  servo.attach(servoPin);

  Serial.begin(9600);
}

void loop() {
  float d1 = getDistanceCM(trigLeft, echoLeft);
  delay(10);
  float d2 = getDistanceCM(trigRight, echoRight);

  // Първи сензор
  if (!firstGateTriggered && d1 > 0 && d1 < triggerDist) {
    firstGateTriggered = true;
    t1 = millis();
    Serial.println("LEFT triggered");
  }

  // Втори сензор
  if (firstGateTriggered && !speedCalculated && d2 > 0 && d2 < triggerDist) {
    t2 = millis();
    Serial.println("Right triggered");
    speedCalculated = true;

    float deltaT = (t2 - t1) / 1000.0; // секунди
    float speed = distSensors / deltaT; // m/s

    Serial.print("Speed: ");
    Serial.println(speed);

    // мапване към серво
    float maxSpeed = 2.0;
    float angleF = mapFloat(speed, 0.0, maxSpeed, 0.0, 180.0);
    int angle = constrain((int)angleF, 0, 180);

    servo.write(180 - angle);
    delay(800);

    Serial.print("Angle: ");
    Serial.println(angle);

    // reset
    firstGateTriggered = false;
    speedCalculated = false;
    servo.write(180);
  }

  delay(10);
}
