
#include <LiquidCrystal.h>

// Ultrasonic sensor
const int trigPin = 9;
const int echoPin = 10;

// Status LEDs
const int greenLED = 6;
const int yellowLED = 5;
const int redLED = 4;

// LCD pins: RS, E, D4, D5, D6, D7
LiquidCrystal lcd(12, 11, 7, 8, 2, 3);

unsigned long duration;
float distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  pinMode(greenLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(redLED, OUTPUT);

  lcd.begin(16, 2);
  Serial.begin(9600);

  lcd.setCursor(0, 0);
  lcd.print("Obstacle Sensor");

  lcd.setCursor(0, 1);
  lcd.print("Starting...");

  delay(2000);
  lcd.clear();
}

void loop() {
  // Send ultrasonic signal
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Receive echo with a timeout
  duration = pulseIn(echoPin, HIGH, 30000);

  // Check for missing sensor readings
  if (duration == 0) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("NO SIGNAL       ");
    lcd.setCursor(0, 1);
    lcd.print("Check sensor    ");

    Serial.println("No echo received");

    delay(200);
    return;
  }

  // Calculate distance in centimeters
  distance = duration * 0.0343 / 2.0;

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  // Green: clear, more than 30 cm
  if (distance > 30) {
    digitalWrite(greenLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("STATUS: CLEAR   ");
  }

  // Yellow: caution, between 15 and 30 cm
  else if (distance > 15) {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(redLED, LOW);

    lcd.setCursor(0, 0);
    lcd.print("STATUS: CAUTION ");
  }

  // Red: stop, 15 cm or less
  else {
    digitalWrite(greenLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(redLED, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("WARNING: STOP!  ");
  }

  // Display measured distance
  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print("Dist: ");
  lcd.print(distance, 1);
  lcd.print(" cm");

  delay(200);
}

