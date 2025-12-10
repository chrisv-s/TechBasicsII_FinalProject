#include <Tap.h>     // http://github.com/d2kagw/arduino-tap-library/
#include <Rhythm.h>  // http://github.com/d2kagw/arduino-rhythm-library/

int button = 5;
int ledBeat = 4;    // flashes on tap
int ledStatus = 3;  // flashes average rhythm

int requiredTaps = 10;

Tap tapper(button);
Rhythm beater;

void setup() {
  Serial.begin(9600);
  pinMode(ledStatus, OUTPUT);
  pinMode(ledBeat, OUTPUT);
}

boolean _isListening = false;
boolean _isFirst     = false;
int _tapCount        = 0;

unsigned long totalInterval = 0;
unsigned long lastTapTime = 0;
unsigned long avgInterval = 500; // default
unsigned long lastBlink = 0;

void loop() {
  digitalWrite(ledBeat, LOW); // green LED off each loop
  loop_timer();                // handle taps and rhythm
  delay(5);                    // small delay for timing
}

void beat() {
  digitalWrite(ledBeat, HIGH); // green LED flashes on tap
}

void loop_timer() {
  if (tapper.isHit()) {
    if (!_isListening) {
      _isListening = _isFirst = true;
      _tapCount = 0;
      totalInterval = 0;
      lastTapTime = millis();
      digitalWrite(ledStatus, HIGH);
      Serial.println("Listening");
    } else {
      unsigned long now = millis();

      if (_isFirst) {
        beater.reset();
        _isFirst = false;
        digitalWrite(ledBeat, HIGH);
        Serial.println("first tap");
      } else {
        beater.tap();
        digitalWrite(ledBeat, HIGH);
        Serial.println("tap");

        totalInterval += now - lastTapTime;
      }

      lastTapTime = now;
      _tapCount++;
    }
  }

  if (_tapCount >= requiredTaps && _isListening) {
    _isListening = false;
    digitalWrite(ledStatus, LOW);

    // calculate average interval in ms
    if (_tapCount > 1) {
      avgInterval = totalInterval / (_tapCount - 1);
      Serial.print("Average interval: ");
      Serial.println(avgInterval);
    }

    lastBlink = millis();
  }

  if (!_isListening && _tapCount > 0) {
    unsigned long now = millis();
    if (now - lastBlink >= avgInterval) {
      digitalWrite(ledStatus, HIGH);
      delay(50); // short blink
      digitalWrite(ledStatus, LOW);
      lastBlink = now;
    }
  }

  if (_isListening) beater.loop();
}
