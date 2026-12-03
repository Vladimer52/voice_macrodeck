#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "class/hid/hid.h"

#include "config/board_pins.hpp"
#include "ui/status_led.hpp"
#include "hid/usb_macro.hpp"

namespace
{
    constexpr const char *kTag = "AppMain";

    extern "C" void app_main(void)
    {
        macrodeck::StatusLed status_led(macrodeck::pins::kStatusLed);
        macrodeck::UsbMacro usb_macro;

        status_led.init();
        if (!usb_macro.init())
        {
            ESP_LOGE(kTag, "Failed to initialize USB Macro");
            status_led.setState(macrodeck::DeviceState::Error);
            return;
        }

        // setup Boot button as a trigger instead of voice command for testing
        gpio_config_t boot_button_config = {};
        boot_button_config.pin_bit_mask = 1ULL << macrodeck::pins::kBootButton;
        boot_button_config.mode = GPIO_MODE_INPUT;
        boot_button_config.pull_up_en = GPIO_PULLUP_ENABLE;
        gpio_config(&boot_button_config);

        status_led.setState(macrodeck::DeviceState::Idle);
        ESP_LOGI(kTag, "Waiting for Boot button press to send a media key...");

        bool prev_pressed = false;
        while (true)
        {
            bool pressed = (gpio_get_level(macrodeck::pins::kBootButton) == 0);
            if (pressed && !prev_pressed)
            {
                ESP_LOGI(kTag, "Boot button pressed. Sending media key...");
                status_led.setState(macrodeck::DeviceState::Triggered);
                usb_macro.sendShortcut(0, HID_KEY_SPACE);
                vTaskDelay(pdMS_TO_TICKS(200));
                status_led.setState(macrodeck::DeviceState::Idle);
            }
            prev_pressed = pressed;
            vTaskDelay(pdMS_TO_TICKS(20));
        }
    }
}