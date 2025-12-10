#include <Servo.h>
#include <Tap.h>
#include <Rhythm.h>

Servo servoLeft;
Servo servoRight;

const int LEFT_PIN = 9;
const int RIGHT_PIN = 6;

// Left servo: 0° = weak pull, 80° = strong
const int LEFT_MIN = 0;
const int LEFT_MAX = 80;

// Right servo: 0° = strong pull, 80° = weak pull
const int RIGHT_MIN = 0;
const int RIGHT_MAX = 80;

// Bounce settings (degrees to add/subtract for rhythmic bounce)
int BOUNCE_AMOUNT = 50;
unsigned long BOUNCE_DURATION = 150;
unsigned long bounceEndTime = 0;

// Extra smoothing factor (the movement was quite jittery before)
float currentLeftAngle = LEFT_MIN;
float currentRightAngle = RIGHT_MIN;
float SMOOTH_FACTOR = 0.15; // smaller = slower movement

// USD-sensors
const int trigLeft = 12;
const int echoLeft = 13;
const int trigRight = 10;
const int echoRight = 11;

// MAX_DISTANCE for hand movement
int MAX_DISTANCE = 60;

// Function to calculate distance from US-sensor
long getDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  digitalWrite(trigPin, HIGH);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 25000);
  long distance = duration * 0.0343 / 2;

  if (distance == 0) distance = MAX_DISTANCE;
  return distance;
}

// SetUp for the Rhythm Tap (mostly copied from the Rhythm Tap GitHub)
int button = 5;
int ledBeat = 4;
int ledStatus = 3;
int requiredTaps = 10;

Tap tapper(button);
Rhythm beater;

bool _isListening = false;
bool _isFirst = false;
int _tapCount = 0;

unsigned long totalInterval = 0;
unsigned long lastTapTime = 0;
unsigned long avgInterval = 500;
unsigned long lastBlink = 0;

void beat() {
  bounceEndTime = millis() + BOUNCE_DURATION;
}



void setup() {
  Serial.begin(9600);

  servoLeft.attach(LEFT_PIN);
  servoRight.attach(RIGHT_PIN);

  pinMode(trigLeft, OUTPUT); pinMode(echoLeft, INPUT);
  pinMode(trigRight, OUTPUT); pinMode(echoRight, INPUT);

  pinMode(ledBeat, OUTPUT);
  pinMode(ledStatus, OUTPUT);

  beater.reset();
}



void loop() {
  digitalWrite(ledBeat, LOW);
  loop_timer();

  // read distances from USD-sensor
  long distLeft = getDistanceCM(trigLeft, echoLeft);
  long distRight = getDistanceCM(trigRight, echoRight);

  // I clamp distances to a set max range for smoother mapping
  if (distLeft > MAX_DISTANCE) distLeft = MAX_DISTANCE;
  if (distRight > MAX_DISTANCE) distRight = MAX_DISTANCE;

  // then to map distances to base servo angles
  int baseLeft = map(distLeft, 0, MAX_DISTANCE, LEFT_MAX, LEFT_MIN);
  int baseRight = map(distRight, 0, MAX_DISTANCE, RIGHT_MIN, RIGHT_MAX);

  // applies bounce if active (first the Rhythm Tap needs to be activated)
  int bounceLeft = 0;
  int bounceRight = 0;
  if (millis() < bounceEndTime) {
    bounceLeft = BOUNCE_AMOUNT;
    bounceRight = -BOUNCE_AMOUNT;
  }

  int targetLeft = constrain(baseLeft + bounceLeft, LEFT_MIN, LEFT_MAX);
  int targetRight = constrain(baseRight + bounceRight, RIGHT_MIN, RIGHT_MAX);

  // Here I used ChatGPT to help me write a smooth movement toward target (using the SMOOTH_FACTOR I set above)
  currentLeftAngle += (targetLeft - currentLeftAngle) * SMOOTH_FACTOR;
  currentRightAngle += (targetRight - currentRightAngle) * SMOOTH_FACTOR;

  servoLeft.write(currentLeftAngle);
  servoRight.write(currentRightAngle);

  // Serial feedback
  Serial.print("Left: "); Serial.print(distLeft);
  Serial.print("cm -> "); Serial.print(currentLeftAngle);
  Serial.print("  ||  Right: "); Serial.print(distRight);
  Serial.print("cm -> "); Serial.println(currentRightAngle);

  delay(20);
}

// This handles the Rhythm Tap (copied from the Rhythm Tap GitHub)
void loop_timer() {
  if (tapper.isHit()) {
    unsigned long now = millis();

    if (!_isListening) {
      _isListening = _isFirst = true;
      _tapCount = 0;
      totalInterval = 0;
      lastTapTime = now;
      digitalWrite(ledStatus, HIGH);
      Serial.println("Listening…");
    }
    else {
      if (_isFirst) {
        beater.reset();
        _isFirst = false;
        digitalWrite(ledBeat, HIGH);
        Serial.println("First tap");
      } else {
        beater.tap();
        digitalWrite(ledBeat, HIGH);
        Serial.println("Tap");
        totalInterval += now - lastTapTime;
      }

      lastTapTime = now;
      _tapCount++;
    }
  }

  if (_tapCount >= requiredTaps && _isListening) {
    _isListening = false;
    digitalWrite(ledStatus, LOW);
    if (_tapCount > 1) avgInterval = totalInterval / (_tapCount - 1);
    lastBlink = millis();
  }

  // Prompted ChatGPT to aid with a code snippet that blinks LED at average rhythm and triggers the bounce
  if (!_isListening && _tapCount > 0) {
    unsigned long now = millis();
    if (now - lastBlink >= avgInterval) {
      digitalWrite(ledStatus, HIGH);
      delay(40);
      digitalWrite(ledStatus, LOW);
      lastBlink = now;
      beat();
    }
  }

  if (_isListening) beater.loop();
}
