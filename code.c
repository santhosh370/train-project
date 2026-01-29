#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
SoftwareSerial gsm(2, 3); // GSM RX,TX

#define trigPin 7
#define echoPin 6
#define relay1Pin 8
#define relay2Pin 9
#define buzzer 10
#define greenled 11
#define redled 12
#define yellowled 13

bool smsSent = false;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relay1Pin, OUTPUT);
  pinMode(relay2Pin, OUTPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(greenled, OUTPUT);
  pinMode(redled, OUTPUT);
  pinMode(yellowled, OUTPUT);

  Serial.begin(9600);
  gsm.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Distance:");
}

void sendSMS(String message) {
  gsm.println("AT+CMGF=1");  
  delay(500);
  gsm.println("AT+CMGS=\"+91XXXXXXXXXX\""); // <-- number change pannunga
  delay(500);
  gsm.print(message);
  delay(500);
  gsm.write(26); // CTRL+Z
  delay(2000);
}

void loop() {
  // Ultrasonic trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  int distance = duration / 58;

  lcd.setCursor(10, 0);
  lcd.print("    ");
  lcd.setCursor(10, 0);
  lcd.print(distance);
  lcd.print(" cm");

  Serial.print("Distance: ");
  Serial.println(distance);

  if (distance > 200) {
    digitalWrite(relay1Pin, HIGH);
    digitalWrite(relay2Pin, LOW);
    digitalWrite(greenled, HIGH);
    digitalWrite(yellowled, LOW);
    digitalWrite(redled, LOW);
    digitalWrite(buzzer, LOW);
    smsSent = false;  // reset flag

  } else if (distance >= 100) {
    digitalWrite(relay1Pin, LOW);
    digitalWrite(relay2Pin, HIGH);
    digitalWrite(greenled, LOW);
    digitalWrite(yellowled, HIGH);
    digitalWrite(redled, LOW);
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);
    smsSent = false;  // reset flag

  } else { // distance < 100 → STOP
    digitalWrite(relay1Pin, LOW);
    digitalWrite(relay2Pin, LOW);
    digitalWrite(greenled, LOW);
    digitalWrite(yellowled, LOW);
    digitalWrite(redled, HIGH);

    digitalWrite(buzzer, HIGH);
    delay(500);

    if (!smsSent) {
      sendSMS("Alert: Train has STOPPED. Motor fully stopped.");
      smsSent = true;  // avoid repeated SMS
    }
  }

  delay(1000);
}