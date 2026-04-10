#include <Wire.h>
#include <dht.h>

#define DHT_PIN 7

dht DHT;


byte tmp = 0;
byte hum = 0;

unsigned long lastRead = 0;

void setup() {
  Wire.begin(9);
  Wire.onRequest(sendData);
  Serial.begin(9600);
}

void loop() {
  if (millis() - lastRead > 1000) {
    lastRead = millis();

    int chk = DHT.read11(DHT_PIN);
    if (chk == DHTLIB_OK) {
      tmp = (byte) DHT.temperature;
      hum = (byte) DHT.humidity;
    Serial.print("Temperature : ");
    Serial.println(tmp);
    Serial.print("Humidity : ");
    Serial.println(hum);
    }
  }
}

void sendData() {
  Wire.write(tmp);
  Wire.write(hum);
}