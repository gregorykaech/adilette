//
// Created by jaica on 01.03.2020.
//

#ifndef _HEARTHBEAT_H_
#define _HEARTHBEAT_H_

#ifndef ESP32
#error Platform not supported
#endif

#include <Arduino.h>

class Heartbeat {
public:
    Heartbeat(uint8_t ledPin = BUILTIN_LED, uint8_t channel = 0) : channel(channel) {
        ledcSetup(channel, 5000, 8);
        ledcAttachPin(ledPin, channel);
    }

    void beats() {
        for (float in = 0.5 * PI; in < 2.5 * PI; in += PI / 1000) {
            long out = map((sin(in) * 1000), -1000, 1000, 0, 255);
            ledcWrite(this->channel, out);
            delay(1);
        }
        ledcWrite(0, 256);
    }

private:
    uint8_t channel;
};

#endif /* _HEARTHBEAT_H_ */