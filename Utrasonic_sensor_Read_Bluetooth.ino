#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define echoPin 9
#define trigPin 10
#define OLED_RESET 4

Adafruit_SSD1306 display(OLED_RESET);

char Incoming_value = 0;
float duration;
float distance_cm;

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
}

void loop() {
  // Read serial input and print it
  if (Serial.available() > 0) {
    Incoming_value = Serial.read();
    Serial.print("Received: ");
    Serial.println(Incoming_value);
  }

  // Measure distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance_cm = duration * 0.034 / 2;

  // Display on OLED
  display.setCursor(30, 0);
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.println("Distance (cm)");

  display.setCursor(30, 10);
  display.setTextSize(2);
  display.setTextColor(WHITE);
  display.println(distance_cm, 1);

  display.display();
  display.clearDisplay();

  // Print to Serial Monitor
  Serial.print("Distance: ");
  Serial.print(distance_cm);
  Serial.println(" cm");

  delay(1000);
}