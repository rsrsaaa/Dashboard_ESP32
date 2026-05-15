#include <Arduino.h>
#include <WiFi.h>
#include <DHT.h>
#include <HTTPClient.h>

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);
float humidity = 0.0;
float temperature = 0.0;

void httpPost(String url, String data) 
{
    HTTPClient http;
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    int httpResponseCode = http.POST(data);
    if (httpResponseCode > 0) {
        String response = http.getString();
        Serial.println("HTTP Response code: " + String(httpResponseCode));
        Serial.println("Response: " + response);
    } else {
        Serial.println("Error on sending POST: " + String(httpResponseCode));
    }
    http.end();
}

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
    delay(15000);
    Serial.println("IP Address: " + WiFi.localIP().toString());

    delay(15000);
    temperature = dht.readTemperature();
    humidity = dht.readHumidity();

    Serial.println("Temperature:" + String(temperature) + " Celsius");
    Serial.println("Humidity:" + String(humidity) + "%");

    String jsonData = "{\"temperature\":" + String(temperature) + ",\"humidity\":" + String(humidity) + "}";
    httpPost("http://yourserver.com/api/data", jsonData);

}