/*
  Servo Motor Steuerung mit Potentiometer

  Steuert einen Servo-Motor über ein Potentiometer
  und zeigt die aktuelle Position auf einem OLED Display an.

  Zusätzlich: Automatische Sweep-Funktion per Knopfdruck

  Hardware:
  - Arduino Uno
  - Servo Motor (SG90 oder ähnlich)
  - Potentiometer 10kΩ
  - Taster
  - 10kΩ Pull-Down Widerstand für Taster
  - OLED Display 128x64 (I2C)

  Erstellt Juni 2017
*/

#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Servo myServo;

const int servoPin = 9;
const int potiPin = A0;
const int tasterPin = 2;

int potiWert = 0;
int winkel = 90;
bool autoModus = false;
int autoRichtung = 1;
bool tasterGedrueckt = false;

void setup() {
  pinMode(tasterPin, INPUT);

  Serial.begin(9600);
  Serial.println("Servo Steuerung gestartet");

  // Servo initialisieren
  myServo.attach(servoPin);
  myServo.write(90);

  // OLED initialisieren
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED Fehler!");
    while(1);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Servo Steuerung");
  display.println();
  display.println("Bereit!");
  display.display();
  delay(2000);
}

void loop() {
  // Taster prüfen
  pruefeTaster();

  if (autoModus) {
    automatikModus();
  } else {
    manuellerModus();
  }

  // Display aktualisieren
  aktualisiereDisplay();

  delay(15);
}

void pruefeTaster() {
  int tasterZustand = digitalRead(tasterPin);

  if (tasterZustand == HIGH && !tasterGedrueckt) {
    autoModus = !autoModus;
    tasterGedrueckt = true;

    Serial.print("Modus gewechselt: ");
    Serial.println(autoModus ? "Automatik" : "Manuell");

    delay(200); // Entprellen
  } else if (tasterZustand == LOW) {
    tasterGedrueckt = false;
  }
}

void manuellerModus() {
  // Potentiometer auslesen (0-1023)
  potiWert = analogRead(potiPin);

  // Auf Servo-Winkel umrechnen (0-180°)
  winkel = map(potiWert, 0, 1023, 0, 180);

  // Servo auf Position bewegen
  myServo.write(winkel);

  // Serielle Ausgabe
  Serial.print("Manuell - Winkel: ");
  Serial.print(winkel);
  Serial.println("°");
}

void automatikModus() {
  // Servo in Sweep-Bewegung
  winkel += autoRichtung;

  // Richtungswechsel an den Enden
  if (winkel >= 180) {
    winkel = 180;
    autoRichtung = -1;
  } else if (winkel <= 0) {
    winkel = 0;
    autoRichtung = 1;
  }

  myServo.write(winkel);

  Serial.print("Auto - Winkel: ");
  Serial.print(winkel);
  Serial.println("°");
}

void aktualisiereDisplay() {
  display.clearDisplay();

  // Header
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Servo Steuerung");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Modus anzeigen
  display.setCursor(0, 15);
  display.print("Modus: ");
  display.println(autoModus ? "AUTO" : "MANUELL");

  // Winkel anzeigen (groß)
  display.setTextSize(3);
  display.setCursor(20, 30);
  display.print(winkel);
  display.setTextSize(2);
  display.print((char)247); // Grad-Symbol

  // Balken-Anzeige
  display.setTextSize(1);
  int balkenBreite = map(winkel, 0, 180, 0, 128);
  display.fillRect(0, 58, balkenBreite, 6, SSD1306_WHITE);
  display.drawRect(0, 58, 128, 6, SSD1306_WHITE);

  display.display();
}
