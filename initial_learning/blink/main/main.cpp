#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include <tuple>
#include "LEDUtils.h"
#include "LoggingUtils.h"
#include "BoundedQueue.h"
#include "ColourUtils.h"
#include <ranges>

constexpr int BLINK_GPIO = 38;

static bool led_enabled = false;
static led_strip_handle_t led_strip;


static void configure_led() {
   logging::info("Example configured to blink addressable LED!");
   /* LED strip initialization with the GPIO and pixels number*/
   led_strip_config_t strip_config = {
      .strip_gpio_num = BLINK_GPIO,
      .max_leds = 7, // at least one LED on board
   };

   led_strip_rmt_config_t rmt_config = {
      .resolution_hz = 10 * 1000 * 1000, // 10MHz
      .flags = {.with_dma = false},
   };
   ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &led_strip));

   /* Set all LED off to clear all pixels */
   led_strip_clear(led_strip);
}


extern "C" void app_main(void) {
   /* Configure the peripheral according to the LED type */
   configure_led();
   vTaskDelay(1000 / portTICK_PERIOD_MS);

   BoundedQueue<Colour, 7> spinner_queue{
      colour::WHITE, colour::WHITE, colour::WHITE, colour::WHITE, colour::WHITE, colour::WHITE, colour::WHITE
   };

   while (true) {
      for (auto rot: std::views::iota(0, 7)) {
         spinner_queue.push(colour::RED);
         led::display_span(spinner_queue.rotated_view(rot), led_strip);
         led::flash_led(500, led_enabled, led_strip);
      }
      for (auto rot: std::views::iota(0, 7)) {
         spinner_queue.push(colour::GREEN);
         led::display_span(spinner_queue.rotated_view(rot), led_strip);
         led::flash_led(500, led_enabled, led_strip);
      }
      for (auto rot: std::views::iota(0, 7)) {
         spinner_queue.push(colour::BLUE);
         led::display_span(spinner_queue.rotated_view(rot), led_strip);
         led::flash_led(500, led_enabled, led_strip);
      }
   }
}
