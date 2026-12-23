# Fluxograma Completo de Tarefas — Helike II (LASC 2027)

> Fonte: `Gantt-TrackA/B/C.md`, `Gantt-Marcos.md` e tabela de dependências de `pontos_do_setor.md`.
> Setas = "libera / depende de". Nós destacados (vermelho/amarelo/verde) = críticos, em risco e gates de freeze.

```mermaid
flowchart TD
    %% ============ TRACK A0 — BIBLIOTECA COMPARTILHADA ============
    subgraph SG_A0["📦 A0 — Biblioteca compartilhada (dev-libraries)"]
        A0_1["A0.1 Reconciliar local×origin<br>+ descartar arduino (Dez/26)"]
        A0_2["A0.2 Naming #7–#12<br>+ renomear lsm6ds3 (Dez/26)"]
        A0_3["A0.3 Componentes #7–#12<br>+ BME280 (Dez/26)"]
        A0_4["A0.4 Issue/componente MAVLink<br>(Jan/27)"]
        A0_5["A0.5 CI componentes+exemplos<br>(Jan/27)"]
        A0_6["A0.6 Tag v0.1.0 + pin submódulo<br>(Jan/27)"]
    end

    %% ============ TRACK A1 — MIGRAÇÃO ESP-IDF ============
    subgraph SG_A1["🛰️ A1 — Migração Arduino → ESP-IDF (S3)"]
        A1_1["A1.1 Setup PIO espidf + S3<br>+ Kconfig + submódulo (Dez/26)"]
        A1_2["A1.2 Wrapper logging<br>(Dez/26)"]
        A1_3["A1.3 BME280 via dev-libraries (Dez/26)"]
        A1_4["A1.4 LSM6DS3 via dev-libraries (Dez/26)"]
        A1_5["A1.5 SPI compartilhado<br>MicroSD+RFM95W (Dez/26)"]
        A1_6["A1.6 Driver NEO-M8N (Dez/26)"]
        A1_7["A1.7 MicroSD + fallback LittleFS (Dez/26)"]
        A1_8["A1.8 Loop 5 Hz + Watchdog<br>(Dez/26) · Jitter < 10 ms"]
        A1_9["A1.9 Watchdog TWDT (Jan/27)"]
        A1_10["A1.10 Integração firmware<br>unidade de voo (Fev/27) · 24h sem reboot"]
        A1_11{"A1.11 FREEZE<br>Firmware v2.0 (Mar/27)"}
    end

    A0_1 --> A0_2 --> A0_3
    A0_3 --> A0_5 --> A0_6
    A0_3 --> A1_3 & A1_4 & A1_5 & A1_6
    A1_1 --> A1_2
    A1_1 --> A1_3 & A1_4 & A1_5 & A1_6
    A1_5 --> A1_7
    A1_3 & A1_6 --> A1_8
    A1_8 --> A1_9
    A1_1 -.-> A1_10
    A1_7 & A1_9 --> A1_10
    A1_10 --> A1_11

    %% ============ TRACK A2 — COMUNICAÇÕES ============
    subgraph SG_A2["📡 A2 — Comunicações (MAVLink 2 + LoRa)"]
        A2_1["A2.1 XML dialect<br>HELIKE/ROCKET/DRONE_STATE (Dez/26)"]
        A2_2["A2.2 MAVLink C no ESP-IDF<br>via A0.4 (Dez/26)"]
        A2_3["A2.3 Encoder telemetria (Dez/26)"]
        A2_4["A2.4 Jitter adaptativo<br>anti-colisão (Jan/27)"]
        A2_5["A2.5 Calibração airtime<br>SF/CR (Jan/27) · D2 gate"]
        A2_6["A2.6 Decoder comandos<br>Solo→Sat + ACK (Fev/27)"]
        A2_7["A2.7 Teste campo RSSI/PER (Fev/27) · PER < 5%"]
        A2_8{"A2.8 FREEZE<br>Protocolo (Mar/27)"}
    end

    A2_1 --> A0_4
    A0_4 --> A2_2
    A2_1 --> A2_2
    A1_1 --> A2_2
    A2_1 & A2_2 --> A2_3
    A1_8 --> A2_4
    A2_3 --> A2_5
    A2_3 & A2_5 --> A2_6
    A2_5 --> A2_7
    A2_7 --> A2_8

    %% ============ TRACK A3 — ESTRUTURA / SRAB ============
    subgraph SG_A3["🔧 A3 — Estrutura, SRAB & Frames 1P"]
        A3_1["A3.1 Revisão CAD (Out/26)"]
        A3_2["A3.2 Backplate +<br>circuito AND (Out/26)"]
        A3_3["A3.3 Compras tubos<br>≥3 frames + reserva (Nov/26)"]
        A3_4["A3.4 Usinagem frames IPRJ (Dez/26)"]
        A3_5["A3.5 Montagem estrutura (Jan/27)"]
        A3_6["A3.6 Integração SRAB<br>Asa3 2 asas (Fev/27)"]
        A3_7["A3.7 Drop tests dev (Fev/27)"]
        A3_8["A3.8 Teste ~200 m Asa3 (Fev/27)"]
        A3_9["A3.9 Ejeção horizontal<br>simul. deployer (Fev-Mar/27)"]
        A3_10{"A3.10 FREEZE<br>Estrutural (Mar/27)"}
        A3_11["A3.11 Frames 1P merch<br>pós-freeze (Abr/27)"]
    end

    A3_2 --> A3_3
    A3_3 --> A3_4
    A3_4 --> A3_5
    A3_5 --> A3_6
    A3_6 --> A3_7 & A3_8
    A3_6 --> A3_9
    A1_10 --> A3_9
    A3_9 --> A3_10
    A3_10 --> A3_11

    %% ============ TRACK A4 — COMPLIANCE / V&V ============
    subgraph SG_A4["📋 A4 — Compliance & Qualificação V&V"]
        A4_1["A4.1 Matriz Compliance<br>SCSM (Nov/26)"]
        A4_2["A4.2 Massa/volume PQB §7 (Dez/26)"]
        A4_3["A4.3 Plano V&V (Dez/26)"]
        A4_4["A4.4 Achados abertos report (Dez/26)"]
        A4_5["A4.5 Vibração pós-freeze (Abr/27)"]
        A4_6["A4.6 Térmico pós-freeze (Abr/27)"]
        A4_7["A4.7 Choque pós-freeze (Abr/27)"]
        A4_8["A4.8 Campo link final (Mai/27)"]
        A4_9["A4.9 Mock LRR (Mai/27)"]
        A4_10["A4.10 Correções pós-LRR (Jun/27)"]
        A4_11["A4.11 Investigar nota Design<br>Implementation 2026 (Out-Nov/26)"]
    end

    A3_5 --> A4_2
    A4_1 --> A4_3
    A3_9 & A1_11 --> A4_5 & A4_6 & A4_7
    A4_5 --> A4_8
    A4_1 & A4_5 & A4_6 & A4_7 & A4_8 --> A4_9
    A4_9 --> A4_10

    %% ============ TRACK A5 — GESTÃO DE CONHECIMENTO ============
    subgraph SG_A5["📚 A5 — Conhecimento & Repo"]
        A5_1["A5.1 REFACTOR_PLAN.md (Out/26)"]
        A5_2["A5.2 Dossiê do setor<br>(Nov/26–Fev/27)"]
        A5_3["A5.3 Saneamento repo<br>tags v1/v2 (Dez/26)"]
        A5_4["A5.4 docs/software.md (Fev/27)"]
        A5_5["A5.5 CI produtos + componentes (Jan/27)"]
        A5_6["A5.6 Governança dev-libraries (Jan/27)"]
    end

    A5_1 --> A5_2
    A1_10 --> A5_3 & A5_4
    A1_1 --> A5_5
    A0_5 --> A5_5
    A0_6 --> A5_6

    %% ============ EPIC S — GESTÃO ============
    subgraph SG_S["🧭 Epic S — Gestão & Capacidade"]
        S1["S1 Orçamento bottom-up<br>capacidade (Out-Nov/26)"]
        S2["S2 Acompanhar anúncio<br>8ª edição (contínuo)"]
        S3["S3 Progress Updates ×4<br>TE-PU 20pts (Nov/26)"]
        S4["S4 Oral Presentation (Mar-Mai/27)"]
        S5["S5 Confirmar metas de scoring<br>duplex/Dual-Challenge/bancada (até 20/10)"]
    end

    S2 -.-> S3
    A3_9 -.-> S4

    %% ============ TRACK B — DRONE S&F ============
    subgraph SG_B1["🚁 B1 — Hardware Drone"]
        B1_1["B1.1 Integração ESP32-CAM<br>+ Payload LoRa (Nov/26)"]
        B1_2["B1.2 Antena drone vs.<br>direcional down-looking (Nov/26)"]
    end
    subgraph SG_B2["📶 B2 — Firmware & Protocolo Drone"]
        B2_1["B2.1 ArduPilot companion (Dez/26)"]
        B2_2["B2.2 Bridge MAVLink↔LoRa (Jan/27)"]
        B2_3["B2.3 Comandos missão (Jan/27)"]
        B2_4["B2.4 Heartbeat Drone↔Solo (Jan/27)"]
    end
    subgraph SG_B3["🧭 B3 — Lógica de Missão Drone"]
        B3_1["B3.1 Alvo→centro grid (Fev/27)"]
        B3_2["B3.2 Gerador waypoints NxN (Fev/27)"]
        B3_3["B3.3 Voo GUIDED (Fev/27)"]
        B3_4["B3.4 Trigger câmera GPIO (Fev/27)"]
        B3_5["B3.5 Metadados + RSSI (Mar/27)"]
        B3_6["B3.6 Fail-safe RTL (Mar/27)"]
    end
    subgraph SG_B4["🖥️ B4 — Solo & WebUI"]
        B4_1["B4.1 Gateway pymavlink<br>LoRa→JSON (Jan/27)"]
        B4_2["B4.2 Mapa calor RSSI (Fev/27)"]
        B4_3["B4.3 UI comandos missão (Fev/27)"]
    end
    subgraph SG_B5["🧪 B5 — V&V Drone"]
        B5_1["B5.1 Testes bancada (Mar/27)"]
        B5_2["B5.2 Voo manual assistido (Abr/27)"]
        B5_3["B5.3 Voo grid autônomo (Mai/27)"]
        B5_4["B5.4 Integração Sat→Drone→Solo (Mai/27)"]
        B5_5{"B5.5 FREEZE<br>Drone (Mai/27)"}
    end

    B1_1 --> B1_2
    B1_2 --> B2_1
    B2_1 --> B2_2
    B2_2 --> B2_3 & B2_4
    B2_2 --> B4_1
    B2_3 --> B3_1
    B3_1 --> B3_2
    B3_2 --> B3_3
    B3_3 --> B3_4
    B3_4 --> B3_5
    B3_3 --> B3_6
    B4_1 --> B4_2 & B4_3
    B5_1 --> B5_2 --> B5_3
    B5_3 & A4_8 --> B5_4
    B5_4 --> B5_5

    %% ============ TRACK C — PRODUÇÃO / DOCS ============
    subgraph SG_C1["📄 C1 — Mission Report v2"]
        C1_1["C1.1 Matriz gaps×auditoria (Nov/26)"]
        C1_2["C1.2 Análise materiais (Dez/26)"]
        C1_3["C1.3 Conclusions + Future Work (Fev/27)"]
        C1_4["C1.4 Gestão/time + organograma (Jan/27)"]
        C1_5["C1.5 Figuras dashboards (Mar/27)"]
        C1_6["C1.6 Tabelas + formatação (Abr/27)"]
        C1_7["C1.7 MR v2 Draft Jun/ Final Jul"]
    end
    subgraph SG_C2["🎨 C2 — Mission Patch & Identidade"]
        C2_1["C2.1 Brief (Nov/26)"]
        C2_2["C2.2 Iterações + validação<br>não-membros (Dez/26–Fev/27)"]
        C2_3["C2.3 Variantes + exports (Mar/27)"]
        C2_4["C2.4 Mockups patch/camisa (Abr/27)"]
    end
    subgraph SG_C3["🎥 C3 — Pitch Video"]
        C3_1["C3.1 Roteiro PT + legenda EN (Abr/27)"]
        C3_2["C3.2 Gravação/edição (Jun/27)"]
        C3_3["C3.3 Versão final (Jul/27)"]
    end
    subgraph SG_C6["🛠️ C6 — Frames 1P Merch"]
        C6_1["C6.1 Planejamento lote (Out/26)"]
        C6_2["C6.2 Custeio unitário×preço (Dez/26)"]
        C6_3["C6.3 Produção lote IPRJ (Dez/26)"]
        C6_4["C6.4 QA + embalagem (Jan/27)"]
    end

    A4_4 --> C1_1
    A3_6 --> C1_2
    C1_1 --> C1_3
    A5_2 --> C1_4
    A4_8 --> C1_5
    C1_5 --> C1_6
    A4_10 & S2 --> C1_7
    C2_1 --> C2_2 --> C2_3 --> C2_4
    A3_9 --> C3_1 --> C3_2 --> C3_3
    A3_1 --> C6_1 --> C6_2
    A3_4 --> C6_3 --> C6_4

    %% ============ MARCOS (MILESTONES) ============
    M_ALPHA["🚩 Alpha<br>20/12/26"]
    M_BETA["🚩 Beta<br>31/01/27"]
    M_INT["🚩 Integration<br>28/02/27"]
    M_FREEZE{"🚩 DESIGN FREEZE<br>Construction Complete<br>31/03/27"}
    M_VV["🚩 Qualificação V&V<br>30/04/27"]
    M_LRR["🚩 LRR<br>31/05/27"]
    M_MR["🚩 MR Finalizado<br>15/07/27"]
    M_LASC{"🚀 LASC 2027<br>Set/27"}

    A0_3 & A1_8 & A2_3 & A3_4 --> M_ALPHA
    M_ALPHA --> M_BETA --> M_INT --> M_FREEZE
    A1_11 & A2_8 & A3_10 --> M_FREEZE
    M_FREEZE --> A4_5 & A4_6 & A4_7 & A3_11
    A4_5 & A4_6 & A4_7 --> M_VV
    M_VV --> A4_8 --> M_LRR
    B5_5 --> M_LRR
    M_LRR --> A4_10
    A4_10 & C1_6 & C1_7 --> M_MR
    M_MR --> M_LASC

    %% ============ ESTILOS ============
    classDef freeze fill:#fecdd3,stroke:#e11d48,stroke-width:2px,color:#4c0519
    classDef milestone fill:#fef3c7,stroke:#d97706,stroke-width:2px,color:#451a03
    classDef launch fill:#bbf7d0,stroke:#16a34a,stroke-width:3px,color:#052e16
    classDef task fill:#e0f2fe,stroke:#0284c7

    class A1_11,A2_8,A3_10,B5_5,M_FREEZE freeze
    class M_ALPHA,M_BETA,M_INT,M_VV,M_LRR,M_MR milestone
    class M_LASC launch
    class A0_1,A0_2,A0_3,A0_4,A0_5,A0_6,A1_1,A1_2,A1_3,A1_4,A1_5,A1_6,A1_7,A1_8,A1_9,A1_10,A2_1,A2_2,A2_3,A2_4,A2_5,A2_6,A2_7,A3_1,A3_2,A3_3,A3_4,A3_5,A3_6,A3_7,A3_8,A3_9,A3_11,A4_1,A4_2,A4_3,A4_4,A4_5,A4_6,A4_7,A4_8,A4_9,A4_10,A4_11,A5_1,A5_2,A5_3,A5_4,A5_5,A5_6,S1,S2,S3,S4,S5,B1_1,B1_2,B2_1,B2_2,B2_3,B2_4,B3_1,B3_2,B3_3,B3_4,B3_5,B3_6,B4_1,B4_2,B4_3,B5_1,B5_2,B5_3,B5_4,C1_1,C1_2,C1_3,C1_4,C1_5,C1_6,C1_7,C2_1,C2_2,C2_3,C2_4,C3_1,C3_2,C3_3,C6_1,C6_2,C6_3,C6_4 task
```

## Caminho crítico (resumo)

```
Out/26:  A3.1-A3.2, A5.1 (A1.1 re-baseada p/ Dez/26) ─┐
Dez/26:  A0.1-A0.3, A1.1-A1.8, A2.1-A2.3, A3.4 ──────┴──► 🚩Alpha (componentes + baseline)
                                                              │
Jan/27:  A0.4-A0.6, A1.9, A2.4-A2.5, B2 ──► Fev/27: A1.10, A2.6-A2.7, A3.6-A3.9, B3 🚩Integration
                                          │
Mar/27:  A1.11 + A2.8 + A3.10 ────────────► 🚩DESIGN FREEZE (31/03)
                                          │
Abr/27:  A4.5-A4.7 (vibração/térmico/choque) + A3.11, C3.1
Mai/27:  A4.8 → A4.9, B5.3-B5.5 🚩LRR + Freeze Drone
Jun/27:  A4.10, C3.2
Jul/27:  C1.7 (MR final) 🚩15/07
Ago/27:  Logística
Set/27:  🚀 LASC 2027
```

## Gates de decisão embutidos no fluxo

| Gate | Onde | Condição para avançar |
|---|---|---|
| **D2 — taxa TX/SF/CR** | libera A2.4/A2.5 (Jan/27) | TX base **1 Hz nos 3 nós** já decidida (loop local 5 Hz); recalcular airtime SF/CR antes de iniciar; até lá SF7/CR 4/5 e 1 Hz |
| **Kickoff (30/11/26)** | libera A4.1 + compras A3.3 | 5 revisões anteriores fechadas + S1 (capacidade ≤ 0,8) confirmado |
| **Freeze (31/03/27)** | libera apenas V&V + merch | Satélite construído — se atrasar: reduzir escopo (Helike I **não** é fallback: hardware mudou) |
| **B5.4** | precisa A4.8 (link final validado) | 3 nós sat→drone→solo visíveis |
| **S3/PUs ×4** | dependem de S2 | Datas oficiais da 8ª edição confirmadas |
