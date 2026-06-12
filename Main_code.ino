#include <Servo.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define BUZZER 7
#define SS_PIN 10
#define RST_PIN 9

String UID = "35 3E CF 65";

byte lock = 0;   // 0 = locked, 1 = open

unsigned long unlockTime = 0;

Servo servo;

LiquidCrystal_I2C lcd(0x27,16,2);

MFRC522 rfid(SS_PIN,RST_PIN);


void setup() {

  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  servo.attach(3);

  servo.write(0);   // start locked

  SPI.begin();
  rfid.PCD_Init();

  pinMode(BUZZER,OUTPUT);

}



void loop() {


  // AUTO LOCK AFTER 1 MINUTE
  if(lock == 1 && millis() - unlockTime >= 60000)
  {

    servo.write(0);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Auto Locked");

    delay(1500);

    lcd.clear();

    lock = 0;

  }



  lcd.setCursor(4,0);
  lcd.print("Welcome!");

  lcd.setCursor(1,1);
  lcd.print("Tap Your Card");



  // just skip card part, don't exit forever
  if(!rfid.PICC_IsNewCardPresent())
  {
    return;
  }


  if(!rfid.PICC_ReadCardSerial())
  {
    return;
  }



  lcd.clear();
  lcd.print("Scanning......");


  String ID = "";


  for(byte i=0;i<rfid.uid.size;i++)
  {

    ID.concat(String(rfid.uid.uidByte[i] < 0x10 ? " 0":" "));

    ID.concat(String(rfid.uid.uidByte[i],HEX));

    delay(300);

  }


  ID.toUpperCase();



  if(ID.substring(1)==UID)
  {


    if(lock==0)
    {

      servo.write(90);

      lcd.clear();
      lcd.print("Door Open");


      unlockTime = millis();   // start timer here


      lock=1;

      delay(1500);

      lcd.clear();

    }


    else
    {

      servo.write(0);

      lcd.clear();
      lcd.print("Door Locked");


      lock=0;


      delay(1500);

      lcd.clear();

    }

  }



  else
  {

    lcd.clear();
    lcd.print("Wrong Card");


    digitalWrite(BUZZER,HIGH);

    delay(1000);

    digitalWrite(BUZZER,LOW);


    delay(500);

    lcd.clear();

  }


}
