# ParAir

Monitor della qualità dell'aria con pappagallino meccanico, ispirato a [Birdie](https://birdie.design). Pensato per uffici e case. Budget: ~50€.

**Come funziona**: quando la CO2 supera la soglia, il pappagallino scende — a colpo d'occhio sai che è ora di aprire le finestre. Quando l'aria torna buona, il pappagallino risale.

**Cosa misura**: CO2, temperatura, umidità, VOC (composti organici volatili), pressione atmosferica.

**Webapp**: collegandosi all'IP dell'ESP32 sulla rete locale si vedono tutti i valori precisi in tempo reale.

**In futuro**: integrazione con la domotica (Home Assistant, ecc.) via MQTT.

Un progetto [paroparo](https://paroparo.it).

## Hardware

| Componente | Funzione |
|---|---|
| ESP32 32D Type-C | Microcontrollore con WiFi |
| SCD41 | Sensore CO2, temperatura, umidità |
| BME680 | Sensore VOC, pressione, temperatura, umidità |
| MG90S 360° | Servo per meccanismo a cremagliera (su/giù) |
| TP4056 | Caricabatterie LiPo con protezione |
| LiPo 2000mAh | Batteria |

## Requisiti

- [PlatformIO](https://platformio.org/) (CLI o estensione VS Code)

## Build e Flash

```bash
# Compilare
cd firmware && pio run

# Flash su ESP32
cd firmware && pio run -t upload

# Upload webapp
cd firmware && pio run -t uploadfs

# Monitor seriale
cd firmware && pio device monitor
```

## Licenza

MIT — vedi [LICENSE](LICENSE)
