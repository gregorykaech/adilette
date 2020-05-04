//
// Created by grego on 27.04.2020.
//

#ifndef ADILETTE_CONTROLER_H
#define ADILETTE_CONTROLER_H

#include <SparkFun_ADXL345.h>
#include <ESPAsyncWebServer.h>
#include <esp_peripherals.h>
#include <audio_pipeline.h>
#include "Step.h"
#include "esp_gap_bt_api.h"
#include "DFRobot_BMI160.h"


/**
 * Main controler for project adilette
 */
class Controler {

public:
    void initializeAccelerometer();

    bool isAccelerometerInitialized();

    bool isNewTap();

    void initializeFileSystem();

    bool isFileSystemInitialized();

    void initializeSerial();

    bool isSerialInitialized();

    void enableBluetooth(const char *remote_name);

    void disableBluetooth();

    bool isBluetoothEnabled();

    void startAudioPipeline(const char *file);

    void stopAudioPipeline();

    void updateAudioPipeline();

    bool isAudioPipelineStarted();

    void enableWiFi();

    void disableWiFi();

    bool isWiFiEnabled();

    void enableWebserver(const Step *stepP, bool *adminMode);

    void disableWebserver();

    bool isWebserverEnabled();

private:
    AsyncWebServer *webserver;
    ADXL345 *adxl;
    DFRobot_BMI160 *bmi160;
    uint16_t step;


    esp_periph_handle_t bt_periph = nullptr;
    audio_pipeline_handle_t pipeline;
    esp_periph_set_handle_t set= nullptr;
    audio_event_iface_handle_t evt= nullptr;
    audio_element_handle_t fatfs_stream_reader= nullptr, bt_stream_writer= nullptr, mp3_decoder= nullptr;


    bool accelerometerInitialized = false;
    bool fileSystemInitialized = false;
    bool serialInitialized = false;
    bool bluetoothEnabled = false;
    bool audioPipelineStarted = false;
    bool wiFiEnabled = false;
    bool webserverEnabled = false;
};

#endif //ADILETTE_CONTROLER_H
