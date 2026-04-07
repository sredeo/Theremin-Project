#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Pins
const int trigPin = 9;
const int echoPin = 10;
const int buzzerPin = 8;
const int buttonPin = 7;

// Scale Data
int majorScale[] = {262, 294, 330, 349, 392, 440, 494, 523}; // C4-C5
int minorScale[] = {262, 294, 311, 349, 392, 415, 466, 523}; // C-Minor
int pentatonic[] = {262, 294, 330, 392, 440, 523, 587, 659}; // C-Pentatonic

String scaleNames[] = {"C-Major", "C-Minor", "Pentatonic"};
int currentScale = 0; // 0=Major, 1=Minor, 2=Pentatonic


int buttonState;
int lastButtonState = HIGH;
unsigned long lastDebounceTime = 0;
unsigned long debounceDelay = 50;

// Smoothing
const int numReadings = 10;
int readings[numReadings];
int readIndex = 0;
long total = 0;

void setup() {
  lcd.begin(16, 2);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP); 
  
  updateDisplay("Scale Selected:", scaleNames[currentScale]);
  delay(1500);
}

void loop() {
  handleButton();
  
  // 1. Get Distance
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  int distance = duration * 0.034 / 2;

  // 2. Smoothing
  total = total - readings[readIndex];
  readings[readIndex] = distance;
  total = total + readings[readIndex];
  readIndex = (readIndex + 1) % numReadings;
  int smoothDist = total / numReadings;

  // 3. Play Logic
 if (smoothDist >= 5 && smoothDist <= 40) {
    int noteIndex = map(smoothDist, 5, 40, 0, 7);
    
    int freq = 0;
    if (currentScale == 0) freq = majorScale[noteIndex];
    else if (currentScale == 1) freq = minorScale[noteIndex];
    else freq = pentatonic[noteIndex];

    tone(buzzerPin, freq);

    lcd.setCursor(0, 0);
    lcd.print(scaleNames[currentScale]); 
    lcd.print("          "); 

    lcd.setCursor(0, 1);
    lcd.print("Dist: "); 
    lcd.print(smoothDist); 
    lcd.print("cm    "); 
  } else {
    noTone(buzzerPin);
    lcd.setCursor(0, 0);
    lcd.print("Out of Range    ");
    lcd.setCursor(0, 1);
    lcd.print("Ready...        "); 
  }
}

void handleButton() {
  int reading = digitalRead(buttonPin);
  if (reading != lastButtonState) {
    lastDebounceTime = millis();
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;
      if (buttonState == LOW) { 
        currentScale = (currentScale + 1) % 3; 
        updateDisplay("Changing Scale:", scaleNames[currentScale]);
        delay(500); 
      }
    }
  }
  lastButtonState = reading;
}

void updateDisplay(String line1, String line2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  lcd.setCursor(0, 1);
  lcd.print(line2);
}