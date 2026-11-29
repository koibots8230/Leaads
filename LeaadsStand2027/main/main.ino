#include "Animator.h"
#include "PatternFactory.h"
#include "PatternTypes.h"

const int LEDPIN = 29;
const int BTNPIN = 8;
const int NUMLEDS = 18;
const unsigned long DEBOUNCEDELAY = 200;

int patternIdx = 0;
volatile unsigned long lastInterruptTime = 0;
volatile bool btnAlert = false;

Pattern rainbowPattern = PatternFactory::triColorRotating(Colors::Green, Colors::Red, Colors::Teal, NUMLEDS);
Pattern koibotPattern = PatternFactory::triColorRotating(Colors::Blue, Colors::Orange, Colors::Purple, NUMLEDS); 
Pattern offPattern = PatternFactory::allColor(Colors::Off, NUMLEDS);
// Pattern redPattern = PatternFactory::allColor(Colors::Red, NUMLEDS);
// Pattern bluePattern = PatternFactory::allColor(Colors::Blue, NUMLEDS);


std::vector<Pattern> patterns = {offPattern, koibotPattern, rainbowPattern};

Adafruit_NeoPixel neoPixel(NUMLEDS, LEDPIN, NEO_GRB + NEO_KHZ800);
Animator animator(neoPixel);

// Button ISR
void patternButtonHandler() {
  // gets the current time in milisec
  unsigned long interruptTime = millis();
  
  // Only accept the press if enough time has passed since the last one
  if (interruptTime - lastInterruptTime > DEBOUNCEDELAY) {
    btnAlert = true;
    lastInterruptTime = interruptTime;
  } 
}

void setup() {
  // INPUT_PULLUP activates internal resistor; pin reads HIGH until pressed (LOW)
  pinMode(BTNPIN, INPUT_PULLUP);
  
  // Attach IRQ: digitalPinToInterrupt(pin), ISR_function, Trigger_Mode
  // FALLING triggers when button connects pin to GND (HIGH -> LOW)
  attachInterrupt(digitalPinToInterrupt(BTNPIN), patternButtonHandler, FALLING);

  neoPixel.begin();
  animator.setPattern(offPattern, 1000);
}

void loop() {
  if (btnAlert) {
    ++patternIdx;

    if (patternIdx >= patterns.size()) {
      patternIdx = 0;
    }

    animator.setPattern(patterns[patternIdx], 1000);
    btnAlert = false;
  }
  
  animator.advance();
}
