#pragma once
#include <ranges>

#include "ColourUtils.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "sdkconfig.h"

#include "LoggingUtils.h"


namespace led {
   static void set_colour(led_strip_handle_t &led_strip, int index, int red, int green, int blue) {
      logging::info("Setting the colour to ({}, {}, {})!", red, green, blue);
      led_strip_set_pixel(led_strip, index, green, red, blue);
   }


   static void flash_led(int millis, bool led_enabled, led_strip_handle_t &led_strip) {
      if (led_enabled) {
         led_strip_clear(led_strip);
      }
      led_strip_refresh(led_strip);
      vTaskDelay(millis / portTICK_PERIOD_MS);

      led_strip_refresh(led_strip);
      vTaskDelay(millis / portTICK_PERIOD_MS);
   }

   static void display_span(const std::span<const Colour>& to_display, led_strip_handle_t &led_strip) {

      for (auto [i, col]: std::views::enumerate(to_display)) {
         set_colour(led_strip, i, col.r, col.g, col.b);
      }

   }
}
