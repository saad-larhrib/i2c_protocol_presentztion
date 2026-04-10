#include <Wire.h>

const int ledPin = 18;      // LED pin
volatile int pwmValue = 0;  // Store received PWM value

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);

  Wire.begin(8);             // I2C slave address
  Wire.onReceive(receiveEvent);
}

void loop() {
  analogWrite(ledPin, pwmValue); // Write PWM value (0-255 for analogWrite)
  delay(10);
}

// I2C receive event
void receiveEvent(int bytesReceived) {
  if (Wire.available()) {
    byte data = Wire.read();        // Read 8-bit from master
    pwmValue = data;                // Just use 0-255 directly
    Serial.println(pwmValue);
  }
}