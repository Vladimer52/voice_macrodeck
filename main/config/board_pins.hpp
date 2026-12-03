#pragma once

#include "driver/gpio.h"

namespace macrodeck::pins
{
    constexpr gpio_num_t kBootButton = GPIO_NUM_0;
    // Internal Led on WS2812
    constexpr gpio_num_t kStatusLed = GPIO_NUM_48;

    // I2S Microphone
    constexpr gpio_num_t kMicWs = GPIO_NUM_4;
    constexpr gpio_num_t kMicSck = GPIO_NUM_5;
    constexpr gpio_num_t kMicSd = GPIO_NUM_6;
}