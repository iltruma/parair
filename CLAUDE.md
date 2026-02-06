# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Progetto

ParAir — monitor qualità dell'aria con pappagallino meccanico, ispirato a Birdie (birdie.design).
Pensato per uffici e case. Budget: ~50€.
Progetto amatoriale di paroparo (paroparo.it). MIT licensed.

**Commenti in italiano, codice (variabili, funzioni, struct) in inglese.**

## Funzionamento

- **Feedback fisico (rapido)**: il pappagallo ruota su un semicerchio (ore 12 = ottima, ore 6 = pessima) proporzionalmente alla CO2
- **Webapp (dettaglio)**: mostra i valori precisi di CO2, temperatura, umidità, VOC, pressione
- **Misure**: CO2 (SCD41), temperatura, umidità, VOC/qualità aria generale (BME680), pressione

## Futuro

- Integrazione domotica via MQTT (Home Assistant, OpenHAB, ecc.)
- Il codice è strutturato a moduli per facilitare l'aggiunta di MQTT senza riscrivere

## Hardware

- ESP32 32D Type-C (microcontrollore)
- SCD41 (CO2, temp, umidità — I2C)
- BME680 (VOC, pressione, temp, umidità — I2C)
- MG90S 360° (servo rotazione continua, meccanismo a cremagliera)
- MT3608 (step-up converter, porta 3.7V LiPo → 5V per ESP32 e servo)
- TP4056 con protezione + LiPo 2000mAh (carica e alimentazione)
- Alimentazione: LiPo → TP4056 → MT3608 (5V) → ESP32 VIN + servo + sensori. Vedi docs/schema_elettrico.md

## Stack Tecnico

- **Firmware**: PlatformIO + Arduino framework (C++)
- **Webapp**: HTML/CSS/JS statico servito dall'ESP32 via LittleFS
- **Comunicazione**: REST API + WebSocket

## Comandi Build (dalla root del progetto)

```bash
# Compilare il firmware
cd firmware && pio run

# Flash su ESP32
cd firmware && pio run -t upload

# Upload webapp su LittleFS (file in firmware/data/)
cd firmware && pio run -t uploadfs

# Monitor seriale (debug)
cd firmware && pio device monitor

# Build + Flash + Monitor in un colpo
cd firmware && pio run -t upload && pio device monitor
```

## Struttura

```
firmware/
├── platformio.ini         # Config PlatformIO (board, librerie, filesystem)
├── src/
│   ├── main.cpp           # Entry point (setup/loop)
│   ├── config.h           # Costanti: pin, soglie, tempi
│   ├── sensors.h/.cpp     # Lettura SCD41 + BME680
│   ├── servo.h/.cpp       # Controllo pappagallo (su/giù via cremagliera)
│   ├── wifi_manager.h/.cpp # WiFi AP (config) + STA (rete domestica)
│   └── web_server.h/.cpp  # AsyncWebServer + WebSocket + API
├── data/                  # Webapp (HTML/CSS/JS) → LittleFS
└── lib/                   # Librerie locali
```

## Convenzioni

- Posizione pappagallo: 5 livelli interpolati linearmente (0°=ottima, 180°=pessima), zona morta di 5° anti-oscillazione
- Soglie CO2: 400 (ottima) → 1000 (buona) → 1500 (mediocre) → 2000 (scarsa) → oltre (pessima)
- I pin e le costanti stanno in `config.h`, non sparsi nel codice
- I sensori SCD41 e BME680 condividono lo stesso bus I2C (SDA=21, SCL=22)
