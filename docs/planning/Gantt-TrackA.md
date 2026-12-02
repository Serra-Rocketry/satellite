# Track A - Helike II (Satélite)

```mermaid
%%{init: {'themeVariables': { 'ganttFontSize': '24px', 'sectionFontSize': '30px' }}}%%
gantt
    title Desenvolvimento do Satélite
    dateFormat  YYYY-MM-DD
    axisFormat  %b %Y

    section A0 - Biblioteca Compartilhada
    Reconciliar + Naming (A0.1, A0.2) :a0_1, 2026-12-01, 7d
    Componentes #7–#12 + BME280 (A0.3):a0_2, after a0_1, 8d
    MAVLink issue/componente (A0.4)   :a0_3, 2027-01-15, 15d
    CI + Tag v0.1.0 (A0.5, A0.6)      :a0_4, after a0_2, 20d

    section A1 - Migração ESP-IDF (S3)
    Setup PIO espidf + S3 (A1.1, A1.2):a1_1, 2026-12-01, 31d
    Sensores via dev-libraries (A1.3, A1.4):a1_2, after a1_1, 30d
    SPI SD + LoRa (A1.5)              :a1_3, after a1_2, 30d
    Storage SD/LittleFS (A1.7)        :a1_4, after a1_3, 30d
    Loop 5Hz / Watchdog (A1.8, A1.9)  :a1_5, after a1_4, 60d
    Integração + Freeze (A1.10, A1.11):a1_6, after a1_5, 60d

    section A2 - Comunicações (MAVLink 2)
    MAVLink Setup (A2.1, A2.2)        :a2_1, after a1_1, 30d
    Encoder Telemetria (A2.3)         :a2_2, after a2_1, 30d
    Jitter + Airtime (A2.4, A2.5)     :a2_3, after a2_2, 60d
    Downlink + Teste Campo (A2.6, A2.7):a2_4, after a2_3, 60d
    Freeze Protocolo (A2.8)           :a2_5, after a2_4, 30d

        section A3 - Estrutura & SRAB
    CAD + Backplate (A3.1, A3.2)      :a3_1, 2026-10-01, 31d
    Compras + Slot IPRJ (A3.3)        :a3_2, after a3_1, 30d
    Usinagem Frames IPRJ (A3.4)        :a3_3, after a3_2, 30d
    Montagem + SRAB (A3.5, A3.6)      :a3_4, after a3_3, 60d
    Drop Tests (A3.7, A3.8)           :a3_5, after a3_4, 30d
    Teste Ejeção Horizontal (A3.9)    :a3_eject, after a3_5, 15d
    Design Freeze Estrutural (A3.10)  :a3_6, after a3_eject, 15d
section A4 - Compliance & V&V
    Matriz + Plano V&V (A4.1, A4.3)   :a4_1, 2026-11-01, 60d
    Qualificação (Vib/Térm/Choque)   :a4_2, 2027-04-01, 30d
    Mock LRR + Correções (A4.9, A4.10):a4_3, after a4_2, 60d
```