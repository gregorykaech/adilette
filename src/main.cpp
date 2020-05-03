//
// Created by jaica on 01.03.2020.
//
#define CORE_DEBUG_LEVEL ARDUHAL_LOG_LEVEL_VERBOSE
#include "esp_log.h"
#include <Arduino.h>
#include "Step.h"
#include "Controler.h"

#define BT_REMOTE_DEVICE_NAME "Philips BT6050"

const char *TAG = "MAIN";

Step step;
bool adminMode = true;
Controler controler;

/**
 * only for demonstration
 */
void writeRhythm(Step::Rhythm rhythm) {
    pinMode(LED_BUILTIN, OUTPUT);
    switch (rhythm) {
        case Step::fast:
            digitalWrite(LED_BUILTIN, LOW);
            delay(40);
            digitalWrite(LED_BUILTIN, HIGH);
            delay(40);
        case Step::middle:
            digitalWrite(LED_BUILTIN, LOW);
            delay(40);
            digitalWrite(LED_BUILTIN, HIGH);
            delay(40);
        case Step::slow:
            digitalWrite(LED_BUILTIN, LOW);
            delay(40);
            digitalWrite(LED_BUILTIN, HIGH);
        case Step::unknown:
            break;
    }
}


void setup() {
    esp_log_level_set("*", ESP_LOG_WARN);
    esp_log_level_set("CONTROLER_ADILETTE", ESP_LOG_DEBUG);
    esp_log_level_set("MAIN", ESP_LOG_DEBUG);
    esp_log_level_set("STEP", ESP_LOG_DEBUG);

    controler.initializeSerial();
    controler.initializeAccelerometer();
    controler.initializeFileSystem();
}

void loop() {
    controler.updateAudioPipeline();
    //
    // If new tap (step) then add a step in
    // counter and switch on the led animation.
    //
    if (controler.isNewTap()) {
        step.addAStep();
        writeRhythm(step.getRhythm());
    }
    //
    // Check if admin mode is enabled
    //
    if (adminMode) {
        controler.stopAudioPipeline();
        controler.disableBluetooth();
        controler.enableWiFi();
        controler.enableWebserver(&step, &adminMode);
        return;
    } else {
        controler.disableWebserver();
        controler.disableWiFi();
        controler.enableBluetooth(BT_REMOTE_DEVICE_NAME);
    }
    //
    // If the music is stopped or finished then select
    // a new one according to the rhythm.
    //
    if (!controler.isAudioPipelineStarted()) {
        String file = "";
        Step::Rhythm rhythm = step.getRhythm();
        switch (rhythm) {
            case Step::Rhythm::slow:
                file = "slow.mp3";
                break;
            case Step::Rhythm::middle:
                file = "middle.mp3";
                break;
            case Step::Rhythm::fast:
                file = "fast.mp3";
                break;
            case Step::Rhythm::unknown:
                break;
        }
        if (rhythm != Step::unknown) {
            ESP_LOGI(TAG, "File %s selected. Rhythm is %d", file.c_str(), rhythm);
            controler.startAudioPipeline(file.c_str());
        }
    }
}
