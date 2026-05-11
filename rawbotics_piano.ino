// ============================================
//   🎹 RAWBOTICS PIANO
//   Arduino Uno + DFPlayer Mini
//   7 LEDs + Disco Chaser on Song Button
// ============================================

#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

SoftwareSerial dfSerial(10, 11);
DFRobotDFPlayerMini player;

const int BUTTON_COUNT = 8;
const int LED_COUNT = 7;

const int buttonPins[BUTTON_COUNT] = {3, 4, 5, 7, 8, 9, 12, 2};
const int tracks[BUTTON_COUNT]     = {1, 2, 3, 4, 5, 6,  7, 8};
const int ledPins[LED_COUNT]       = {A0, A1, A2, A3, A4, A5, 1};

const int SONG_BUTTON_INDEX = 7;

bool lastButtonState[BUTTON_COUNT];
bool songPlaying = false;

bool chaserActive = false;
int chaserIndex = 0;
unsigned long lastChaserStep = 0;
const int CHASER_SPEED = 80;

void allLedsOff() {
  for (int i = 0; i < LED_COUNT; i++)
    digitalWrite(ledPins[i], LOW);
}

void runChaser() {
  unsigned long now = millis();
  if (now - lastChaserStep >= CHASER_SPEED) {
    allLedsOff();
    digitalWrite(ledPins[chaserIndex], HIGH);
    chaserIndex = (chaserIndex + 1) % LED_COUNT;
    lastChaserStep = now;
  }
}

void setup() {
  for (int i = 0; i < BUTTON_COUNT; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
    lastButtonState[i] = HIGH;
  }

  for (int i = 0; i < LED_COUNT; i++) {
    pinMode(ledPins[i], OUTPUT);
    digitalWrite(ledPins[i], LOW);
  }

  dfSerial.begin(9600);

  if (!player.begin(dfSerial)) {
    for (int x = 0; x < 5; x++) {
      for (int i = 0; i < LED_COUNT; i++) digitalWrite(ledPins[i], HIGH);
      delay(200);
      allLedsOff();
      delay(200);
    }
    while (true);
  }

  player.volume(25);

  // Startup animation
  for (int x = 0; x < 2; x++) {
    for (int i = 0; i < LED_COUNT; i++) {
      allLedsOff();
      digitalWrite(ledPins[i], HIGH);
      delay(60);
    }
  }
  allLedsOff();
}

void loop() {
  unsigned long now = millis();

  if (chaserActive) runChaser();

  for (int i = 0; i < BUTTON_COUNT; i++) {
    bool currentState = digitalRead(buttonPins[i]);

    // Button pressed
    if (currentState == LOW && lastButtonState[i] == HIGH) {
      delay(20);

      if (i == SONG_BUTTON_INDEX) {
        if (songPlaying) {
          // Press song again — stop song, stop chaser
          player.stop();
          chaserActive = false;
          songPlaying = false;
          allLedsOff();
        } else {
          // Start song + chaser
          player.play(tracks[i]);
          chaserActive = true;
          chaserIndex = 0;
          lastChaserStep = now;
          songPlaying = true;
        }
      } else {
        // Note button pressed — play note, light LED, stop chaser
        player.play(tracks[i]);
        chaserActive = false;
        allLedsOff();
        if (i < LED_COUNT) digitalWrite(ledPins[i], HIGH);
      }
    }

    // Button released — turn off LED
    if (currentState == HIGH && lastButtonState[i] == LOW) {
      if (i < LED_COUNT && !chaserActive)
        digitalWrite(ledPins[i], LOW);
    }

    lastButtonState[i] = currentState;
  }
}
