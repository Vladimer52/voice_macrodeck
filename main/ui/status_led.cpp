#include "status_led.hpp"
#include "esp_log.h"

namespace macrodeck
{
    namespace
    {
        constexpr const char *kTag = "StatusLed";
    }

    StatusLed::StatusLed(gpio_num_t gpio_num) : pin_(gpio_num) {}

    StatusLed::~StatusLed()
    {
        if (strip_)
        {
            led_strip_del(strip_);
        }
    }

    void StatusLed::setState(DeviceState state)
    {
        switch (state)
        {
        case DeviceState::Idle:
            setRgb(0, 8, 25); // Blue
            break;
        case DeviceState::Listening:
            setRgb(0, 35, 5); // Green
            break;
        case DeviceState::Triggered:
            setRgb(40, 40, 40); // White
            break;
        case DeviceState::Error:
            setRgb(40, 0, 0); // Red
            break;
        default:
            setRgb(0, 0, 0); // Off
            break;
        }
    }

    bool StatusLed::init()
    {
        led_strip_config_t strip_config = {};
        strip_config.strip_gpio_num = pin_;
        strip_config.max_leds = 1;
        strip_config.led_pixel_format = LED_PIXEL_FORMAT_GRB;
        strip_config.led_model = LED_MODEL_WS2812;

        led_strip_rmt_config_t rmt_config = {};
        rmt_config.clk_src = RMT_CLK_SRC_DEFAULT;
        rmt_config.resolution_hz = 10 * 1000 * 1000; // 10MHz
        ESP_LOGI(kTag, "Initializing LED strip on GPIO %d", pin_);

        esp_err_t err = led_strip_new_rmt_device(&strip_config, &rmt_config, &strip_);
        if (err != ESP_OK)
        {
            ESP_LOGE(kTag, "Failed to create LED strip device: %s", esp_err_to_name(err));
            return false;
        }
        led_strip_clear(strip_);
        return true;
    }

    void StatusLed::setRgb(uint8_t r, uint8_t g, uint8_t b)
    {
        if (!strip_)
        {
            ESP_LOGE(kTag, "LED strip not initialized");
            return;
        }
        led_strip_set_pixel(strip_, 0, r, g, b);
        led_strip_refresh(strip_);
        ESP_LOGI(kTag, "Set LED color to R:%d G:%d B:%d", r, g, b);
    }

}