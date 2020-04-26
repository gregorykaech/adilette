//
// Created by jaica on 01.03.2020.
//

#define CORE_DEBUG_LEVEL ARDUHAL_LOG_LEVEL_VERBOSE

#include "esp_log.h"
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include "SD.h"
#include "SPIFFS.h"
#include "Step.h"
#include "sdtop3tobt.h"
#include <SparkFun_ADXL345.h>

#define MAIN_TAG "MAIN";
#define WIFI_SSID "adilette"
#define WIFI_PWD "adilette"

AsyncWebServer server(80);
Step step;
ADXL345 adxl = ADXL345();


void initSerial() {
    ESP_LOGI(MAIN_TAG, "Initialize Serial to 9600 baud");
    Serial.begin(115200);
    Serial.println();
}


/**
 * Configure and start SPIFFS and SD
 */
void initFileSystem() {
//    ESP_LOGI(MAIN_TAG, "Start SPIFFS");
//    if (!SPIFFS.begin()) {
//        ESP_LOGE(MAIN_TAG, "Start SPIFFS failed");
//    }
    ESP_LOGI(MAIN_TAG, "Start SD");
    if (!SD.begin()) {
        ESP_LOGE(MAIN_TAG, "Start SD failed");
    }
}


/**
 * Wifi access point with ssid/pwd adilette/adilette
 */
void initWiFi() {
    ESP_LOGI(MAIN_TAG, "WiFi configuration");
    WiFi.softAP(WIFI_SSID, WIFI_PWD);
    ESP_LOGI(MAIN_TAG, "SSID: %s", WIFI_SSID);
    ESP_LOGI(MAIN_TAG, "AP IP address: %s", WiFi.softAPIP().toString().c_str());
}


/**
 * nDNS / DNS-SD
 */
void initMDNS() {
    ESP_LOGI(MAIN_TAG, "Register adilette in MDNS");
    MDNS.begin("adilette");
    MDNS.addService("http", "tcp", 80);
}


/**
 * Define webserver handlers
 */
void initWebserver() {
    ESP_LOGI(MAIN_TAG, "Configure and start the webserver");

    // root request
    server.on("/", [](AsyncWebServerRequest *request) {
        ESP_LOGD(MAIN_TAG, "handle root");
        request->redirect("/sd/");
    });

    // battery check
    server.on("/battery", HTTP_GET, [](AsyncWebServerRequest *request) {
        ESP_LOGD(MAIN_TAG, "GET /battery");
        request->send(200, "text/plain", String(analogRead(35) / 4096.0 * 7.445));
    });

    // rhythm check
    server.on("/rhythm", HTTP_GET, [](AsyncWebServerRequest *request) {
        ESP_LOGD(MAIN_TAG, "GET /rhythm");
        request->send(200, "text/plain", String(step.getRhythm()));
    });

    // upload a file to SD
    server.on("/upload", HTTP_POST,
              [](AsyncWebServerRequest *request) {
                  ESP_LOGD(MAIN_TAG, "POST /upload");
                  request->send(200, "text/plain", "uploading...");
              },
              [](AsyncWebServerRequest *request, String filename, size_t index,
                 uint8_t *data, size_t len, bool final) {
                  if (!index) {
                      ESP_LOGD(MAIN_TAG, "start uploading %s", filename.c_str());
                      String file = String("/www/") + filename;
                      request->_tempFile = SD.open(file.c_str(), FILE_WRITE);
                  }

                  request->_tempFile.write(data, len);

                  if (final) {
                      ESP_LOGD(MAIN_TAG, "uploading %s (%u B) ended", filename.c_str(),
                               index + len);
                      request->_tempFile.close();
                      request->redirect("/");
                  }
              });
    // rhythm check
    server.on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest *request) {
        ESP_LOGD(MAIN_TAG, "GET /favicon.ico");
        request->send(200);
    });


    // Map spiffs and sd. On the fs, the files must be saved undo /www/
    server.serveStatic("/spiffs/", SPIFFS, "/www/");
    server.serveStatic("/sd/", SD, "/www/");

    server.begin();
}


void initAccelerometer() {
    adxl.powerOn();                     // Power on the ADXL345
    adxl.setActivityXYZ(0, 0, 0);       // Disable movement detection
    adxl.setTapDetectionOnXYZ(0, 0, 1); // Detect taps in the directions Z
    adxl.setTapThreshold(40);           // 62.5 mg per increment
    adxl.setTapDuration(20);            // 625 μs per increment
    adxl.singleTapINT(1);
    //
    // Print configuration
    //
    ESP_LOGI(MAIN_TAG, "Configure ADXL345");
    ESP_LOGI(MAIN_TAG, "  tapDuration:%d", adxl.getTapDuration());
    ESP_LOGI(MAIN_TAG, "  tapThreshold:%d", adxl.getTapThreshold());
    ESP_LOGI(MAIN_TAG, "  tapDetectionOnX:%d", adxl.isTapDetectionOnX());
    ESP_LOGI(MAIN_TAG, "  tapDetectionOnY:%d", adxl.isTapDetectionOnY());
    ESP_LOGI(MAIN_TAG, "  tapDetectionOnZ:%d", adxl.isTapDetectionOnZ());
}


bool isNewStep() {
    byte interrupts = adxl.getInterruptSource();
    return adxl.triggered(interrupts, ADXL345_SINGLE_TAP);
}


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
    }
}


void setup() {
    initSerial();
    initFileSystem();
//    initWiFi();
//    initMDNS();
//    initWebserver();
//    initAccelerometer();
    initAudioPipeline();
}


void loop() {
    return;
    //
    // If new step then add it to the step
    // counter and switch on the led animation.
    //
    if (isNewStep()) {
        step.addAStep();
        writeRhythm(step.getRhythm());
    }
    //
    // If the music is stopped then select
    // a new one according to the rhythm.
    //
    // TODO
}
