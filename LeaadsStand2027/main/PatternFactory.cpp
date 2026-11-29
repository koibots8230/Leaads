#include <algorithm>
#include "PatternTypes.h"
#include "PatternFactory.h" 


namespace PatternFactory {

  /**
  Description: Creates a frame of one color of size nunLeds
  */
  Frame createColorFrame(const RGB& color, int numLeds){
    Frame frame;

    for (int i = 0; i < numLeds; i++) {
      frame.push_back(color);
    }

    return frame;
  }

  /**
  Description: It creates a gradient from startcolor to end color in steps. Steps is the numLeds.
  */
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

  /**
  Description: Creating a pattern where each frame is one color in colors
  */
  Pattern blinkColors(const std::vector<RGB>& colors, int numLeds) {
    Pattern result;
    
    for (auto color : colors) {
      result.push_back(createColorFrame(color, numLeds));
    } 

    return result;
  }

  Pattern triColor(const RGB& startColor, const RGB& midColor, const RGB& endColor, int numLeds) {
    int halfway1 = numLeds / 2;
    int halfway2 = halfway1;
    if (halfway1 + halfway2 < numLeds) {
      ++halfway2;
    }
    
    Pattern result;
    Frame blankFrame = createColorFrame(Colors::Off, numLeds);
    Frame firstHalf = interpolate(startColor, midColor, halfway1);
    Frame secondHalf = interpolate(midColor, endColor, halfway2); 

    for (int i = 0; i < firstHalf.size(); ++i) {
        blankFrame[i] = firstHalf[i];
    }

    for (int i = 0; i < secondHalf.size(); ++i) {
        blankFrame[i + firstHalf.size()] = secondHalf[i];
    }

    result.push_back(blankFrame);

    return result;
  } 

  Pattern triColorRotating(const RGB& startColor, const RGB& midColor, const RGB& endColor, int numLeds) {

    Pattern result = triColor(startColor, midColor, endColor, numLeds);
    Frame blankFrame = result[0];
   
    
    for (int i = 0; i < numLeds - 1; ++i) {
        // Circular right-shift by 1 (moves last element to the front)
        std::rotate(blankFrame.rbegin(), blankFrame.rbegin() + 1, blankFrame.rend());
        result.push_back(blankFrame);
    }

    return result;
  }
}


