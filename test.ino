#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <ultrasonic.h>
#include <ESP32_Servo.h>

#define buzzer 18       // Buzzer pin
#define servoPin 13     // Servo signal pin

const int i2cAddress = 0x27;   // I2C address of LCD (may be 0x3F)
const int numRows = 2;
const int numCols = 16;

hd44780_I2Cexp lcd(i2cAddress, numRows, numCols);   // LCD object
ultrasonic myUltrasonic;                            // Ultrasonic sensor object
Servo servo;                                        // Servo motor object

int timer = 0;          // Elapsed seconds counter
int last_time;          // Last millis() recorded
int h, m, s;            // Hours, minutes, seconds

void setup() {
  Wire.begin();
  lcd.begin(numCols, numRows);
  lcd.backlight();
  delay(500);
  lcd.clear();

  last_time = millis();               // Record start time
  Serial.begin(115200);
  pinMode(buzzer, OUTPUT);            // Buzzer as output
  myUltrasonic.Init(16, 17);          // TRIG = 16, ECHO = 17
  servo.attach(servoPin);
  servo.write(0);                     // Start with gate closed
}

void loop() {
  // Update timer every 1.1 seconds (adjust as needed)
  if (millis() - last_time > 1100) {
    timer++;
    last_time = millis();
  }

  // Calculate hours, minutes, seconds
  s = timer % 60;
  m = (timer / 60) % 60;
  h = (timer / 3600) % 24;

  // Display timer on LCD
  lcd.setCursor(0, 0);
  lcd.print("Timer:");
  lcd.setCursor(6, 0);
  lcd.print(h / 10);
  lcd.print(h % 10);
  lcd.print(":");
  lcd.setCursor(9, 0);
  lcd.print(m / 10);
  lcd.print(m % 10);
  lcd.print(":");
  lcd.setCursor(12, 0);
  lcd.print(s / 10);
  lcd.print(s % 10);

  // Default feeding status
  lcd.setCursor(0, 1);
  lcd.print("Feeding:");
  lcd.setCursor(8, 1);
  lcd.print("off");

  // When timer reaches 5 seconds, start feeding cycle
  if (timer == 5) {
    timer = 0;                     // Reset timer for next cycle

    // Wait until pet is within 10 cm
    while (myUltrasonic.Ranging() > 10);

    // Update LCD to show feeding active
    lcd.setCursor(8, 1);
    lcd.print("on ");

    // Dispense food: servo sweeps 0° → 120° → 0°
    for (int angle = 0; angle <= 120; angle++) {
      servo.write(angle);
      delay(25);
    }
    delay(1000);
    for (int angle = 120; angle >= 0; angle--) {
      servo.write(angle);
      delay(25);
    }
    delay(1000);

    // Signal end of meal with buzzer
    tone(buzzer, 800);
    delay(1000);
    noTone(buzzer);
  }
}
