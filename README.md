# Servo Motor Steuerung

Arduino-basierte Servo-Steuerung mit manueller und automatischer Betriebsart.

## Benötigte Hardware

- Arduino Uno
- Servo Motor (z.B. SG90)
- Potentiometer 10kΩ
- Taster
- 10kΩ Widerstand (Pull-Down)
- OLED Display 128x64 I2C (SSD1306)
- Steckbrett und Jumper-Kabel

## Benötigte Bibliotheken

- Servo (Standard Arduino Bibliothek)
- Wire (Standard Arduino Bibliothek)
- Adafruit GFX Library
- Adafruit SSD1306

Installation über Arduino IDE:
```
Sketch → Bibliothek einbinden → Bibliotheken verwalten
```

## Funktionen

### Manueller Modus
- Servo-Position wird durch Potentiometer gesteuert
- Direktes Feedback auf OLED Display
- Bereich: 0° bis 180°
- Echtzeit-Anzeige als Zahl und Balken

### Automatik-Modus
- Servo führt automatische Sweep-Bewegung aus
- Kontinuierliche Bewegung von 0° bis 180° und zurück
- Umschaltung per Tastendruck

### Display-Anzeige
- Aktueller Betriebsmodus
- Servo-Winkel (große Anzeige)
- Visuelle Balken-Darstellung
- Übersichtliches Layout

## Bedienung

1. **Manueller Modus (Standard)**:
   - Potentiometer drehen um Servo zu steuern
   - Display zeigt aktuelle Position

2. **Automatik-Modus**:
   - Taster drücken zum Aktivieren
   - Servo bewegt sich automatisch hin und her
   - Erneut Taster drücken zum Deaktivieren

## Aufbau

1. Servo an Pin 9 anschließen
2. Potentiometer an A0 anschließen
3. Taster mit Pull-Down Widerstand an Pin 2
4. OLED Display (I2C) an A4 (SDA) und A5 (SCL)
5. Bibliotheken installieren
6. Sketch hochladen
7. Seriellen Monitor mit 9600 Baud öffnen (optional)

## Schaltplan

Siehe `schaltplan.txt` für detaillierte Verdrahtung.

## Technische Details

- Servo-Ansteuerung: PWM Signal an Pin 9
- Potentiometer-Auflösung: 10-bit (0-1023)
- Servo-Winkelbereich: 0° - 180°
- Display-Update: ~60 Hz
- Entprellzeit Taster: 200ms

## Stromversorgung

**Wichtig**: Servo-Motoren können hohen Strom ziehen!

- **Ein Servo**: Arduino USB-Versorgung ausreichend
- **Mehrere Servos**: Externe 5V Stromversorgung erforderlich
- SG90 maximaler Strom: ~500mA bei Last
- Arduino 5V Pin max: 500mA insgesamt

## Anwendungen

- Kamerahalterung (Pan/Tilt)
- Roboter-Arm Gelenke
- Automatische Türöffner
- Modellbau
- Lernprojekt für Servo-Ansteuerung

## Erweiterungsmöglichkeiten

- Mehrere Servos gleichzeitig steuern
- Geschwindigkeitsregelung im Auto-Modus
- Position speichern und abrufen
- Verschiedene Bewegungsmuster
- Bluetooth/WiFi Steuerung

## Fehlerbehebung

- **Servo zittert**: Potentiometer-Wert schwankt, evtl. glätten
- **Display zeigt nichts**: I2C-Adresse prüfen (0x3C oder 0x3F)
- **Servo bewegt sich nicht**: Stromversorgung und Verkabelung prüfen
- **Auto-Modus startet nicht**: Taster-Verkabelung und Pull-Down prüfen
