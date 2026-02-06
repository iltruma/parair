# Schema Elettrico ParAir

## Componenti

| Componente | Modello | Funzione |
|---|---|---|
| Microcontrollore | ESP32 32D Type-C | Cervello: legge sensori, muove servo, serve webapp |
| Sensore CO2 | SCD41 (breakout) | CO2 (ppm), temperatura (°C), umidità (%) |
| Sensore ambientale | BME680 (breakout) | VOC (gas), pressione (hPa), temperatura, umidità |
| Servo | MG90S 360° | Muove il pappagallo via cremagliera |
| Caricabatterie | TP4056 con protezione | Carica LiPo via USB-C, protegge da sovrascarica |
| Step-up converter | MT3608 | Alza tensione da 3.7V (LiPo) a 5V (per ESP32 e servo) |
| Batteria | LiPo 2000mAh | Alimentazione portatile |

## Schema di alimentazione

La catena di alimentazione è questa:

```
                          ┌──────────────┐
  USB-C ──────► TP4056    │   MT3608     │
                 │  │     │  (boost a 5V)│
                 │  └─OUT+┼──►IN    OUT──┼──► Linea 5V
                 │        │              │
                 └─B+     │         GND──┼──► GND comune
                   │      └──────────────┘
              ┌────┘
              │ LiPo
              │ 3.7V
              └────► B- (TP4056)
```

### Come funziona:
1. **USB collegato**: il TP4056 carica la LiPo e alimenta il carico tramite OUT+/OUT-
2. **USB scollegato**: la LiPo alimenta il carico tramite OUT+/OUT-
3. **MT3608**: prende la tensione variabile della LiPo (3.0–4.2V) e la alza a **5V stabili**
4. I **5V** in uscita dal MT3608 alimentano tutto: ESP32, servo, sensori

### Note sull'MT3608:
- Ha un **potenziometro** (trimmer) per regolare la tensione di uscita
- **Prima di collegare il circuito**, regolalo a 5V con un multimetro
- Corrente max ~2A, sufficiente per: ESP32 (~240mA picco WiFi) + servo (~500mA stallo) + sensori (~50mA)

## Distribuzione 5V ai componenti

```
                              Linea 5V (da MT3608)
                                     │
              ┌──────────────────────┼──────────────────────┐
              │                      │                      │
         ESP32 VIN             MG90S (rosso)          SCD41 VIN
              │                      │                BME680 VIN
             GND                    GND                    GND
              └──────────────────────┴──────────────────────┘
                                GND comune
```

| Componente | Pin alimentazione | Collegamento |
|---|---|---|
| ESP32 | **VIN** (non 3V3!) | 5V da MT3608 |
| MG90S servo | Filo **rosso** | 5V da MT3608 |
| SCD41 breakout | **VIN** | 5V da MT3608 |
| BME680 breakout | **VIN** | 5V da MT3608 |

> **Perché VIN e non 3V3?** Il pin VIN dell'ESP32 passa attraverso il regolatore
> di tensione sulla board (AMS1117), che abbassa i 5V a 3.3V per il chip.
> Se alimentassi il pin 3V3 direttamente con 5V, friggeresti l'ESP32.
> I breakout dei sensori hanno anch'essi un regolatore onboard.

## Bus I2C (SCD41 + BME680)

I2C usa 2 fili condivisi (SDA e SCL). Ogni dispositivo ha un indirizzo
unico, quindi non si confondono anche se stanno sugli stessi fili.

```
ESP32 GPIO21 (SDA) ──────┬────── SCD41 SDA
                          └────── BME680 SDA

ESP32 GPIO22 (SCL) ──────┬────── SCD41 SCL
                          └────── BME680 SCL
```

| Dispositivo | Indirizzo I2C | Note |
|---|---|---|
| SCD41 | **0x62** | Fisso, non modificabile |
| BME680 | **0x76** | Default. Se SDO è collegato a VCC diventa 0x77 |

> **Pull-up resistor**: le breakout board hanno già resistenze di pull-up
> integrate su SDA e SCL (~10kΩ ciascuna). Due in parallelo danno ~5kΩ,
> che va benissimo per I2C a velocità standard (100kHz).
> **Non servono resistenze esterne.**

## Servo MG90S 360°

Il servo ha 3 fili:

| Filo | Colore | Collegamento |
|---|---|---|
| Segnale (PWM) | **Arancione** | ESP32 GPIO13 |
| Alimentazione | **Rosso** | 5V (da MT3608) |
| Massa | **Marrone** | GND comune |

> Il segnale PWM dall'ESP32 è a 3.3V. Il servo MG90S accetta segnali
> da 3.3V anche se alimentato a 5V, quindi **non serve un level shifter**.

## Riepilogo collegamenti ESP32

| GPIO ESP32 | Collegato a | Funzione |
|---|---|---|
| GPIO21 | SDA di SCD41 + BME680 | Dati I2C |
| GPIO22 | SCL di SCD41 + BME680 | Clock I2C |
| GPIO13 | Segnale MG90S (arancione) | PWM servo |
| VIN | 5V da MT3608 | Alimentazione |
| GND | GND comune | Massa |

## Checklist prima di accendere

1. [ ] MT3608 regolato a 5V (verificare con multimetro PRIMA di collegare)
2. [ ] LiPo collegata al TP4056 (B+/B-)
3. [ ] TP4056 OUT+ → MT3608 IN+, OUT- → MT3608 IN-
4. [ ] MT3608 OUT → linea 5V, GND → GND comune
5. [ ] ESP32 alimentato su VIN (non 3V3)
6. [ ] SDA/SCL collegati correttamente (non invertiti)
7. [ ] Servo: filo arancione su GPIO13, rosso su 5V, marrone su GND
8. [ ] Nessun cortocircuito tra 5V e GND (controllare con multimetro in modalità continuità)
