/**
 * ParAir — Monitor qualità dell'aria con pappagallino meccanico
 *
 * main.cpp è l'entry point del firmware.
 * Arduino su ESP32 richiede due funzioni:
 *   - setup(): eseguita UNA volta all'accensione
 *   - loop():  eseguita in continuazione dopo setup()
 *
 * Per ora è uno scheletro: stampa sulla seriale per verificare
 * che la board compili e funzioni.
 */

#include <Arduino.h>
#include "config.h"

void setup() {
    // Inizializza comunicazione seriale per debug via USB
    // 115200 = baud rate, deve corrispondere a monitor_speed in platformio.ini
    Serial.begin(115200);

    // Piccolo ritardo per dare tempo alla seriale di inizializzarsi
    delay(1000);

    Serial.println("=========================");
    Serial.println("  ParAir v0.1.0");
    Serial.println("  by paroparo");
    Serial.println("=========================");
    Serial.println();

    // TODO: Step 2 - Inizializzazione sensori (SCD41 + BME680)
    // TODO: Step 3 - Inizializzazione servo
    // TODO: Step 4 - Connessione WiFi
    // TODO: Step 5 - Avvio web server
}

void loop() {
    // TODO: Lettura sensori
    // TODO: Valutazione soglia CO2
    // TODO: Movimento pappagallo
    // TODO: Push dati via WebSocket

    delay(1000);  // Placeholder, verrà sostituito con timing reale
}
