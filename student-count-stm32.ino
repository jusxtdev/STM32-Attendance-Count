#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define ENTRY_SENSOR PA0
#define EXIT_SENSOR PA1

// 0x27 is the lcd address
LiquidCrystal_I2C lcd(0x27, 16, 2);

int studentCount = 0;

bool entryPrevious = HIGH;
bool exitPrevious = HIGH;

unsigned long lastEntryTime = 0;
unsigned long lastExitTime = 0;

const unsigned long debounceTime = 500; // 500 ms

void setup() {
  // IR sensors
  pinMode(ENTRY_SENSOR, INPUT);
  pinMode(EXIT_SENSOR, INPUT);

  // I2C
  Wire.begin();

  // LCD
  lcd.init();
  lcd.backlight();

  // inital display
  lcd.setCursor(0, 0);
  lcd.print("SMART CLASSROOM");

  lcd.setCursor(0,1);
  lcd.print("STUDENTS: ");
  lcd.print(studentCount);
  delay(2000);
  updateDisplay();
}

void loop() {
  bool entryState = digitalRead(ENTRY_SENSOR);
  bool exitState = digitalRead(EXIT_SENSOR);

  // the entry sensor gives low when student enters/detected
  if (entryPrevious == HIGH && entryState == LOW){
    if (millis() - lastEntryTime > debounceTime){
      studentCount++;
      lastEntryTime = millis();
      updateDisplay();
    }
  }

  // the exit sensor gives low when student detected
  if (exitPrevious == HIGH && exitState == LOW){
    if (millis() - lastExitTime > debounceTime){
      if (studentCount > 0){
        studentCount--;
      }

      lastExitTime = millis();
      updateDisplay();
    }
  }

  // save previous sensor states
  entryPrevious = entryState;
  exitPrevious = exitState;

  delay(20);
}

void updateDisplay(){
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART CLASSROOM");
  lcd.setCursor(0, 1);
  lcd.print("STUDENTS: ");

  if (studentCount < 10)
    lcd.print("0");

  lcd.print(studentCount);
}
