# Track B - Drone S&F

```mermaid
%%{init: {'themeVariables': { 'ganttFontSize': '24px', 'sectionFontSize': '30px' }}}%%
gantt
    title Desenvolvimento do Drone S&F
    dateFormat  YYYY-MM-DD
    axisFormat  %b %Y

        section B1 - Hardware
    Integração ESP32-CAM (B1.1)        :b1_1, 2026-11-01, 15d
    Setup Antena (B1.2)                 :b1_2, after b1_1, 15d
section B2 - Firmware
    ArduPilot Companion (B2.1)        :b2_1, 2026-12-01, 30d
    Bridge MAVLink + Heartbeat (B2.2-4):b2_2, after b2_1, 60d
    
    section B3 - Missão
    Alvo + Grid Waypoints (B3.1, B3.2):b3_1, 2027-02-01, 30d
    Voo GUIDED + Câmera (B3.3, B3.4)   :b3_2, after b3_1, 30d
    Metadados + Fail-safe (B3.5, B3.6):b3_3, after b3_2, 30d

    section B4 - Solo/WebUI
    Gateway pymavlink (B4.1)          :b4_1, 2027-01-01, 30d
    Mapa Calor + UI (B4.2, B4.3)      :b4_2, after b4_1, 30d

    section B5 - V&V Drone
    Testes Bancada (B5.1)              :b5_1, 2027-03-01, 30d
    Voo Manual + Grid (B5.2, B5.3)     :b5_2, after b5_1, 60d
    Integração Sat->Drone->Solo (B5.4):b5_3, after b5_2, 30d
    Freeze Drone (B5.5)               :b5_4, after b5_3, 1d
```