#include "sensors.h"
#include "config.h"

#include <Wire.h>
// Wire.h è la libreria Arduino per I2C.
// Fornisce Wire.begin(SDA, SCL) per inizializzare il bus
// e le funzioni per comunicare con i dispositivi.

#include <SensirionI2CScd4x.h>
// Libreria ufficiale Sensirion per SCD4x (SCD40/SCD41).
// Gestisce il protocollo I2C specifico del sensore:
// comandi di start/stop misura, lettura dati, calibrazione.

#include <Adafruit_BME680.h>
// Libreria Adafruit per il BME680.
// Gestisce lettura di temperatura, umidità, pressione e gas (VOC).
// Il sensore gas ha bisogno di un "riscaldamento" (heater) per misurare i VOC.

// Oggetti globali dei sensori (vivono per tutta la durata del programma)
static SensirionI2CScd4x scd41;
static Adafruit_BME680 bme680;

// Flag per sapere quali sensori sono stati inizializzati con successo
static bool scd41Ready = false;
static bool bme680Ready = false;

bool sensorsInit() {
    // --- Inizializzazione bus I2C ---
    // Wire.begin(SDA, SCL) configura i pin e avvia il bus.
    // Su ESP32 i pin I2C sono configurabili (non fissi come su Arduino UNO).
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);

    // --- Inizializzazione SCD41 ---
    scd41.begin(Wire);

    // Prima di tutto, fermiamo eventuali misure in corso
    // (può succedere dopo un reset senza spegnere il sensore)
    scd41.stopPeriodicMeasurement();

    // Avvia le misure periodiche: il sensore misurerà automaticamente
    // ogni ~5 secondi e terrà pronto l'ultimo dato per la lettura.
    uint16_t error = scd41.startPeriodicMeasurement();
    if (error == 0) {
        scd41Ready = true;
        Serial.println("[SCD41] Inizializzato, misure periodiche avviate");
    } else {
        Serial.print("[SCD41] ERRORE inizializzazione: ");
        Serial.println(error);
    }

    // --- Inizializzazione BME680 ---
    // begin() prova a comunicare col sensore all'indirizzo 0x76
    if (bme680.begin(0x76, &Wire)) {
        bme680Ready = true;

        // Configurazione oversampling:
        // L'oversampling fa più misure interne e le media, riducendo il rumore.
        // Più alto = più preciso ma più lento.
        // Per un monitor ambientale, 2x/8x/4x è un buon compromesso.
        bme680.setTemperatureOversampling(BME680_OS_2X);
        bme680.setHumidityOversampling(BME680_OS_8X);  // umidità: più oversampling per stabilità
        bme680.setPressureOversampling(BME680_OS_4X);

        // Filtro IIR: smorza le variazioni brusche (es. colpo di vento).
        // Coefficiente 3 = compromesso tra reattività e stabilità.
        bme680.setIIRFilterSize(BME680_FILTER_SIZE_3);

        // Configurazione heater per il sensore gas (VOC):
        // Il sensore ha una piastrina riscaldata che reagisce ai gas.
        // 320°C per 150ms è la configurazione raccomandata da Bosch.
        bme680.setGasHeater(320, 150);

        Serial.println("[BME680] Inizializzato con configurazione VOC");
    } else {
        Serial.println("[BME680] ERRORE: sensore non trovato su 0x76");
    }

    return scd41Ready && bme680Ready;
}

AirData sensorsRead() {
    AirData data = {};  // Inizializza tutto a zero/false
    data.timestamp = millis();

    // --- Lettura SCD41 ---
    if (scd41Ready) {
        uint16_t co2Raw;
        float tempRaw, humidityRaw;

        // getDataReadyFlag() verifica se il sensore ha un nuovo dato pronto.
        // Il SCD41 in modalità periodica produce un dato ogni ~5 secondi.
        bool ready = false;
        scd41.getDataReadyFlag(ready);

        if (ready) {
            uint16_t error = scd41.readMeasurement(co2Raw, tempRaw, humidityRaw);
            if (error == 0 && co2Raw > 0) {
                data.co2 = co2Raw;
                data.tempSCD = tempRaw;
                data.humiditySCD = humidityRaw;
                data.valid = true;
            } else {
                Serial.println("[SCD41] Lettura fallita o CO2=0");
            }
        }
        // Se il dato non è pronto, non è un errore: semplicemente
        // non sono passati 5 secondi dall'ultima lettura.
        // I dati restano quelli di prima (zero se è la prima volta).
    }

    // --- Lettura BME680 ---
    if (bme680Ready) {
        // performReading() avvia una lettura completa di tutti i parametri.
        // È bloccante per ~150ms (il tempo del riscaldamento gas).
        if (bme680.performReading()) {
            data.tempBME = bme680.temperature;
            data.humidityBME = bme680.humidity;
            data.pressure = bme680.pressure / 100.0;  // Pa → hPa
            data.gasResistance = bme680.gas_resistance;
            // Se il SCD41 non aveva dati pronti, la lettura è comunque
            // parzialmente valida (abbiamo i dati BME680).
        } else {
            Serial.println("[BME680] Lettura fallita");
        }
    }

    return data;
}
