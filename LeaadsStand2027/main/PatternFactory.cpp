#include <algorithm>
#include "PatternTypes.h"
#include "PatternFactory.h" 



namespace PatternFactory {
  Frame createColorFrame(const RGB& color, int numLeds){
    Frame frame;

    for (int i = 0; i < numLeds; i++) {
      frame.push_back(color);
    }

    return frame;
  }

  Frame interpolate(const RGB& startColor, const RGB& endColor, int steps){
    Frame result = createColorFrame(Colors::Off, steps);
    result[0] = startColor;
    result[steps - 1] = endColor;
    double redSlope = (endColor.r - startColor.r) / steps;
    double greenSlope = (endColor.g - startColor.g) / steps;
    double blueSlope = (endColor.b - startColor.b) / steps;

    for (int i = 1; i < steps - 1; ++i) {
      RGB color;
      color.r = redSlope * i + startColor.r;
      color.g = greenSlope * i + startColor.g;
      color.b = blueSlope * i + startColor.b;
      result[i] = color;
    }

    return result;
  }

  Pattern allColor(const RGB& color, int numLeds) {

    return blinkColors({color}, numLeds); 
  }

  Pattern blinkColors(const std::vector<RGB>& colors, int numLeds) {
    Pattern result;
    
    for (auto color : colors) {
      result.push_back(createColorFrame(color, numLeds));
    } 

    return result;
  }

  Pattern blueOrangePurpleMoving(int numLeds) {
    int halfway1 = numLeds / 2;
    int halfway2 = halfway1;
    if (halfway1 + halfway2 < numLeds) {
      ++halfway2;
    }
    
    Pattern result;
    Frame blankFrame = createColorFrame(Colors::Off, numLeds);
    Frame firstHalf = interpolate(Colors::Blue, Colors::Orange, halfway1);
    Frame secondHalf = interpolate(Colors::Orange, Colors::Purple, halfway2); 

    for (int i = 0; i < firstHalf.size(); ++i) {
        blankFrame[i] = firstHalf[i];
    }

    for (int i = 0; i < secondHalf.size(); ++i) {
        blankFrame[i + firstHalf.size()] = secondHalf[i];
    }

    result.push_back(blankFrame);

    for (int i = 0; i < numLeds - 1; ++i) {
        // Circular right-shift by 1 (moves last element to the front)
        std::rotate(blankFrame.rbegin(), blankFrame.rbegin() + 1, blankFrame.rend());
        result.push_back(blankFrame);
    }

    return result;
  }

  Pattern rainbowMoving(int numLeds) {
    int halfway1 = numLeds / 2;
    int halfway2 = halfway1;
    if (halfway1 + halfway2 < numLeds) {
      ++halfway2;
    }
    
    Pattern result;
    Frame blankFrame = createColorFrame(Colors::Off, numLeds);
    Frame firstHalf = interpolate(Colors::Green, Colors::Red, halfway1);
    Frame secondHalf = interpolate(Colors::Red, Colors::Teal, halfway2); 

    for (int i = 0; i < firstHalf.size(); ++i) {
        blankFrame[i] = firstHalf[i];
    }

    for (int i = 0; i < secondHalf.size(); ++i) {
        blankFrame[i + firstHalf.size()] = secondHalf[i];
    }

    result.push_back(blankFrame);

    for (int i = 0; i < numLeds - 1; ++i) {
        // Circular right-shift by 1 (moves last element to the front)
        std::rotate(blankFrame.rbegin(), blankFrame.rbegin() + 1, blankFrame.rend());
        result.push_back(blankFrame);
    }

    return result;
  }
}


