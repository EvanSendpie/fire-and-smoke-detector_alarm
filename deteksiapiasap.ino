#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2); 
const int pinMQ2 = A0;
const int pinApi = 2;
const int pinBuzzer = 9;
int dataAsap = 0;
volatile int dataApi = HIGH; 
int batasAsap = 400; 

void cekStatusApi() {
  dataApi = digitalRead(pinApi);
}

void setup() {
  Serial.begin(9600);

  pinMode(pinMQ2, INPUT);
  pinMode(pinApi, INPUT_PULLUP); -
  pinMode(pinBuzzer, OUTPUT);

  lcd.init(); 
  lcd.backlight();
  attachInterrupt(digitalPinToInterrupt(pinApi), cekStatusApi, CHANGE);

  lcd.setCursor(0, 0);
  lcd.print("BOOTING UP");
  
  for(int i = 5; i > 0; i--) {
    lcd.setCursor(0, 1);
    lcd.print("Tunggu... ");
    lcd.print(i);
    lcd.print(" dtk  ");
    delay(1000);
  }
  
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System is ready");
  delay(1000);
  lcd.clear();
}

void loop() {
  dataAsap = analogRead(pinMQ2); 
  
  Serial.print("Asap: ");
  Serial.print(dataAsap);
  Serial.print(" | Api: ");
  Serial.println(dataApi);
  
  lcd.setCursor(0, 0);

  if (dataApi == LOW) { 
    lcd.print("AWAS ADA API!");
    lcd.setCursor(0, 1);
    lcd.print("EVAKUASI!");
    
    digitalWrite(pinBuzzer, HIGH); 
    delay(100); 
    delay(1000);
  } 
  else if (dataAsap > batasAsap) {
    lcd.print("ASAP TERDETEKSI!");
    lcd.setCursor(0, 1);
    lcd.print("Level: ");
    lcd.print(dataAsap);
    lcd.print(" ppm   ");

    for (int i = 0; i <= 200; i += 50) {
      analogWrite(pinBuzzer, i);
      delay(100);
    }
    analogWrite(pinBuzzer, 0);
  } 
  else {
    lcd.print("Kondisi: AMAN   ");
    lcd.setCursor(0, 1);
    lcd.print("Asap: ");
    lcd.print(dataAsap);
    lcd.print("       "); 
    digitalWrite(pinBuzzer, LOW);
    delay(100); 
  }
}