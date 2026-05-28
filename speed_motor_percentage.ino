/*
Read motor speed with percentage

Wire connection
1. L298 & Motor
Motor + Motor Driver Module (L298N or similar)
Motor Driver Pin	Arduino Pin	Notes
IN1	8	Controls motor direction
IN2	9	Controls motor direction
ENA (PWM)	10	Controls motor speed (PWM)
GND	GND	Common ground
VCC	5V or External	Driver logic power
Motor A+	Motor wire 1	Connect to motor terminal
Motor A-	Motor wire 2	Connect to motor terminal

⚠️ Don't power the motor directly from Arduino 5V. Use a separate 
power source (e.g., 9V battery) connected to the motor driver's 
power input and share GND with Arduino.


2. OLED
SSD1306 OLED Display (I2C)
OLED Pin	Arduino Pin (Uno/Nano)	Description
VCC	5V	Power
GND	GND	Ground
SCL	A5	I2C Clock
SDA	A4	I2C Data
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int in1 = 8;
const int in2 = 9;
const int enA = 10;

const int objectStep = 4;
const int startX = 0;
const int endX = 120;
const int segmentDuration = 2000;

void setup() {
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(enA, OUTPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(10, 10);
  display.println("Motor + OLED Ready");
  display.display();
  delay(2000);

  randomSeed(analogRead(A0));
}

void loop() {
  int speed = random(50, 256);  // Random speed
  runWithSpeed(speed);
}

void runWithSpeed(int speed) {
  int steps = (endX - startX) / objectStep + 1;
  int delayPerStep = segmentDuration / steps;

  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  analogWrite(enA, speed);

  for (int x = startX; x <= endX; x += objectStep) {
    display.clearDisplay();

    // Draw the object
    display.fillRect(x, 30, 8, 8, SSD1306_WHITE);

    // Draw the speed bar background
    display.drawRect(10, 10, 100, 10, SSD1306_WHITE);

    // Calculate bar length based on speed (0-255 mapped to 0-100 pixels)
    int barLength = map(speed, 0, 255, 0, 100);

    // Draw the filled speed bar
    display.fillRect(10, 10, barLength, 10, SSD1306_WHITE);

    // Show speed percentage text
    display.setCursor(10, 25);
    display.setTextSize(1);
    display.print("Speed: ");
    display.print(map(speed, 0, 255, 0, 100));
    display.println("%");

    display.display();
    delay(delayPerStep);
  }

  // Stop motor after forward run
  analogWrite(enA, 0);
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);
}
