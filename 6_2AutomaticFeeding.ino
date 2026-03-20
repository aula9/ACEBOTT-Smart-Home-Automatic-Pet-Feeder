#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <ultrasonic.h>
#include<ESP32_Servo.h>

#define buzzer 18 // Declare the buzzer pin
#define servoPin 13 // Declare the servo pin
#define trig 16//Declare echo pin of the ultrasonic
#define echo 17//Declare echo pin of the ultrasonic

const int i2cAddress = 0x27; // Declare the I2C address of the LCD display
const int numRows = 2;  // Number of rows in the LCD display
const int numCols = 16;  // Number of columns in the LCD display
// Create an LCD display object:
hd44780_I2Cexp lcd(i2cAddress, numRows, numCols); 
ultrasonic myUltrasonic; // Create an ultrasonic object
Servo servo; // Create a servo object

int timer = 0; // Define a variable to represent the timer
int last_time; // Record the total running time of the program up to this point
int h, m, s; // Define variables to represent hours, minutes, and seconds
void setup(){
  Wire.begin();
  lcd.begin(numCols, numRows); // Initialize the LCD display
  lcd.backlight(); // Turn on the backlight of the display
  delay(500);
  lcd.clear(); // Clear the display
  last_time = millis(); // Record the total running time of the program up to this point
  Serial.begin(115200);
  pinMode(buzzer,OUTPUT); // Set the buzzer to output mode
  myUltrasonic.Init(trig,echo); // Initialize the ultrasonic sensor
  servo.attach(servoPin); // Initialize the servo
  servo.write(0); // Initialize the position of the servo
}
void loop() {
  
  if(millis()-last_time>1100){ // Check if 1 second has passed
    timer++; // Increment the timer by 1
    last_time = millis(); // Update the total running time of the program
  }
  Serial.println(timer);
  s = timer%60; // Calculate the seconds to display
  m = (timer/60)%60; // Calculate the minutes to display
  h = (timer/3600)%24; // Calculate the hours to display
  lcd.setCursor(0, 0); // Display the timer on the LCD display
  lcd.print("Timer:");
  lcd.setCursor(6, 0);
  lcd.print(h/10);
  lcd.print(h%10);
  lcd.print(":");
  lcd.setCursor(9, 0);
  lcd.print(m/10);
  lcd.print(m%10);
  lcd.print(":"); 
  lcd.setCursor(12, 0);
  lcd.print(s/10);
  lcd.print(s%10);
  lcd.setCursor(0, 1);
  lcd.print("Feeding:");
  lcd.setCursor(8, 1);
  lcd.print("off");
  if(timer==5){ // Check if 5 seconds have passed
    servo.detach();//disconnect servo
    tone(buzzer,800); // Activate the buzzer
    delay(1000); // Delay for 1 second
    noTone(buzzer); // Turn off the buzzer
    timer = 0; // Reset the timer
    // Wait for the pet to approach:
    while(myUltrasonic.Ranging()>10);
    lcd.setCursor(8, 1);
    lcd.print("on ");
    servo.attach(servoPin); // Start feeding
    for(int angle = 0;angle<=90;angle++){
      servo.write(angle);
      delay(25);
    }
    delay(1000);
    for(int angle = 90;angle>=0;angle--){
      servo.write(angle);
      delay(25);
    }
    delay(1000);
  }
}
