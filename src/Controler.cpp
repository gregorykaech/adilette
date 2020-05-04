//
// Created by grego on 27.04.2020.
//
#define CORE_DEBUG_LEVEL ARDUHAL_LOG_LEVEL_VERBOSE

#include "esp_log.h"
#include "Controler.h"
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include <WiFi.h>
#include "SD.h"
#include "esp32-hal-bt.h"
#include <audio_pipeline.h>
#include <fatfs_stream.h>
#include <mp3_decoder.h>
#include "esp_peripherals.h"
#include <a2dp_stream.h>
#include <board.h>
#include "esp_bt_main.h"
#include "bluetooth_service.h"

#define WIFI_SSID "adilette"
#define WIFI_PWD "adilette"
#define BT_LOCAL_DEVICE_NAME "ADILETTE_BT"

#define TAG_CTRL "CONTROLER_ADILETTE"

#define ADXL345 0
#define BMI160 1

//
// File system
//
void Controler::initializeFileSystem() {
    if (!fileSystemInitialized) {
        ESP_LOGI(TAG_CTRL, "Start SD");
        fileSystemInitialized = true;
        if (!SD.begin()) {
            ESP_LOGE(TAG_CTRL, "Start SD failed");
            fileSystemInitialized = false;
        }
    }
}

bool Controler::isFileSystemInitialized() {
    return fileSystemInitialized;
}

//
// Serial
//
void Controler::initializeSerial() {
    if (!serialInitialized) {
        ESP_LOGI(TAG_CTRL, "Initialize Serial to 115200 baud");
        Serial.begin(115200);
        serialInitialized = true;
    }
}

bool Controler::isSerialInitialized() {
    return serialInitialized;
}


//
// Accelerometer
//
void Controler::initializeAccelerometer() {
    if (!accelerometerInitialized) {
        ESP_LOGI(TAG_CTRL, "Initialize accelerometer");
#if ADXL345
        adxl = new ADXL345();
        adxl->powerOn();                     // Power on the ADXL345
        adxl->setActivityXYZ(0, 0, 0);       // Disable movement detection
        adxl->setTapDetectionOnXYZ(0, 0, 1); // Detect taps in the directions Z
        adxl->setTapThreshold(40);           // 62.5 mg per increment
        adxl->setTapDuration(20);            // 625 μs per increment
        adxl->singleTapINT(1);
        //
        // Print configuration
        //
        ESP_LOGI(TAG_CTRL, "ADXL345");
        ESP_LOGI(TAG_CTRL, "  > tapDuration:%d", adxl->getTapDuration());
        ESP_LOGI(TAG_CTRL, "  > tapThreshold:%d", adxl->getTapThreshold());
        ESP_LOGI(TAG_CTRL, "  > tapDetectionOnX:%d", adxl->isTapDetectionOnX());
        ESP_LOGI(TAG_CTRL, "  > tapDetectionOnY:%d", adxl->isTapDetectionOnY());
        ESP_LOGI(TAG_CTRL, "  > tapDetectionOnZ:%d", adxl->isTapDetectionOnZ());
#elif BMI160
        bmi160 = new DFRobot_BMI160();
        const int8_t i2c_addr = 0x69;
        bmi160->I2cInit(i2c_addr);
        bmi160->setInt(2);
        bmi160->setStepCounter();
        bmi160->setStepPowerMode(bmi160->stepNormalPowerMode);
        ESP_LOGI(TAG_CTRL, "DFRobot BMI160");
        ESP_LOGI(TAG_CTRL, "  > Step counter initialized");
#endif
        accelerometerInitialized = true;
    }
}

bool Controler::isAccelerometerInitialized() {
    return accelerometerInitialized;
}

bool Controler::isNewTap() {
    if (accelerometerInitialized) {
#if ADXL345
        byte interrupts = adxl->getInterruptSource();
        return adxl->triggered(interrupts, ADXL345_SINGLE_TAP);
#elif BMI160
        uint16_t stepCounter = 0;
        bmi160->readStepCounter(&stepCounter);
        if (step < stepCounter) {
            step = stepCounter;
            return true;
        }
#endif
    }
    return false;
}


//
// Bluetooth
//
void Controler::enableBluetooth(const char *remote_name) {

    if (!bluetoothEnabled) {
        ESP_LOGI(TAG_CTRL, "Enable Bluetooth");
        bluetooth_service_cfg_t config = {BT_LOCAL_DEVICE_NAME, remote_name, BLUETOOTH_A2DP_SOURCE};
        delay(10);
        ESP_ERROR_CHECK(bluetooth_service_start(&config));
        bluetoothEnabled = true;
    }
}

void Controler::disableBluetooth() {
    if (bluetoothEnabled) {
        ESP_LOGI(TAG_CTRL, "Disable Bluetooth");
        bluetooth_service_destroy();
        bluetoothEnabled = false;
    }
}

bool Controler::isBluetoothEnabled() {
    return bluetoothEnabled;
}

//
// Audio pipeline
//
void Controler::startAudioPipeline(const char *file) {
    if (!audioPipelineStarted) {
        ESP_LOGI(TAG_CTRL, "Start audio pipeline");
        audioPipelineStarted = true;
        return; // TODO remove

        ESP_LOGI(TAG_CTRL, "[ 1 ] Mount sdcard");
        // Initialize peripherals management
        esp_periph_config_t periph_cfg = DEFAULT_ESP_PERIPH_SET_CONFIG();
        set = esp_periph_set_init(&periph_cfg);

        ESP_LOGI(TAG_CTRL, "[ 2 ] Start codec chip");
        audio_board_handle_t board_handle = audio_board_init();
        audio_hal_ctrl_codec(board_handle->audio_hal, AUDIO_HAL_CODEC_MODE_DECODE, AUDIO_HAL_CTRL_START);

        ESP_LOGI(TAG_CTRL, "[3.0] Create audio pipeline for playback");
        audio_pipeline_cfg_t pipeline_cfg = DEFAULT_AUDIO_PIPELINE_CONFIG();
        pipeline = audio_pipeline_init(&pipeline_cfg);
        mem_assert(pipeline);

        ESP_LOGI(TAG_CTRL, "[3.1] Create fatfs stream to read data from sdcard");
        fatfs_stream_cfg_t fatfs_cfg;

        fatfs_cfg.buf_sz = FATFS_STREAM_BUF_SIZE;
        fatfs_cfg.out_rb_size = FATFS_STREAM_RINGBUFFER_SIZE;
        fatfs_cfg.task_stack = FATFS_STREAM_TASK_STACK;
        fatfs_cfg.task_core = FATFS_STREAM_TASK_CORE;
        fatfs_cfg.task_prio = FATFS_STREAM_TASK_PRIO;

        fatfs_cfg.type = AUDIO_STREAM_READER;
        fatfs_stream_reader = fatfs_stream_init(&fatfs_cfg);

        ESP_LOGI(TAG_CTRL, "[3.2] Create mp3 decoder to decode mp3 file");
        mp3_decoder_cfg_t mp3_cfg = DEFAULT_MP3_DECODER_CONFIG();
        mp3_decoder = mp3_decoder_init(&mp3_cfg);

        ESP_LOGI(TAG_CTRL, "[3.3] Create Bluetooth stream");
        bt_stream_writer = bluetooth_service_create_stream();

        ESP_LOGI(TAG_CTRL, "[3.4] Register all elements to audio pipeline");
        audio_pipeline_register(pipeline, fatfs_stream_reader, "file");
        audio_pipeline_register(pipeline, mp3_decoder, "mp3");
        audio_pipeline_register(pipeline, bt_stream_writer, "bt");

        ESP_LOGI(TAG_CTRL, "[3.5] Link it together [sdcard]-->fatfs_stream-->mp3_decoder-->bt_stream-->[bt sink]");
        const char *link_tag[] = {"file", "mp3", "bt"};
        audio_pipeline_link(pipeline, link_tag, 3);

        ESP_LOGI(TAG_CTRL, "[3.6] Set up uri (file as fatfs_stream, mp3 as mp3 decoder, and default output is i2s)");
        String fileUri = "/sd/www/" + String(file);
        audio_element_set_uri(fatfs_stream_reader, fileUri.c_str());

        ESP_LOGI(TAG_CTRL, "[3.7] Create bt peripheral");
        bt_periph = bt_create_periph();

        ESP_LOGI(TAG_CTRL, "[3.8] Start bt peripheral");
        esp_periph_start(set, bt_periph);

        ESP_LOGI(TAG_CTRL, "[ 4 ] Set up  event listener");
        audio_event_iface_cfg_t evt_cfg = AUDIO_EVENT_IFACE_DEFAULT_CFG();
        evt = audio_event_iface_init(&evt_cfg);

        ESP_LOGI(TAG_CTRL, "[4.1] Listening event from all elements of pipeline");
        audio_pipeline_set_listener(pipeline, evt);

        ESP_LOGI(TAG_CTRL, "[4.2] Listening event from peripherals");
        audio_event_iface_set_listener(esp_periph_set_get_event_iface(set), evt);

        ESP_LOGI(TAG_CTRL, "[ 5 ] Start audio_pipeline");
        audio_pipeline_run(pipeline);

        ESP_LOGI(TAG_CTRL, "[ 6 ] Listen for all pipeline events");
    }
}

void Controler::stopAudioPipeline() {
    if (audioPipelineStarted) {
        ESP_LOGI(TAG_CTRL, "[ 7 ] Stop audio_pipeline");
        audio_pipeline_terminate(pipeline);

        /* Terminal the pipeline before removing the listener */
        audio_pipeline_remove_listener(pipeline);

        /* Stop all periph before removing the listener */
        esp_periph_set_stop_all(set);
        audio_event_iface_remove_listener(esp_periph_set_get_event_iface(set), evt);

        /* Make sure audio_pipeline_remove_listener & audio_event_iface_remove_listener are called before destroying event_iface */
        audio_event_iface_destroy(evt);

        /* Release all resources */
        audio_pipeline_unregister(pipeline, bt_stream_writer);
        audio_pipeline_unregister(pipeline, fatfs_stream_reader);
        audio_pipeline_unregister(pipeline, mp3_decoder);
        audio_pipeline_deinit(pipeline);
        audio_element_deinit(bt_stream_writer);
        audio_element_deinit(fatfs_stream_reader);
        audio_element_deinit(mp3_decoder);
        esp_periph_set_destroy(set);

        bt_periph = nullptr;
        pipeline = nullptr;
        set = nullptr;
        evt = nullptr;
        fatfs_stream_reader = nullptr;
        bt_stream_writer = nullptr;
        mp3_decoder = nullptr;

        audioPipelineStarted = false;
    }
}

void Controler::updateAudioPipeline() {
    if (audioPipelineStarted) {
        audio_event_iface_msg_t msg;
        TickType_t waitTime = 100 / portTICK_PERIOD_MS;
        esp_err_t ret = audio_event_iface_listen(evt, &msg, waitTime);
        if (ret != ESP_OK) {
            //ESP_LOGE(TAG_CTRL, "[ * ] Event interface error : %d", ret);
            return;
        }
        Serial.println("receive cmd");
        ESP_LOGI(TAG_CTRL, "[ * ] AudioPipeline event : cmd:%d, source type:%d, source:%d", msg.cmd, msg.source_type,
                 msg.source);

        if ((msg.source_type == AUDIO_ELEMENT_TYPE_ELEMENT) && (msg.source == (void *) mp3_decoder)) {
            if (msg.cmd == AEL_MSG_CMD_REPORT_MUSIC_INFO) {
                audio_element_info_t music_info = {0};
                audio_element_getinfo(mp3_decoder, &music_info);
                ESP_LOGI(TAG_CTRL, "[ * ] Receive music info from mp3 decoder, sample_rates=%d, bits=%d, ch=%d",
                         music_info.sample_rates, music_info.bits, music_info.channels);
            } else if (msg.cmd == AEL_MSG_CMD_REPORT_STATUS) {
                audio_element_state_t state;
                audio_element_getstate(mp3_decoder, &state);
                ESP_LOGI(TAG_CTRL, "[ * ] AEL_MSG_CMD_REPORT_STATUS (%d)", state);
                if (state == AEL_STATE_FINISHED) {
                    ESP_LOGI(TAG_CTRL, "[ * ] AEL_STATE_FINISHED");
                    stopAudioPipeline();
                }
            } else if (msg.cmd == AEL_MSG_CMD_REPORT_POSITION) {
                ESP_LOGI(TAG_CTRL, "[ * ] AEL_MSG_CMD_REPORT_POSITION");
            }
        }
        if (msg.source_type == PERIPH_ID_BLUETOOTH
            && msg.source == (void *) bt_periph) {
            if ((msg.cmd == PERIPH_BLUETOOTH_DISCONNECTED) || (msg.cmd == PERIPH_BLUETOOTH_AUDIO_SUSPENDED)) {
                ESP_LOGW(TAG_CTRL, "[ * ] Bluetooth disconnected or suspended (%d)", msg.cmd);
                periph_bt_stop(bt_periph);
                stopAudioPipeline();
            } else if (msg.cmd == PERIPH_BLUETOOTH_CONNECTED) {
                ESP_LOGI(TAG_CTRL, "[ * ] PERIPH_BLUETOOTH_CONNECTED");
            } else if (msg.cmd == PERIPH_BLUETOOTH_AUDIO_STARTED) {
                ESP_LOGI(TAG_CTRL, "[ * ] PERIPH_BLUETOOTH_AUDIO_STARTED");
            } else if (msg.cmd == PERIPH_BLUETOOTH_AUDIO_STOPPED) {
                ESP_LOGI(TAG_CTRL, "[ * ] PERIPH_BLUETOOTH_AUDIO_STOPPED");
            }
        }
    }
}

bool Controler::isAudioPipelineStarted() {
    return audioPipelineStarted;
}


//
// WiFi
//
void Controler::enableWiFi() {
    if (!wiFiEnabled) {
        ESP_LOGI(TAG_CTRL, "Enable WiFi");
        ESP_LOGI(TAG_CTRL, "WiFi configuration");
        WiFi.softAP(WIFI_SSID, WIFI_PWD);
        ESP_LOGI(TAG_CTRL, "SSID: %s", WIFI_SSID);
        ESP_LOGI(TAG_CTRL, "IP address: %s", WiFi.softAPIP().toString().c_str());
        wiFiEnabled = true;
    }
}

void Controler::disableWiFi() {
    if (wiFiEnabled) {
        ESP_LOGI(TAG_CTRL, "Disable WiFi");
        WiFi.mode(WIFI_OFF);
        wiFiEnabled = false;
    }
}

bool Controler::isWiFiEnabled() {
    return wiFiEnabled;
}


//
// Webserver
//
void Controler::enableWebserver(const Step *step, bool *adminMode) {
    if (!isWebserverEnabled()) {
        ESP_LOGI(TAG_CTRL, "Configure and start the webserver");
        webserver = new AsyncWebServer(80);

        // root request
        webserver->on("/", [](AsyncWebServerRequest *request) {
            ESP_LOGD(TAG_CTRL, "handle root");
            request->redirect("/sd/");
        });

        // battery check
        webserver->on("/battery", HTTP_GET, [](AsyncWebServerRequest *request) {
//            ESP_LOGD(TAG_CTRL, "GET /battery");
            request->send(200, "text/plain", String(analogRead(35) / 4096.0 * 7.445));
        });

        // rhythm check
        webserver->on("/rhythm", HTTP_GET, [=](AsyncWebServerRequest *request) {
//            ESP_LOGD(TAG_CTRL, "GET /rhythm");
            request->send(200, "text/plain", String(step->getRhythm()));
        });

        // step check
        webserver->on("/step", HTTP_GET, [=](AsyncWebServerRequest *request) {
//            ESP_LOGD(TAG_CTRL, "GET /step");
            request->send(200, "text/plain", String(step->getStepCounter()));
        });

        // admin mode
        webserver->on("/disableadmin", HTTP_PUT, [=](AsyncWebServerRequest *request) {
            ESP_LOGD(TAG_CTRL, "PUT /disableadmin");
            *adminMode = false;
            request->send(200, "text/plain", "bye!");
        });
        webserver->on("/enableadmin", HTTP_PUT, [&](AsyncWebServerRequest *request) {
            ESP_LOGD(TAG_CTRL, "PUT /enableadmin");
            *adminMode = true;
            request->send(200, "text/plain");
        });

        // upload a file to SD
        webserver->on("/upload", HTTP_POST,
                      [](AsyncWebServerRequest *request) {
                          ESP_LOGD(TAG_CTRL, "POST /upload");
                          request->send(200, "text/plain", "uploading...");
                      },
                      [](AsyncWebServerRequest *request, String filename, size_t index,
                         uint8_t *data, size_t len, bool final) {
                          if (!index) {
                              ESP_LOGD(TAG_CTRL, "start uploading %s", filename.c_str());
                              String file = String("/www/") + filename;
                              request->_tempFile = SD.open(file.c_str(), FILE_WRITE);
                          }

                          request->_tempFile.write(data, len);

                          if (final) {
                              ESP_LOGD(TAG_CTRL, "uploading %s (%u B) ended", filename.c_str(),
                                       index + len);
                              request->_tempFile.close();
                              request->redirect("/");
                          }
                      });
        // rhythm check
        webserver->on("/favicon.ico", HTTP_GET, [](AsyncWebServerRequest *request) {
            ESP_LOGD(TAG_CTRL, "GET /favicon.ico");
            request->send(200);
        });


        // Map sd. On the fs, the files must be saved undo /www/
        webserver->serveStatic("/sd/", SD, "/www/");

        webserver->begin();
        webserverEnabled = true;
    }
}

void Controler::disableWebserver() {
    if (webserverEnabled) {
        ESP_LOGI(TAG_CTRL, "Stop the webserver");
        delete webserver;
        webserverEnabled = false;
    }
}

bool Controler::isWebserverEnabled() {
    return webserverEnabled;
}
