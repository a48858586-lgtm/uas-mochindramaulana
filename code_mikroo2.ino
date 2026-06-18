#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

// Inisialisasi Objek
LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

// Pin Definitions
const int trigPin = 5;
const int echoPin = 18;
const int buzzer = 19;
const int btnMenu = 13;
const int btnUp = 12;
const int btnDown = 14;

// Variabel Data
int alarmH = 06, alarmM = 00;
bool isAlarmOn = true;
bool isRinging = false;
int menuIdx = 0; // 0: Jam, 1: Menit, 2: Status

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzer, OUTPUT);
  pinMode(btnMenu, INPUT_PULLUP);
  pinMode(btnUp, INPUT_PULLUP);
  pinMode(btnDown, INPUT_PULLUP);

  lcd.init();
  lcd.backlight();
  rtc.begin();

  if (rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
}

void loop() {
  DateTime now = rtc.now();
  
  // Deteksi Alarm
  if (isAlarmOn && !isRinging && now.hour() == alarmH && now.minute() == alarmM && now.second() < 5) {
    isRinging = true;
  }

  // Jika Alarm Berbunyi
  if (isRinging) {
    tone(buzzer, 1000);
    lcd.clear();
    lcd.print("!! BANGUN !!");
    lcd.setCursor(0,1);
    lcd.print("Gerakkan Tangan!");
    
    if (getDistance() < 15) { // Jarak < 15cm dianggap gerakan
      isRinging = false;
      noTone(buzzer);
      delay(1000);
    }
  } else {
    noTone(buzzer);
    updateDisplay(now);
    checkButtons();
  }
}

// Fungsi Sensor Ultrasonik
int getDistance() {
  digitalWrite(trigPin, LOW); delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  return pulseIn(echoPin, HIGH) * 0.034 / 2;
}

// Fungsi Navigasi Menu
void checkButtons() {
  if (digitalRead(btnMenu) == LOW) {
    menuIdx = (menuIdx + 1) % 3;
    delay(300);
  }
  
  if (digitalRead(btnUp) == LOW) {
    if (menuIdx == 0) alarmH = (alarmH + 1) % 24;
    else if (menuIdx == 1) alarmM = (alarmM + 1) % 60;
    else isAlarmOn = !isAlarmOn;
    delay(200);
  }
  
  if (digitalRead(btnDown) == LOW) {
    if (menuIdx == 0) alarmH = (alarmH == 0) ? 23 : alarmH - 1;
    else if (menuIdx == 1) alarmM = (alarmM == 0) ? 59 : alarmM - 1;
    else isAlarmOn = !isAlarmOn;
    delay(200);
  }
}

void updateDisplay(DateTime now) {
  lcd.setCursor(0,0);
  lcd.print("Jam: ");
  lcd.print(now.hour()); lcd.print(":"); lcd.print(now.minute());
  
  lcd.setCursor(0,1);
  if (menuIdx == 0) lcd.print("Set Jam: ");
  else if (menuIdx == 1) lcd.print("Set Menit: ");
  else lcd.print("Alarm: ");
  
  if (menuIdx < 2) lcd.print(menuIdx == 0 ? alarmH : alarmM);
  else lcd.print(isAlarmOn ? "ON " : "OFF");
}