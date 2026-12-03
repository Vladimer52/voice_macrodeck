#pragma once

#include <cstdint>

namespace macrodeck
{
    class UsbMacro
    {
    public:
        bool init();
        bool isConnected() const;
        // send a media key to the host computer
        void SendMediaKey(uint16_t consummer_usage_code);
        // send a keyboard key to the host computer
        void sendShortcut(uint8_t modifier, uint8_t keycode);
    };
}