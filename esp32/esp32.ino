#include <Arduino.h>
#include <WiFi.h>
#include <DHT.h>
#include <HTTPClient.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
float humidity = 0.0;
float temperature = 0.0;

void setup() 
{
    Serial.begin(115200);
    Serial.println("Hello, ESP32!");
    const char* ssid = "Souza";
    const char* password = "Souza2401";

    dht.begin();
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.println("Connecting to WiFi...");
    }

    Serial.println("Connected to WiFi");

}

void loop() 
{
    delay(1000);
    Serial.println("IP Address: " + WiFi.localIP().toString());

    delay(1000);
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    Serial.println("Temperature:" + String(temperature) + " Celsius");
    Serial.println("Humidity:" + String(humidity) + "%");

    
}