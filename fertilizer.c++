#include <WiFi.h>
#include <HTTPClient.h>
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

const char* server = "http://api.thingspeak.com/update";
const String apiKey = "YOUR_THINGSPEAK_WRITE_API_KEY";


const int soilSensorPin = 34; 
const int pumpPin = 26;       
const int threshold = 500;

void setup() {
  Serial.begin(115200);
  pinMode(pumpPin, OUTPUT);
  digitalWrite(pumpPin, LOW);

   WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
}

void loop() {
  int soilValue = analogRead(soilSensorPin);
  Serial.print("Soil Sensor Value: ");
  Serial.println(soilValue);

    if (soilValue < threshold) {
    Serial.println("Soil low! Activating fertilizer pump...");
    digitalWrite(pumpPin, HIGH);
    delay(5000); // Spray for 5 seconds
    digitalWrite(pumpPin, LOW);
    Serial.println("Fertilizer sprayed.");
  } else {
    Serial.println("Soil sufficient. No action needed.");
  }

    if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String(server) + "?api_key=" + apiKey + "&field1=" + soilValue;
    http.begin(url);
    int httpResponse = http.GET();
    if (httpResponse > 0) {
      Serial.println("Data sent to ThingSpeak successfully.");
    } else {
      Serial.println("Error sending data to ThingSpeak.");
    }
    http.end();
  }

  delay(10000); 
}