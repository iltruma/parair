#ifndef CONFIG_H
#define CONFIG_H

// =============================================================
// Pin I2C — usati sia da SCD41 che da BME680
// =============================================================
// I2C è un protocollo a 2 fili per comunicare con i sensori:
//   SDA = linea dati, SCL = linea clock
// Entrambi i sensori stanno sullo stesso bus I2C
// (ognuno ha un indirizzo diverso, quindi non si confondono)
#define I2C_SDA 21
#define I2C_SCL 22

// =============================================================
// Pin Servo MG90S 360°
// =============================================================
// Il servo è collegato a un pin PWM dell'ESP32.
// Il PWM (Pulse Width Modulation) controlla la velocità e direzione:
//   ~1500μs = fermo, <1500μs = un verso, >1500μs = l'altro verso
#define SERVO_PIN 13

// =============================================================
// Qualità dell'aria — livelli e posizione pappagallo
// =============================================================
// Il pappagallo ruota su un semicerchio (0°–180°) in base alla CO2:
//
//     ore 12 (0°)   = OTTIMA     < 400ppm   (aria fresca esterna)
//     ore 1:30 (45°)  = BUONA      400-1000ppm
//     ore 3 (90°)   = MEDIOCRE   1000-1500ppm
//     ore 4:30 (135°) = SCARSA     1500-2000ppm
//     ore 6 (180°)  = PESSIMA    > 2000ppm
//
// Dentro ogni fascia la posizione è INTERPOLATA linearmente.
// Es: 700ppm → metà tra OTTIMA e BUONA → ~22°
//
// Riferimento: norma UNI EN 16798 per ambienti interni

// Soglie CO2 (ppm) — i "confini" tra le fasce
#define CO2_OTTIMA   400   // sotto = aria perfetta (ore 12)
#define CO2_BUONA    1000  // confine ottima/buona → mediocre
#define CO2_MEDIOCRE 1500  // confine mediocre → scarsa
#define CO2_SCARSA   2000  // sopra = pessima (ore 6)

// Angoli corrispondenti alle soglie (gradi, 0=su, 180=giù)
#define ANGOLO_OTTIMA   0
#define ANGOLO_BUONA    45
#define ANGOLO_MEDIOCRE 90
#define ANGOLO_SCARSA   135
#define ANGOLO_PESSIMA  180

// Zona morta (gradi) — il pappagallo si muove solo se la nuova
// posizione differisce dall'attuale di almeno questa quantità.
// Evita micro-oscillazioni quando la CO2 fluttua di poco.
#define ANGOLO_ZONA_MORTA 5

// =============================================================
// Tempi di lettura sensori
// =============================================================
#define LETTURA_NORMALE_MS 30000   // 30 sec quando l'aria è buona
#define LETTURA_ALLARME_MS 10000   // 10 sec quando la CO2 è alta

// =============================================================
// Servo — movimento cremagliera
// =============================================================
// Il servo 360° NON sa in che posizione è (a differenza di un
// servo standard). Quindi tracciamo la posizione noi via software:
//   - Misuriamo quanto tempo ruota
//   - Calcoliamo quanti "gradi" di pappagallo corrisponde
//
// TEMPO_CORSA_TOTALE_MS = tempo per fare tutto il percorso 0°→180°
// Da calibrare col meccanismo reale: avvii il servo, cronometri
// quanto ci mette ad andare da cima a fondo, e metti quel valore.
#define SERVO_TEMPO_CORSA_TOTALE_MS 2000  // ms per 0°→180° completo

// Valori PWM per il servo continuo:
//   90 = fermo (punto morto)
//   0 = massima velocità in un verso
//   180 = massima velocità nell'altro verso
// Valori intermedi (es. 70, 110) = velocità ridotta → più preciso
#define SERVO_PWM_SU   70   // verso ore 12 (velocità moderata)
#define SERVO_PWM_GIU  110  // verso ore 6 (velocità moderata)
#define SERVO_PWM_FERMO 90  // stop

// =============================================================
// WiFi
// =============================================================
#define WIFI_AP_SSID "ParAir-Setup"
#define WIFI_AP_PASSWORD "paroparo"

// =============================================================
// Web Server
// =============================================================
#define WEB_SERVER_PORT 80

#endif
