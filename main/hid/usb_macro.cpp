#include "usb_macro.hpp"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "tinyusb.h"
#include "class/hid/hid_device.h"

namespace
{
    constexpr const char *kTag = "UsbMacro";

    const uint8_t kHidReportDescriptor[] = {
        TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(HID_ITF_PROTOCOL_KEYBOARD)),
        TUD_HID_REPORT_DESC_MOUSE(HID_REPORT_ID(HID_ITF_PROTOCOL_MOUSE))};

    const char *kHidStringDescriptor[5] = {
        (char[]){0x09, 0x04},       // 0: is supported language is English (0x0409)
        "Espressif",                // 1: Manufacturer
        "ESP32-S3 Voice MacroDeck", // 2: Product
        "0001",                     // 3: Serials, should use chip ID
        "HID Macro Interface",      // 4: HID
    };

    constexpr uint16_t kConfigDescLen = TUD_CONFIG_DESC_LEN + TUD_HID_DESC_LEN;
    const uint8_t kHidConfigurationDescriptor[] = {
        TUD_CONFIG_DESCRIPTOR(1, 1, 0, kConfigDescLen, TUSB_DESC_CONFIG_ATT_REMOTE_WAKEUP, 100),
        TUD_HID_DESCRIPTOR(0, 4, false, sizeof(kHidReportDescriptor), 0x81, 16, 10),
    };
} // namespace

// c-callbacks for link with tinyusb
extern "C"
{
    uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance)
    {
        return kHidReportDescriptor;
    }

    uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t *buffer, uint16_t reqlen)
    {
        // we don't need to handle this callback for our use case
        return 0;
    }

    void tud_hid_set_report_cb(uint8_t instance, uint8_t report_id, hid_report_type_t report_type, uint8_t const *buffer, uint16_t bufsize)
    {
        // we don't need to handle this callback for our use case
    }
} // extern "C"

namespace macrodeck
{
    bool UsbMacro::init()
    {
        tinyusb_config_t tusb_cfg = {};
        tusb_cfg.device_descriptor = nullptr;
        tusb_cfg.string_descriptor = kHidStringDescriptor;
        tusb_cfg.string_descriptor_count = sizeof(kHidStringDescriptor) / sizeof(kHidStringDescriptor[0]);
        tusb_cfg.external_phy = false;
        tusb_cfg.configuration_descriptor = kHidConfigurationDescriptor;

        esp_err_t err = tinyusb_driver_install(&tusb_cfg);
        if (err != ESP_OK)
        {
            ESP_LOGE(kTag, "Failed to install TinyUSB driver: %s", esp_err_to_name(err));
            return false;
        }

        ESP_LOGI(kTag, "TinyUSB driver installed successfully");
        return true;
    }

    bool UsbMacro::isConnected() const
    {
        return tud_mounted();
    }

    void UsbMacro::SendMediaKey(uint16_t consummer_usage_code)
    {
        if (!isConnected())
        {
            ESP_LOGW(kTag, "USB not connected. Cannot send media key.");
            return;
        }

        tud_hid_report(3, &consummer_usage_code, sizeof(consummer_usage_code));
        vTaskDelay(pdMS_TO_TICKS(30));

        uint16_t release_code = 0;
        tud_hid_report(3, &release_code, sizeof(release_code));
    }

    void UsbMacro::sendShortcut(uint8_t modifier, uint8_t keycode)
    {
        if (!isConnected())
        {
            ESP_LOGW(kTag, "USB not connected. Cannot send shortcut.");
            return;
        }
        uint8_t keycodes[6] = {keycode, 0, 0, 0, 0, 0};
        tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, modifier, keycodes);
        vTaskDelay(pdMS_TO_TICKS(30));

        tud_hid_keyboard_report(HID_ITF_PROTOCOL_KEYBOARD, 0, nullptr);
    }
}