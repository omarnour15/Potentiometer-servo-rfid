#include <Servo.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10
#define RST_PIN 5

MFRC522 rfid(SS_PIN, RST_PIN);
Servo servo;

const int servo_pin = 3;
const int green_light_pin = 8;
const int red_light_pin = 7;

byte authorizedUID[4] = {0xBC, 0xE0, 0x4B, 0x06};

void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  pinMode(green_light_pin, OUTPUT);
  pinMode(red_light_pin, OUTPUT);
  servo.attach(servo_pin);
  servo.write(0);

  // Check firmware version to verify SPI communication
  byte v = rfid.PCD_ReadRegister(rfid.VersionReg);
  Serial.print("Firmware Version: 0x");
  Serial.print(v, HEX);
  if (v == 0x00 || v == 0xFF) {
    Serial.println(" (WARNING: Communication failure! Check your wiring.)");
  } else {
    Serial.println(" (Success!)");
  }

  Serial.println("Tap RFID tag on reader");
}

bool authorised = false;

void loop() {
  // put your main code here, to run repeatedly:
  int authroised_count = 0;
  int analogValue = analogRead(A0);
  int potentiometerValue = map(analogValue, 0, 1023, 0, 180);
  if (rfid.PICC_IsNewCardPresent()) {
    if (rfid.PICC_ReadCardSerial()) {
      MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
      Serial.print("RFID tag type: ");
      Serial.println(rfid.PICC_GetTypeName(piccType));

      // printing the NUID in serial monitor in the hex format
      Serial.print("UID: ");
      for (int i = 0; i < rfid.uid.size; i++) {
        Serial.print(rfid.uid.uidByte[i] < 0x10 ? " 0" : " ");
        Serial.print(rfid.uid.uidByte[i], HEX);
      }
      Serial.println();
      for (int i = 0; i < rfid.uid.size; i++) {
        if (rfid.uid.uidByte[i] == authorizedUID[i]) {authroised_count++;}
      }
      if (authroised_count == rfid.uid.size) {
        Serial.println("Tag authorised");
        digitalWrite(green_light_pin, HIGH);
        digitalWrite(red_light_pin, LOW);
        authorised = true;
      }
      else {
        Serial.println("Tag unathorized");
        digitalWrite(green_light_pin, LOW);
        digitalWrite(red_light_pin, HIGH);
        authorised = false;
      }
      
      

      rfid.PICC_HaltA();
      rfid.PCD_StopCrypto1();
    }
  }
  if (authorised) {
        servo.write(potentiometerValue);
  }
}
