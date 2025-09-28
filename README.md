# Arduino NeoPixel & DFPlayer Control mit Keypad, Servo und Kraftsensoren

Dieses Projekt steuert einen NeoPixel-Streifen (150 LEDs), einen DFPlayer Mini (MP3-Modul), einen Servo, acht Kraftsensoren und ein 4×4-Keypad auf einem Arduino-kompatiblen Board.

## Funktionsübersicht

- Liest acht analoge Kraftsensoren ein und aktiviert für jeden Sensor ein 10-LED-Segment im NeoPixel-Streifen  
- Sensor 1 startet die Wiedergabe von `0001.mp3` auf dem DFPlayer Mini, Sensor 8 stoppt sie  
- Über das 4×4 Keypad kann per PIN (Standard: `1234`) ein Servo angesteuert werden  
- Fallback-Mechanismen für fehlende Bibliotheken oder Hardware ausgelegt  
- Serielles Debugging per `Serial.print()` optional aktivierbar

## Verwendete Bibliotheken

- [Adafruit_NeoPixel](https://github.com/adafruit/Adafruit_NeoPixel)  
- [DFRobotDFPlayerMini](https://github.com/DFRobot/DFRobotDFPlayerMini)  
- [Keypad](https://github.com/Chris--A/Keypad)  
- Servo (im Arduino-Core enthalten)  
- SoftwareSerial (im Arduino-Core enthalten)

## Hardware-Aufbau

| Komponente           | Anschluss           |
|----------------------|---------------------|
| NeoPixel-Daten (DIN) | Pin 6               |
| DFPlayer TX/RX       | Serial1 (RX1/TX1)   |
| Servo Signal         | Pin 8               |
| Keypad Rows          | Pins 38, 39, 40, 41  |
| Keypad Cols          | Pins 42, 43, 44, 45  |
| Kraftsensor 1        | A0                  |
| Kraftsensor 2        | A1                  |
| Kraftsensor 3        | A2                  |
| Kraftsensor 4        | A3                  |
| Kraftsensor 5        | A4                  |
| Kraftsensor 6        | A5                  |
| Kraftsensor 7        | A6                  |
| Kraftsensor 8        | A7                  |

## Installation

1. Arduino IDE öffnen  
2. Bibliotheken über Library Manager installieren  
3. Platine auswählen (z. B. Arduino Mega)  
4. Baudrate auf **9600** einstellen  
5. Sketch hochladen

## Konfiguration

- `NUMPIXELS` und `PIN` an den NeoPixel-Streifen anpassen  
- `password` im Code ändern  
- MP3-Dateien im Root der microSD-Karte des DFPlayer: `0001.mp3`, …  
- `servorotation` definiert den Drehwinkel des Servos (0–180)

## Code-Beispiel

