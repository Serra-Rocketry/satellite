# SR-Coutinho — Satélite (#261)

Satélite da **Serra Rocketry** desenvolvido para a Latin American Space Challenge (LASC).
Este repositório contém o firmware de bordo, os sketches de validação e os arquivos
de hardware (KiCad) do SR-Coutinho.

> **Status:** missão encerrada (EOL). Branch arquivada: `sr-coutinho` · tag `sr-coutinho/eol`.

## Visão geral

O SR-Coutinho é baseado em **ESP32-C3 Super Mini**. Ele coleta dados ambientais e de
atitude, grava um CSV no LittleFS e transmite a telemetria via LoRa. Também sobe um
ponto de acesso Wi-Fi com um gerenciador de arquivos para baixar os dados gravados.

## Funcionalidades

- Pressão, altitude e temperatura com BMP280
- Temperatura e umidade relativa com AHT20
- Acelerômetro e giroscópio com MPU6050
- Posição, altitude, data e hora via GPS NEO-6M (NMEA)
- Telemetria LoRa com RFM95W (868 MHz, sync word `0xF3`)
- Log em CSV no LittleFS
- Servidor Wi-Fi (softAP) para listar, baixar e remover arquivos
- Sinalização por buzzer

## Hardware

| Componente | Modelo | Interface |
|---|---|---|
| MCU | ESP32-C3 Super Mini | — |
| Pressão/altitude | BMP280 | I2C |
| Temperatura/umidade | AHT20 | I2C |
| IMU | MPU6050 | I2C |
| GPS | NEO-6M | UART (9600 baud) |
| Rádio | RFM95W | SPI (868 MHz) |
| Armazenamento | LittleFS (flash interna) | — |

### Pinagem

| Sinal | GPIO |
|---|---|
| Buzzer | 0 |
| LoRa NSS | 7 |
| LoRa RESET | 1 |
| LoRa DIO0 | 2 |
| GPS RX | 20 |
| GPS TX | 21 |

## Firmware

O firmware principal está em `firmware/firmware.ino`.

- `setup()` — inicializa Serial, GPS, LittleFS, Wi-Fi e os módulos
- `loop()` — a cada 1 s lê os sensores, registra e envia via LoRa
- `setupLittleFS()`, `setupBMP()`, `setupAHT()`, `setupMPU()`, `setupLoRa()`
- `GPSData()`, `BMP_AHTData()`, `MPUData()`, `getDataString()`
- `logData()`, `writeFile()`, `appendFile()`, `printBoth()`, `sendLoRa()`
- `buzzSignal()`
- `setServerRoutes()` — rotas do servidor Wi-Fi

### Formato do CSV

```text
TEAM_ID,millis,count,altp,temp,umi,p,gp,gr,gy,ap,ar,ay,hora,data,alt,lat,lon,sat,pqd
```

## Estrutura do repositório

```text
satellite/
├── firmware/
│   ├── firmware.ino        # firmware principal
│   └── data/server/        # front-end do gerenciador de arquivos
├── extras/                 # códigos de apoio (receptor LoRa, leitura de CSV, etc.)
├── test/                   # sketches de validação por periférico
├── server/                 # sketch avulso do servidor de arquivos
├── hardware/               # KiCad (CDB) + BOM
└── docs/                   # imagens da placa
```

## Build e upload

O firmware é um sketch Arduino (`firmware/firmware.ino`). Abra na Arduino IDE ou no
PlatformIO com a placa **ESP32-C3** e instale as bibliotecas:

- `Adafruit BMP280`
- `Adafruit AHTX0`
- `Adafruit MPU6050` + `Adafruit Unified Sensor`
- `TinyGPSPlus`
- `LoRa` (sandeepmistry)
- `ArduinoJson`
- `ESPAsyncWebServer` (+ `AsyncTCP`)

## Rede Wi-Fi

- SSID: `Servidor #261`
- Senha: definida no firmware
- IP do softAP: exibido no Serial (normalmente `192.168.4.1`)

## Licença

MIT — ver [LICENSE](LICENSE).
