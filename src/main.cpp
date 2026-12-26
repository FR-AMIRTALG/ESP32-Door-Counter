#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Preferences.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

bool warOffen = false;
int zaehler = 0;
Preferences speicher;

// Entprellung
bool letzterZustand = false;
unsigned long letzteAenderung = 0;
const unsigned long entprellZeit = 50;

// Reset-Taste
unsigned long druckStart = 0;
bool tasteGedrueckt = false;
bool resetErfolgt = false;
const unsigned long resetZeit = 2000;

void display_aktualisieren(){
    display.clearDisplay();
    display.setCursor(0, 0);

    if(warOffen == true){
        display.println("TUER OFFEN");
    }
    else{
        display.println("TUER ZU");
    }

    display.println("----------");
    display.println("Anzahl");
    display.println(zaehler);
    display.display();
}

void setup(){
    Serial.begin(115200);

    pinMode(23, INPUT_PULLUP);
    pinMode(0, INPUT_PULLUP);

    warOffen = digitalRead(23);
    letzterZustand = warOffen;

    Wire.begin(21, 22);

    display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);

    speicher.begin("doorcounter", false);
    zaehler = speicher.getInt("anzahl", 0);

    display_aktualisieren();
}

void loop(){
    int zustand = digitalRead(23);
    int taste = digitalRead(0);

    // Entprellung des Türsensors
    if(zustand != letzterZustand){
        letzteAenderung = millis();
        letzterZustand = zustand;
    }

    if(millis() - letzteAenderung >= entprellZeit){

        if(zustand == 1 && warOffen == false){
            Serial.println("Tür ist offen");
            warOffen = true;
            zaehler++;

            speicher.putInt("anzahl", zaehler);

            Serial.print("Anzahl ");
            Serial.println(zaehler);

            display_aktualisieren();
        }
        else if(zustand == 0 && warOffen == true){
            Serial.println("Tür ist geschlossen");
            warOffen = false;

            display_aktualisieren();
        }
    }

    // Reset-Taste
    if(taste == 0){

        if(tasteGedrueckt == false){
            druckStart = millis();
            tasteGedrueckt = true;
        }

        if(millis() - druckStart >= resetZeit
           && resetErfolgt == false){

            zaehler = 0;
            speicher.putInt("anzahl", zaehler);

            Serial.println("Zaehler wurde zurueckgesetzt.");

            display_aktualisieren();

            resetErfolgt = true;
        }
    }
    else{
        tasteGedrueckt = false;
        resetErfolgt = false;
    }
}