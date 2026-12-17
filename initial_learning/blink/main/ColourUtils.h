#pragma once
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "sdkconfig.h"

#include "LoggingUtils.h"

struct Colour {
   std::uint8_t r;
   std::uint8_t g;
   std::uint8_t b;

   std::string string() const {
      return std::format("({},{},{})", r, g, b);
   }
};

namespace colour {
   constexpr Colour RED{255, 0, 0};
   constexpr Colour GREEN{0, 255, 0};
   constexpr Colour BLUE{0, 0, 255};
   constexpr Colour WHITE{255, 255, 255};
}
