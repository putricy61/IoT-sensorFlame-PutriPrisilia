#include <Wire.h>
#include <LiquidCrystal_I2C.h>


LiquidCrystal_I2C lcd(0x27, 16, 2);


const int flamePin = 2;
const int mq2Pin = 3;


const int buzzerPin = 8;
const int redLedPin = 9;
const int greenLedPin = 10;


void setup() {
  pinMode(flamePin, INPUT);
  pinMode(mq2Pin, INPUT);


  pinMode(buzzerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);


  Serial.begin(9600);


  lcd.init();
  lcd.backlight();


  lcd.setCursor(0, 0);
  lcd.print("Sistem Fire");
  lcd.setCursor(0, 1);
  lcd.print("Detection");
  delay(2000);
  lcd.clear();
}


void loop() {
  int flameStatus = digitalRead(flamePin);
  int smokeStatus = digitalRead(mq2Pin);


  Serial.print("Flame=");
  Serial.print(flameStatus);
  Serial.print(" MQ2=");
  Serial.println(smokeStatus);


  bool flameDetected = (flameStatus == LOW);
  bool smokeDetected = (smokeStatus == HIGH);


  if (flameDetected || smokeDetected) {


    // Kondisi Bahaya
    digitalWrite(buzzerPin, HIGH);
    digitalWrite(redLedPin, HIGH);
    digitalWrite(greenLedPin, LOW);


    lcd.setCursor(0, 0);
    lcd.print("!! BAHAYA !!   ");


    lcd.setCursor(0, 1);


    if (flameDetected && smokeDetected) {
      lcd.print("API & ASAP    ");
    }
    else if (flameDetected) {
      lcd.print("API TERDETEKSI");
    }
    else {
      lcd.print("ASAP TERDETEKSI");
    }


  } else {


    // Kondisi Aman
    digitalWrite(buzzerPin, LOW);
    digitalWrite(redLedPin, LOW);
    digitalWrite(greenLedPin, HIGH);


    lcd.setCursor(0, 0);
    lcd.print("Status:       ");


    lcd.setCursor(0, 1);
    lcd.print("AMAN          ");
  }


  delay(500);
}
or