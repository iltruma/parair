# ParAir

Monitor della qualità dell'aria con pappagallino meccanico, ispirato a [Birdie](https://birdie.design). Pensato per uffici e case. Budget: ~50€.

**Come funziona**: il pappagallino ruota su un semicerchio in base alla qualità dell'aria — ore 12 (su) quando è ottima, ore 6 (giù) quando è pessima. A colpo d'occhio sai come stai respirando.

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
| MT3608 | Step-up converter: porta 3.7V (LiPo) a 5V |
| TP4056 | Caricabatterie LiPo con protezione |
| LiPo 2000mAh | Batteria |

Per lo schema dei collegamenti vedi [docs/schema_elettrico.md](docs/schema_elettrico.md).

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
