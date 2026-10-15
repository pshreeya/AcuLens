#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <ArduinoJson.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1 
#define i2c_Address 0x3c 

//using the SH1106 class 
Adafruit_SH1106G display = Adafruit_SH1106G(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

unsigned long tenMin = 600000;
unsigned long startTime = 0; 
bool isTimerRunning = false;

unsigned long lastBlinkTime = 0;

void drawEyesOpen() {
  display.clearDisplay();

  display.fillCircle(40, 32, 12, SH110X_WHITE); //left eye
  display.fillCircle(88, 32, 12, SH110X_WHITE); //right eye
  display.display(); 
}

void drawEyesClosed() {
  display.clearDisplay();
  
  display.fillRect(28, 30, 24, 4, SH110X_WHITE); //left eye closed
  display.fillRect(76, 30, 24, 4, SH110X_WHITE); //right eye closed
  display.display(); 
}

void bottlePlaced() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(5,0);
  display.setTextColor(SH110X_WHITE);
  display.println("Bottle placed!");
  display.display(); 
}

void drawCountdownTimer(unsigned long elapsed) {
  display.clearDisplay();

  //calculating the remaining time
  unsigned long timeLeft = tenMin - elapsed;
  int minutes = (timeLeft / 1000) / 60;
  int seconds = (timeLeft / 1000) % 60;
  
  display.setTextSize(3);
  display.setCursor(20,20);
  display.setTextColor(SH110X_WHITE);

  display.print(minutes);
  display.print(":");
  if (seconds < 10) {
    display.print("0");
  }
  display.print(seconds);

  display.display(); 
}

void drawTimeUp() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(5,0);
  display.setTextColor(SH110X_WHITE);

  display.setTextWrap(true); //automatically wraps characters to the next line
  display.setCursor(5,0);
  display.println("10 MINUTES UP! TIME FOR NEXT DROP!");
  display.display(); 
}

void setup() {

  pinMode(6, INPUT); //initializing the LDR sensor as input

  Serial.begin(115200); //serial monitor is set up
  

  delay(250); //giving some time for the OLED display to power up
  // Initialize the SH1106 screen
  if(!display.begin(i2c_Address, true)) { 
    Serial.println("SH1106 allocation failed");
    for(;;); 
  }
  
  display.clearDisplay();
  display.display(); 
}

void loop() {
  //checking time
  unsigned long ms = millis();

  int digitalValue = digitalRead(6);
  
  //LDR sensor detecting if eye drop bottle is placed or lifted
  if (digitalValue == HIGH && isTimerRunning == false) {
    bottlePlaced();
    delay(2000); //causes a system freeze for 2 sec
    startTime = millis();
    isTimerRunning = true;
  } 

  if (isTimerRunning == true) {
    unsigned long timeElapsed = millis() - startTime; //calculates time difference
  
    if (timeElapsed >= tenMin) {
      drawTimeUp();
      delay(5000);
      isTimerRunning = false;
    } else if (timeElapsed < tenMin) {
      drawCountdownTimer(timeElapsed);
    }
  } else {
    if (ms - lastBlinkTime > 4000) { //1sec after eyes closed
      lastBlinkTime = ms; //reset blink clock
    } else if (ms - lastBlinkTime > 3000) {
      drawEyesClosed(); //close eyes for 1 sec
    } else {
      drawEyesOpen();
    }
  }
}