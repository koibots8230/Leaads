#pragma once

#include <vector>
#include <Arduino.h>

struct RGB {
  uint8_t r;
  uint8_t g;
  uint8_t b;
};

// One row of LEDs at a point of time
using Frame = std::vector<RGB>;
// All the frames combines to make an animation
using Pattern = std::vector<Frame>;

//keeps it from colliding; values set at complie time
namespace Colors{
  inline constexpr RGB White = {255, 255, 255};
  inline constexpr RGB Red = {255, 0, 0};
  inline constexpr RGB Green = {0, 255, 0};
  inline constexpr RGB Blue = {0, 0, 255};
  inline constexpr RGB Orange = {255, 50, 0};
  inline constexpr RGB Teal = {0, 127, 127};
  inline constexpr RGB Purple = {100, 0, 127};
  inline constexpr RGB Off = {0, 0, 0};
}