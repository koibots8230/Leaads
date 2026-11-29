#include "Animator.h"
#include "PatternFactory.h"
#include "PatternTypes.h"

int LEDPIN = 29;
int NUMLEDS = 18;
Pattern blink = PatternFactory::blueOrangePurpleMoving(NUMLEDS);


Adafruit_NeoPixel neoPixel(NUMLEDS, LEDPIN, NEO_GRB + NEO_KHZ800);
Animator animator(neoPixel);

void setup() {
  neoPixel.begin();

  animator.setPattern(blink, 1000);
}

void loop() {
  animator.advance();
}
