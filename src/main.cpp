#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <ESPmDNS.h>
#include <WiFi.h>
#include "SD.h"
#include "SPIFFS.h"
#include "Heartbeat.h"

AsyncWebServer server(80);
Heartbeat heart;

/**
 * Configure and start SPIFFS and SD
 */
void initFileSystem() {
    if (!SPIFFS.begin()) {
        Serial.println("Start SPIFFS failed");
    }
    if (!SD.begin()) {
        Serial.println("Start SD failed");
    }
}

/**
 * Wifi access point with ssid/pwd adilette/adilette
 */
void initWiFi() {
    WiFi.softAP("adilette", "adilette");
    IPAddress IP = WiFi.softAPIP();
    Serial.println("SSID: adilette");
    Serial.print("AP IP address: ");
    Serial.println(IP);
}

/**
 * nDNS / DNS-SD
 */
void initMDNS() {
    MDNS.begin("adilette");
    MDNS.addService("http", "tcp", 80);
}

/**
 * Define webserver handlers
 */
void initWebserver() {
    // root request
    server.on("/", [](AsyncWebServerRequest *request) {
        Serial.println("\nhandle root");
        request->redirect("/sd/");
    });

    // battery check
    server.on("/battery", HTTP_GET, [](AsyncWebServerRequest *request) {
        Serial.println("\nGET /battery");
        request->send(200, "text/plain", String(analogRead(35) / 4096.0 * 7.445));
    });

    // upload a file to SD
    server.on("/upload", HTTP_POST,
              [](AsyncWebServerRequest *request) {
                  Serial.println("\nPOST /upload");
                  request->send(200, "text/plain", "uploading...");
              },
              [](AsyncWebServerRequest *request, String filename, size_t index,
                 uint8_t *data, size_t len, bool final) {
                  if (!index) {
                      Serial.printf("\nstart uploading %s", filename.c_str());
                      String file = String("/www/") + filename;
                      request->_tempFile = SD.open(file.c_str(), FILE_WRITE);
                  }

                  request->_tempFile.write(data, len);

                  if (final) {
                      Serial.printf("\nuploading %s (%u B) ended", filename.c_str(),
                                    index + len);
                      request->_tempFile.close();
                      request->redirect("/");
                  }
              });

    // Map spiffs and sd. On the fs, the files must be saved undo /www/
    server.serveStatic("/spiffs/", SPIFFS, "/www/");
    server.serveStatic("/sd/", SD, "/www/");

    server.begin();
}

void setup() {
    Serial.begin(9600);
    Serial.println();
    initFileSystem();
    initWiFi();
    initMDNS();
    initWebserver();
}

void loop() {
    heart.beats();
    Serial.print(".");
    delay(8000);
}