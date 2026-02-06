#ifndef SENSORS_H
#define SENSORS_H

#include <stdint.h>

// Struttura che contiene TUTTI i dati letti dai sensori.
// Viene riempita da sensorsRead() e usata da chi ne ha bisogno
// (main.cpp per il servo, web_server.cpp per la webapp, ecc.)
struct AirData {
    // --- Dal SCD41 ---
    uint16_t co2;           // ppm (parti per milione), 400-5000 tipico
    float tempSCD;          // °C (il SCD41 ha il suo termometro)
    float humiditySCD;      // % umidità relativa

    // --- Dal BME680 ---
    float tempBME;          // °C (anche il BME680 ne ha uno)
    float humidityBME;      // % umidità relativa
    float pressure;         // hPa (ettopascali), ~1013 a livello del mare
    float gasResistance;    // Ohm — resistenza del sensore VOC
                            // Più alta = aria più pulita
                            // Più bassa = più VOC presenti

    // --- Stato ---
    bool valid;             // true se la lettura è riuscita
    unsigned long timestamp; // millis() dell'ultima lettura
};

// Inizializza i sensori SCD41 e BME680 sul bus I2C.
// Chiama questa funzione UNA volta nel setup().
// Restituisce true se entrambi i sensori rispondono.
bool sensorsInit();

// Legge i dati da entrambi i sensori e li mette nella struct.
// Se un sensore non risponde, valid = false.
// Questa funzione è BLOCCANTE per ~150ms (tempo riscaldamento gas BME680).
AirData sensorsRead();

#endif
