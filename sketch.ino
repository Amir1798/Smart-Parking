#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27,16,2);
Servo gate;

// capteurs
int trig1 = 2;
int echo1 = 3;

int trig2 = 4;
int echo2 = 5;

int trig3 = 6;
int echo3 = 7;

// LEDs
int green1 = 8;
int red1 = 9;

int green2 = 10;
int red2 = 11;

int green3 = 12;
int red3 = 13;

long duration;
int distance;

// fonction lecture capteur
int readSensor(int trig, int echo){
  digitalWrite(trig, LOW);
  delayMicroseconds(2);

  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);

  duration = pulseIn(echo, HIGH);
  distance = duration * 0.034 / 2;

  return distance;
}

void setup(){

  lcd.init();
  lcd.backlight();

  gate.attach(A0);

  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);

  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  pinMode(trig3, OUTPUT);
  pinMode(echo3, INPUT);

  pinMode(green1, OUTPUT);
  pinMode(red1, OUTPUT);

  pinMode(green2, OUTPUT);
  pinMode(red2, OUTPUT);

  pinMode(green3, OUTPUT);
  pinMode(red3, OUTPUT);
}

void loop(){

  int cars = 0;

  int d1 = readSensor(trig1, echo1);
  int d2 = readSensor(trig2, echo2);
  int d3 = readSensor(trig3, echo3);

  // place 1
  if(d1 < 10){
    digitalWrite(red1, HIGH);
    digitalWrite(green1, LOW);
    cars++;
  } else {
    digitalWrite(red1, LOW);
    digitalWrite(green1, HIGH);
  }

  // place 2
  if(d2 < 10){
    digitalWrite(red2, HIGH);
    digitalWrite(green2, LOW);
    cars++;
  } else {
    digitalWrite(red2, LOW);
    digitalWrite(green2, HIGH);
  }

  // place 3
  if(d3 < 10){
    digitalWrite(red3, HIGH);
    digitalWrite(green3, LOW);
    cars++;
  } else {
    digitalWrite(red3, LOW);
    digitalWrite(green3, HIGH);
  }

  int freePlaces = 3 - cars;

  lcd.clear();

 
  if(freePlaces == 0){
    gate.write(0); // fermée

    lcd.setCursor(0,0);
    lcd.print("PARKING FULL");

    lcd.setCursor(0,1);
    lcd.print("0 PLACE FREE");
  }
  else{
    gate.write(90); // ouverte

    lcd.setCursor(0,0);
    lcd.print("P1:");
    if(d1 < 10) lcd.print("Busy ");
    else lcd.print("Free ");

    lcd.print("P2:");
    if(d2 < 10) lcd.print("Busy");
    else lcd.print("Free");

    lcd.setCursor(0,1);
    lcd.print("P3:");
    if(d3 < 10) lcd.print("Busy");
    else lcd.print("Free");
  }

  delay(1000);
}