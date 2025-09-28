#include <Adafruit_NeoPixel.h>
#include <DFRobotDFPlayerMini.h>
#include <Keypad.h>
#include <Servo.h>
#include <SoftwareSerial.h>

#define PIN 6
#define NUMPIXELS 150
#define FORCE_SENSOR_PIN  A0
#define FORCE_SENSOR_PIN2 A1
#define FORCE_SENSOR_PIN3 A2
#define FORCE_SENSOR_PIN4 A3
#define FORCE_SENSOR_PIN5 A4
#define FORCE_SENSOR_PIN6 A5
#define FORCE_SENSOR_PIN7 A6
#define FORCE_SENSOR_PIN8 A7
#define servorotation 180

DFRobotDFPlayerMini myDFPlayer;
Servo myservo;
Adafruit_NeoPixel pixels = Adafruit_NeoPixel(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

bool isPlaying = false;  // Merkt sich, ob der Sound läuft

const byte ROWS = 4;     // Reihen für Keypad
const byte COLS = 4;     // Spalten für Keypad

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {38, 39, 40, 41};  // Reihen
byte colPins[COLS] = {42, 43, 44, 45};  // Spalten

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String inputCode = "";           // Variable für Keypad input
const String password = "1234";  // PW für Keypad

void setup() {
  Serial.begin(9600);
  Serial1.begin(9600);
  pixels.begin();
  pixels.setPixelColor(1, pixels.Color(0, 150, 0));
  pixels.show();
  myDFPlayer.begin(Serial1);
  myDFPlayer.volume(20);
  myservo.attach(8);
}

void loop() {
  int analogReading  = analogRead(FORCE_SENSOR_PIN);    // Force Sensor 1
  int analogReading2 = analogRead(FORCE_SENSOR_PIN2);   // Force Sensor 2
  int analogReading3 = analogRead(FORCE_SENSOR_PIN3);   // Force Sensor 3
  int analogReading4 = analogRead(FORCE_SENSOR_PIN4);   // Force Sensor 4
  int analogReading5 = analogRead(FORCE_SENSOR_PIN5);   // Force Sensor 5
  int analogReading6 = analogRead(FORCE_SENSOR_PIN6);   // Force Sensor 6
  int analogReading7 = analogRead(FORCE_SENSOR_PIN7);   // Force Sensor 7
  int analogReading8 = analogRead(FORCE_SENSOR_PIN8);   // Force Sensor 8

  // Debugging Code
  /*
  Serial.print("Force sensor reading 1 = "); Serial.println(analogReading);
  Serial.print("Force sensor reading 2 = "); Serial.println(analogReading2);
  Serial.print("Force sensor reading 3 = "); Serial.println(analogReading3);
  Serial.print("Force sensor reading 4 = "); Serial.println(analogReading4);
  Serial.print("Force sensor reading 5 = "); Serial.println(analogReading5);
  Serial.print("Force sensor reading 6 = "); Serial.println(analogReading6);
  Serial.print("Force sensor reading 7 = "); Serial.println(analogReading7);
  Serial.print("Force sensor reading 8 = "); Serial.println(analogReading8);
  */

  char key = keypad.getKey();

  if (key) {
    if (key == '*') {
      inputCode = "";  // Eingabe zurücksetzen
    } else if (key == '#') {
      if (inputCode == password) {
        Serial.println("password correct");
        myservo.write(0);  // Servo auf Initiale Position stellen
        delay(1500);
        myservo.write(servorotation);  // Servo drehen
        delay(1500);
      }
      inputCode = "";  // Eingabe zurücksetzen
    } else {
      inputCode += key;  // Zeichen anhängen
    }
    Serial.println(inputCode);  // Optional: zur Kontrolle
  }

  // Force Sensor 1 der Abspielt
  if (analogReading > 500 && !isPlaying) {
    myDFPlayer.play(1);  // Datei 0001.mp3 abspielen
    isPlaying = true;
  } else if (analogReading8 > 500 && isPlaying) {
    myDFPlayer.stop();
    isPlaying = false;
  }

  // Force Sensor 1 steuert LED 1-10
  if (analogReading > 500) {
    for (int i = 0; i < 10; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 1. Abschnitt
    }
  } else {
    for (int i = 0; i < 10; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Force Sensor 2 steuert LED 10-20
  if (analogReading2 > 500) {
    for (int i = 10; i < 20; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 2. Abschnitt
    }
  } else {
    for (int i = 10; i < 20; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 3: LEDs 20-29
  if (analogReading3 > 500) {
    for (int i = 20; i < 30; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 3. Abschnitt
    }
  } else {
    for (int i = 20; i < 30; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 4: LEDs 30-39
  if (analogReading4 > 500) {
    for (int i = 30; i < 40; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 4. Abschnitt
    }
  } else {
    for (int i = 30; i < 40; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 5: LEDs 40-49
  if (analogReading5 > 500) {
    for (int i = 40; i < 50; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 5. Abschnitt
    }
  } else {
    for (int i = 40; i < 50; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 6: LEDs 50-59
  if (analogReading6 > 500) {
    for (int i = 50; i < 60; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 6. Abschnitt
    }
  } else {
    for (int i = 50; i < 60; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 7: LEDs 60-69
  if (analogReading7 > 500) {
    for (int i = 60; i < 70; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Fabe 7. Abschnitt
    }
  } else {
    for (int i = 60; i < 70; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  // Sensor 8: LEDs 70-79
  if (analogReading8 > 500) {
    for (int i = 70; i < 80; i++) {
      pixels.setPixelColor(i, pixels.Color(150, 0, 0));  // Farbe 8. Abschnitt
    }
  } else {
    for (int i = 70; i < 80; i++) {
      pixels.setPixelColor(i, pixels.Color(0, 0, 0));  // Aus
    }
  }

  pixels.show();
  delay(100);
}
