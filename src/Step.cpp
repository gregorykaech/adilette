//
// Created by jaica on 15.04.2020.
//

#define CORE_DEBUG_LEVEL ARDUHAL_LOG_LEVEL_VERBOSE

#include "Step.h"
#include "esp_log.h"
#include <Arduino.h>

const char *STEP_TAG = "STEP";

#define NB_OF_STEPS_FOR_RHYTHM 5
#define STEP_DURATION_FOR_SLOW_RHYTHM 1000
#define STEP_DURATION_FOR_MIDDLE_RHYTHM 800
#define STEP_DURATION_FOR_FAST_RHYTHM 500


void Step::addAStep() {
    stepCounter++;
    updateRhythm();
    ESP_LOGI(STEP_TAG, "Step added. counter:%d", stepCounter);
}


long Step::getStepCounter() const {
    return stepCounter;
}


Step::Rhythm Step::getRhythm() const {
    return rhythm;
}


void Step::updateRhythm() {
    //
    // The algorithm uses 5 (NB_OF_STEPS_FOR_RHYTHM) steps to calculate a new rhythm
    //
    if ((stepCounter % NB_OF_STEPS_FOR_RHYTHM) == 0) {
        long timestamp = millis();
        long durationPerStep = (timestamp - refTimestamp) / NB_OF_STEPS_FOR_RHYTHM;
        if (durationPerStep < STEP_DURATION_FOR_FAST_RHYTHM) {
            rhythm = fast;
        } else if (durationPerStep < STEP_DURATION_FOR_MIDDLE_RHYTHM) {
            rhythm = middle;
        } else {
            rhythm = slow;
        }
        refTimestamp = timestamp;
        ESP_LOGI(STEP_TAG, "Rhythm:%d (duration per step:%dms)", rhythm, durationPerStep);
    }
}
