#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>

SoftwareSerial gsm(7, 8);  // RX, TX
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int flamePin = 2;
const int buzzerPin = 3;
const char phoneNumber1[] = "+8801619900311";   // Main call number

bool fireHandled = false;
bool gsmReady = false;

// --------------------
// CLEAR GSM BUFFER
// --------------------
void clearGSM() {
  while (gsm.available()) gsm.read();
}

// --------------------
// READ GSM RESPONSE
// --------------------
String readGSM(unsigned long timeout) {
  String s = "";
  unsigned long t = millis();
  while (millis() - t < timeout) {
    if (gsm.available()) {
      s += (char)gsm.read();
    }
  }
  return s;
}

// --------------------
void setup() {
  pinMode(flamePin, INPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
  gsm.begin(9600);

  lcd.begin(16, 2);
  lcd.backlight();

  // INITIALIZING
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Initializing...");
  delay(2000);

  // GSM CHECK ONCE
  lcd.clear();
  lcd.print("Checking GSM...");
  delay(1500);

  gsm.println("AT");
  delay(2000);

  String res = readGSM(3000);

  lcd.clear();
  if (res.indexOf("OK") != -1) {
    lcd.print("GSM READY");
    gsmReady = true;
  } else {
    lcd.print("Network Problem");
    gsmReady = false;
  }
  delay(2500);

  // READY
  lcd.clear();
  lcd.print("System Ready");
  lcd.setCursor(0,1);
  lcd.print("Monitoring...");
}

// --------------------
void loop() {
  int flameState = digitalRead(flamePin);

  if (flameState == HIGH) {
    fireHandled = false;
    lcd.setCursor(0,0);
    lcd.print("System Ready   ");
    lcd.setCursor(0,1);
    lcd.print("Monitoring...  ");
    return;
  }

  // FIRE DETECTED
  if (!fireHandled) {
    fireHandled = true;

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("FIRE DETECTED");

    // --------------------------
    // MAKE CALL IF GSM READY
    // --------------------------
    if (gsmReady) {
      lcd.setCursor(0,1);
      lcd.print("Calling...");
      gsm.print("ATD");
      gsm.print(phoneNumber1);
      gsm.println(";");

      delay(8000);  // Wait for call

      gsm.println("ATH");  // Cut call
      delay(1500);

      lcd.clear();
      lcd.print("Call Ended");
      lcd.setCursor(0,1);
      lcd.print("Monitoring...");
    }

    // --------------------------
    // Buzzer 15 times 1s on/off
    // --------------------------
    for (int i = 0; i < 15; i++) {
      digitalWrite(buzzerPin, HIGH);
      delay(1000);
      digitalWrite(buzzerPin, LOW);
      delay(1000);
    }
  }
}