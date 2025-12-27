#include<Arduino.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "display/display_manager.h"
#include <WiFi.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

display_manager display_object_001;

TaskHandle_t display_taskhandler_001 = NULL;
TaskHandle_t data_taskhandler_001 = NULL;
TaskHandle_t time_taskhandler_001 = NULL;
QueueHandle_t display_queue_001 = NULL;

const char* ssid = "19_20 2.4G";
const char* password = "VMKBConnect";

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 19800, 60000);

int s = 0;
int currentHour = 0;
int currentMinute = 0;
int currentSecond = 0;

typedef struct {
    uint8_t block_number;
    String text;
} display_command_001;

void display_task_001(void *parameter);
void data_task_001(void *parameter);
void time_sync_task_001(void *parameter);
bool connectToWiFi();

void setup(){
    Serial.begin(115200);
    Serial.println("Setup is intialzing....");

    if (connectToWiFi()){
        timeClient.begin();
        timeClient.update();
        Serial.println("WiFi and NTP intiallezed...");
    } else {
        Serial.println("Error at WiFi");
    }

    if (display_object_001.begin()){
        Serial.println("Display setup is completed..");
        display_object_001.block_1("1");
        delay(500);

        display_object_001.block_2("2");
        delay(500);

        display_object_001.block_3("3");
        delay(500);

        display_object_001.block_4("4");
        delay(500);

        display_object_001.block_5("5");
        delay(500);

        display_object_001.clear();
    } else {
        Serial.println("Display initialization failed!");
        return;
    }

    display_queue_001 = xQueueCreate(10, sizeof(display_command_001));

    xTaskCreate(display_task_001, "display_task", 4096, NULL, 2, &display_taskhandler_001);
    xTaskCreate(data_task_001, "data_task_001", 4096, NULL, 1, &data_taskhandler_001);
    xTaskCreate(time_sync_task_001, "time_sync_001", 4096, NULL, 3, &time_taskhandler_001);

    Serial.println("RTOS setup is complete...");

}

void loop(){
    vTaskDelete(NULL);
}

// manages the data flow to display the data
void display_task_001(void *parameter){
    while (1){
        display_command_001 cmd;
        if (xQueueReceive(display_queue_001, &cmd, portMAX_DELAY)){
            switch (cmd.block_number)
            {
            case 1:
                display_object_001.block_1(cmd.text);
                break;

            case 2:
                display_object_001.block_2(cmd.text);
                break;

            case 3:
                display_object_001.block_3(cmd.text);
                break;

            case 4:
                display_object_001.block_4(cmd.text);
                break;

            case 5:
                display_object_001.block_5(cmd.text);
                break;
            
            default:
                break;
            }

            Serial.printf("Updated block %d: %s\n",cmd.block_number, cmd.text.c_str());
        }
    }
}

// just add random values to display
void data_task_001(void *parameter){
    TickType_t last_wake_time = xTaskGetTickCount();
    const TickType_t task_delay = pdMS_TO_TICKS(1000);

    uint32_t counter = 0;

    while(1){
        display_command_001 cmd;

        cmd.block_number = 1;
        cmd.text = String(s);
        xQueueSend(display_queue_001, &cmd, 0);

        // cmd.block_number = 2;
        // cmd.text = String(counter);
        // xQueueSend(display_queue_001, &cmd, 0);

        cmd.block_number = 3;
        cmd.text = String(random(360));
        xQueueSend(display_queue_001, &cmd, 0);

        cmd.block_number = 4;
        cmd.text = "block 4";
        xQueueSend(display_queue_001, &cmd, 0);

        cmd.block_number = 5;
        cmd.text = "End";
        xQueueSend(display_queue_001, &cmd, 0);

        counter++;
        vTaskDelayUntil(&last_wake_time, task_delay);
    }

}

bool connectToWiFi(){
    Serial.println("Connecting to WiFi: " + String(ssid));
    WiFi.begin(ssid, password);

    int attempts = 0;
    while(WiFi.status() != WL_CONNECTED && attempts < 20){
        delay(500);
        Serial.print(".");
        attempts++;
    }

    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nWiFi connected!");
        Serial.println("IP address: " + WiFi.localIP().toString());
        return true;
    } else {
        Serial.println("\nWiFi connection failed!");
        return false;
    }
}

void time_sync_task_001(void *parameter){
    TickType_t lastWakeTime = xTaskGetTickCount();
    const TickType_t ntpSyncInterval = pdMS_TO_TICKS(60000); // Sync every 1 minute
    const TickType_t timeDisplayInterval = pdMS_TO_TICKS(1000); // Update display every 1 second
    
    TickType_t lastNtpSync = 0;
    bool timeInitialized = false;

    while(1){
        // Sync with NTP every minute (but only if WiFi is connected)
        if (WiFi.status() == WL_CONNECTED) {
            if (xTaskGetTickCount() - lastNtpSync >= ntpSyncInterval || !timeInitialized) {
                if (timeClient.update()) {
                    currentHour = timeClient.getHours();
                    currentMinute = timeClient.getMinutes();
                    currentSecond = timeClient.getSeconds();
                    lastNtpSync = xTaskGetTickCount();
                    timeInitialized = true;
                    Serial.println("NTP Sync: " + timeClient.getFormattedTime());
                } else {
                    Serial.println("NTP sync failed!");
                }
            }
        } else {
            // Try to reconnect WiFi if disconnected
            connectToWiFi();
        }

        // Always increment time locally (every second)
        currentSecond++;
        if (currentSecond >= 60) {
            currentSecond = 0;
            currentMinute++;
            if (currentMinute >= 60) {
                currentMinute = 0;
                currentHour++;
                if (currentHour >= 24) {
                    currentHour = 0;
                }
            }
        }

        // Update display every second
        String timeString = String(currentHour) + ":" + 
                           (currentMinute < 10 ? "0" : "") + String(currentMinute) + ":" + 
                           (currentSecond < 10 ? "0" : "") + String(currentSecond);

        display_command_001 cmd;
        cmd.block_number = 2;
        cmd.text = timeString;
        xQueueSend(display_queue_001, &cmd, 0);

        vTaskDelayUntil(&lastWakeTime, timeDisplayInterval);
    }
}