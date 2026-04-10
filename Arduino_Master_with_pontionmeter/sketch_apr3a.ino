#include <Wire.h>

int potPin = A0;
int potValue = 0;
byte ledValue = 0;

void setup() {
  pinMode(potPin, INPUT);
  Wire.begin();      // Start I2C as master
  Serial.begin(115200);
}

void readHDT(){
  Wire.requestFrom(9, 2);

  if(Wire.available() >= 2){
    byte tmp = Wire.read();
    byte hum = Wire.read();
    Serial.print("Temperature : ");
    Serial.println(tmp);
    Serial.print("Humidity : ");
    Serial.println(hum);
  }
}

void loop() {
  potValue = analogRead(potPin);           // Read potentiometer (0-1023)
  ledValue = map(potValue, 0, 1023, 0, 255); // Convert to 8-bit

  Wire.beginTransmission(8); // Slave address
  Wire.write(ledValue);      // Send 8-bit value
  Wire.endTransmission();

  Serial.println(ledValue);
  delay(50);  // Small delay to avoid flooding

  readHDT();
  delay(1000);
}