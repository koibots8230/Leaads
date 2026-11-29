#include "Animator.h"

Animator::Animator(Adafruit_NeoPixel& neoPixel) {
  _neoPixel = &neoPixel;
  _pattern = nullptr;
  _currentFrameIdx = 0;
  _sleepDurationMs = 1000;
}


void Animator::setPattern(Pattern& pattern, unsigned long sleepDurationMs) {
  if (_pattern != &pattern) {
    _currentFrameIdx = 0;
    _pattern = &pattern;
    _sleepDurationMs = sleepDurationMs;
  }
}

Frame* Animator::getCurrentFrame() {
  Frame* result = nullptr;
  
  if (_pattern) {
    // The frame that is at the current idx 
    result = &(_pattern->at(_currentFrameIdx));
  }

  return result;
}

void Animator::advance() {
  // Pointer to a frame - Tahnk 
  Frame* currentFrame = getCurrentFrame();
  
  if (currentFrame) {
    for (int i = 0; i < currentFrame->size(); i++) {
      RGB rgb = currentFrame->at(i);
      _neoPixel->setPixelColor(i, rgb.r, rgb.g, rgb.b);
    }

    _neoPixel->show();

    if (_pattern->size() > 1) {
      delay(_sleepDurationMs);
      _currentFrameIdx++;
      
      // Check for currrent frame getting larger than our vector
      if (_currentFrameIdx >= _pattern->size()) {
        _currentFrameIdx = 0;
      }
    }
  }
}



