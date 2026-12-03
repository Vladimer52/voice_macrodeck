#pragma once

#include <cstdint>
#include "driver/gpio.h"
#include "led_strip.h"

namespace macrodeck
{
    enum class DeviceState
    {
        Idle,      // blue - listen embient sound
        Listening, // green - listen for voice command
        Triggered, // white - voice command detected and send to usb
        Error,     // red - error state
    };

    class StatusLed
    {
    private:
        gpio_num_t pin_;
        led_strip_handle_t strip_ = nullptr;

    public:
        explicit StatusLed(gpio_num_t gpio_num);
        ~StatusLed();

        void setState(DeviceState state);
        bool init();
        void setRgb(uint8_t r, uint8_t g, uint8_t b);
    };
}