#pragma once

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "PatternTypes.h"



class Animator {
  private:
    Pattern* _pattern;
    unsigned long _sleepDurationMs;
    Adafruit_NeoPixel* _neoPixel;
    int _currentFrameIdx;

  public:
    Animator(Adafruit_NeoPixel& neoPixel);
    void setPattern(Pattern& pattern, unsigned long sleepDurationMs);
    Frame* getCurrentFrame();
    void advance();
    

};

