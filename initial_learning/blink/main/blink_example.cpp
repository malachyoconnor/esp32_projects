#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "led_strip.h"
#include "sdkconfig.h"
#include <tuple>

constexpr auto TAG = "blink";
constexpr int BLINK_GPIO = 38;

static bool led_enabled = false;
static led_strip_handle_t led_strip;

static void set_colour(int index, int red, int green, int blue) {
   ESP_LOGI(TAG, "Setting the colour to (%i, %i, %i)!", red, green, blue);
   led_strip_set_pixel(led_strip, index, green, red, blue);
}

static void configure_led() {
   ESP_LOGI(TAG, "Example configured to blink addressable LED!");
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


static void flash_led(int millis) {
   if (led_enabled) {
      led_strip_clear(led_strip);
   }
   led_strip_refresh(led_strip);
   vTaskDelay(millis / portTICK_PERIOD_MS);

   led_strip_refresh(led_strip);
   vTaskDelay(millis / portTICK_PERIOD_MS);
}

extern "C" void app_main(void) {
   /* Configure the peripheral according to the LED type */
   configure_led();

   vTaskDelay(1000 / portTICK_PERIOD_MS);

   while (true) {

      int r = 0, g = 0, b = 255;

      for (int i = 0; i < 3; i++) {
         std::tie(r, g, b) = std::make_tuple(b, r, g);
         for (int led = 0; led < 7; led++) {
            set_colour(led, r, g, b);
            flash_led(50);
         }
         flash_led(1000);

         ESP_LOGI(TAG, "Turning the LED %s!", led_enabled == true ? "ON" : "OFF");
      }

      set_colour(0, 255, 255, 255);
      flash_led(1000);
   }
}
