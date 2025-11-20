#include <OneWire.h>
#include <DallasTemperature.h>

// Data wire is plugged into port 2 on the Arduino
#define ONE_WIRE_BUS 2

OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);

char Incoming_value = 0;

void setup() {
  Serial.begin(9600);
  Serial.println("Dallas Temperature Control Library - Async Demo");
  sensors.begin();
}

void loop() {
  // Handle incoming serial data
  if (Serial.available() > 0) {
    Incoming_value = Serial.read();
    Serial.print("Received: ");
    Serial.println(Incoming_value);
  }

  // Blocking temperature request
  Serial.println("Before blocking requestTemperatures");
  unsigned long start = millis();
  sensors.requestTemperatures();
  unsigned long stop = millis();
  Serial.println("After blocking requestTemperatures");
  Serial.print("Time used: ");
  Serial.println(stop - start);
  Serial.print("Temperature: ");
  Serial.println(sensors.getTempCByIndex(0));

  // Non-blocking temperature request
  Serial.println("Before NON-blocking/async requestTemperatures");
  start = millis();
  sensors.setWaitForConversion(false);
  sensors.requestTemperatures();
  sensors.setWaitForConversion(true);
  stop = millis();
  Serial.println("After NON-blocking/async requestTemperatures");
  Serial.print("Time used: ");
  Serial.println(stop - start);

  // Delay based on resolution
  int resolution = 9;
  delay(750 / (1 << (12 - resolution)));

  Serial.print("Temperature: ");
  Serial.println(sensors.getTempCByIndex(0));

  delay(500);
}