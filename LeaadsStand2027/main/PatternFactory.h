#include "PatternTypes.h"




namespace PatternFactory{
  Frame createColorFrame(const RGB& color, int numLeds);
  Frame interpolate(const RGB& startColor, const RGB& endColor, int steps);
  Pattern allColor(const RGB& color, int numLeds);
  Pattern blinkColors(const std::vector<RGB>& colors, int numLeds);
  Pattern blueOrangePurpleMoving(int numLeds);
  Pattern rainbowMoving(int numLeds);
}