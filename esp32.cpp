#include <Arduino.h>
#include <WiFi.h>

void setup() 
{
    Serial.begin(115200);
    Serial.println("Hello, ESP32!");
    const char* ssid = "Souza";
    const char* password = "Souza2401";

    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }

    Serial.println("Connected to WiFi");
}

void loop() 
{
    Serial.println("IP Address: " + WiFi.localIP().toString());
    delay(1000);
}