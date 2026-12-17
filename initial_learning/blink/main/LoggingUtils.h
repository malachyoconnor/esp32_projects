#pragma once
#include "esp_log.h"
#include "sdkconfig.h"
#include <format>
#include <utility>

namespace logging {
   constexpr auto TAG = "blink";

   void info(const std::string& str) {
      ESP_LOGI(TAG, "%s", str.c_str());
   }

   void info(const char *str) {
      ESP_LOGI(TAG, "%s", str);
   }

   template<typename... Ts>
   void info(std::format_string<Ts...> fmt, Ts &&... values) {
      ESP_LOGI(TAG, "%s", std::format(fmt, std::forward<Ts>(values)...).c_str());
   }
}
