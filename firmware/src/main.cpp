/**
 * ParAir — Monitor qualità dell'aria con pappagallino meccanico
 *
 * main.cpp è l'entry point del firmware.
 * Arduino su ESP32 richiede due funzioni:
 *   - setup(): eseguita UNA volta all'accensione
 *   - loop():  eseguita in continuazione dopo setup()
 */

#include <Arduino.h>
#include "config.h"
#include "sensors.h"

// Variabile per gestire il timing delle letture.
// millis() restituisce i millisecondi dall'accensione dell'ESP32.
// Confrontandolo con l'ultimo momento di lettura, sappiamo quando leggere di nuovo.
// Usiamo unsigned long perché millis() può arrivare a valori molto grandi.
unsigned long lastReadTime = 0;

// Intervallo corrente tra le letture (inizia con quello "normale")
unsigned long readInterval = READ_INTERVAL_NORMAL_MS;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("=========================");
    Serial.println("  ParAir v0.1.0");
    Serial.println("  by paroparo");
    Serial.println("=========================");
    Serial.println();

    // Inizializzazione sensori
    if (sensorsInit()) {
        Serial.println("[OK] Tutti i sensori pronti");
    } else {
        Serial.println("[ATTENZIONE] Alcuni sensori non rispondono, continuo comunque");
    }
    Serial.println();

    // TODO: Step 3 - Inizializzazione servo
    // TODO: Step 4 - Connessione WiFi
    // TODO: Step 5 - Avvio web server
}

void loop() {
    unsigned long now = millis();

    // Controlla se è passato abbastanza tempo dall'ultima lettura
    if (now - lastReadTime >= readInterval) {
        lastReadTime = now;

        AirData data = sensorsRead();

        if (data.valid) {
            // Stampa i valori sulla seriale (debug)
            Serial.println("--- Lettura sensori ---");
            Serial.printf("  CO2:         %d ppm\n", data.co2);
            Serial.printf("  Temp (SCD):  %.1f °C\n", data.tempSCD);
            Serial.printf("  Umid (SCD):  %.1f %%\n", data.humiditySCD);
            Serial.printf("  Temp (BME):  %.1f °C\n", data.tempBME);
            Serial.printf("  Umid (BME):  %.1f %%\n", data.humidityBME);
            Serial.printf("  Pressione:   %.1f hPa\n", data.pressure);
            Serial.printf("  Gas (VOC):   %.0f Ohm\n", data.gasResistance);
            Serial.println();

            // Adatta l'intervallo di lettura in base alla CO2:
            // Se l'aria è cattiva (CO2 alta), leggiamo più spesso per
            // essere reattivi quando si apre la finestra.
            if (data.co2 > CO2_GOOD) {
                readInterval = READ_INTERVAL_ALERT_MS;
            } else {
                readInterval = READ_INTERVAL_NORMAL_MS;
            }

            // TODO: Calcolo angolo pappagallo da CO2
            // TODO: Movimento servo
            // TODO: Push dati via WebSocket
        }
    }
}
