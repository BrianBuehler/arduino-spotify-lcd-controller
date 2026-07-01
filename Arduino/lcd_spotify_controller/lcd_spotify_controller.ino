/*
  LCD Spotify Controller
  Reads button or rotary encoder inputs from an Arduino,
  sends serial commands to a Python script,
  and displays Spotify track metadata on a 16x2 LCD.
*/

#include <LiquidCrystal.h>
int button1 = 2;
int button2 = 3;
int button3 = 4;

int screen = 0;

bool lastButton1 = HIGH;
bool lastButton2 = HIGH;
bool lastButton3 = HIGH;

unsigned long lastPress1 = 0;
unsigned long lastPress2 = 0;
unsigned long lastPress3 = 0;

const int debounceDelay = 200;
const int rotaryButtonDebounce = 300;

const int PinCLK = A0;
const int PinDT  = A1;
const int PinSW  = A2;

int lastCLK = HIGH;

bool lastButton = HIGH;
unsigned long lastButtonPress = 0;
unsigned long lastEncoderTurn = 0;
const int encoderDelay = 120;

bool showingVolume = false;
unsigned long volumeDisplayStart = 0;
const int volumeDisplayTime = 2000;

String lastSong = "";
String lastArtist = "";

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

void clearLine(int row){
  lcd.setCursor(0, row);
  lcd.print("                ");


}

void showSong(){
  clearLine(0);
  clearLine(1);

  lcd.setCursor(0, 0);
  lcd.print(lastSong.substring(0,16));

  lcd.setCursor(0, 1);
  lcd.print(lastArtist.substring(0,16));

}

void showVolume(String volume) {
  clearLine(0);
  clearLine(1);

  lcd.setCursor(0,0);
  lcd.print("Volume:");

  lcd.setCursor(0, 1);
  lcd.print(volume + "%");

  showingVolume = true;
  volumeDisplayStart = millis();

}
void setup() {
  //set up the LCD's number of columns and rows
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  pinMode(button3, INPUT_PULLUP);
  pinMode(PinCLK, INPUT_PULLUP);
  pinMode(PinDT, INPUT_PULLUP);
  pinMode(PinSW, INPUT_PULLUP);

  lcd.begin(16, 2);
  Serial.begin(9600);

  // print a message
  lcd.print("Welcome, Brian!");


}

void loop() {
  
  //prints the number of seconds since reset
  bool currentButton1 = digitalRead(button1); 
  if(lastButton1 == HIGH && currentButton1 == LOW){
    if(millis() - lastPress1 > debounceDelay){ //debounce time
      Serial.println("PREVIOUS");
      lastPress1 = millis(); //sets the press time to current milliseconds time
    }
    
  }
  lastButton1 = currentButton1; //cancels any repeated button signals

  bool currentButton2 = digitalRead(button2); 
  if(lastButton2 == HIGH && currentButton2 == LOW){
    if(millis() - lastPress2 > debounceDelay){ //debounce time
      Serial.println("PLAYPAUSE");
      lastPress2 = millis(); //sets the press time to current milliseconds time
    }
    
  }
  lastButton2 = currentButton2; //cancels any repeated button signals
  
  bool currentButton3 = digitalRead(button3); 
  if(lastButton3 == HIGH && currentButton3 == LOW){
    if(millis() - lastPress3 > debounceDelay){ //debounce time
      Serial.println("NEXT");
      lastPress3 = millis(); //sets the press time to current milliseconds time
    }
    
    
  }
  lastButton3 = currentButton3; //cancels any repeated button signals
  if(Serial.available() > 0) { //reads the song data sent by python script
    String message = Serial.readStringUntil('\n');
    message.trim();
    lcd.setCursor(0, 0);
    lcd.print("                ");
    lcd.setCursor(0, 0);
    lcd.print("RX:");
    lcd.print(message.substring(0, 13));



    if (message.startsWith("SONG|")) {
      int firstBar = message.indexOf('|');
      int secondBar = message.indexOf('|', firstBar + 1);

      if (secondBar != -1) {
        lastSong = message.substring(firstBar + 1, secondBar);
        lastArtist = message.substring(secondBar + 1);

        if (!showingVolume) {
          showSong();
        }

      }

      
    }
    else if (message.startsWith("VOLUME|")){
      String volume = message.substring(7);
      showVolume(volume);
    }

    
    


  }
  if (showingVolume && millis() - volumeDisplayStart > volumeDisplayTime) {
    showingVolume = false;
    showSong();
  }

  // ----- Rotary turning -----
  int currentCLK = digitalRead(PinCLK);

  // Detect one "click" of rotation
  if (lastCLK == HIGH && currentCLK == LOW) {
    if (millis() - lastEncoderTurn > encoderDelay){
      int dtState = digitalRead(PinDT);
    if (dtState == HIGH) {
      Serial.println("VOLUME_DOWN");
    } else {
      Serial.println("VOLUME_UP");
    }

    lastEncoderTurn = millis();
    }
    
  }

  lastCLK = currentCLK;

  // ----- Rotary button press -----
  bool currentButton = digitalRead(PinSW);

  if (lastButton == HIGH && currentButton == LOW) {
    if (millis() - lastButtonPress > rotaryButtonDebounce) {
      Serial.println("MUTEUNMUTE");
      lastButtonPress = millis();
      
    }
    
  }
  


  lastButton = currentButton;
}
  