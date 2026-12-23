# Plano V&V — Helike II (A4.3)

> Sub-issue do EPIC #16. Escrito em 03/12/2026, derivado da matriz de
> compliance (`matriz-compliance-helike-ii.md`) e do skill `test-engineer`
> (`.opencode/skills/test-engineer/SKILL.md`). Regra: **nenhum requisito é
> "verificado" sem evidência anexada à issue/PR** (AGENTS.md §5.7).

## 1. Escopo e objetos de teste

- **Unidade de voo (1P):** eletrônica + frame Al 6060 + backplate + SRAB.
- **Software:** firmware ESP-IDF/FreeRTOS (loop 5 Hz) + gateway de solo.
- **Caminho crítico:** link LoRa/MAVLink (foi a maior perda de 2026).
- **Fonte de requisitos:** matriz A4.1 (SCSM Ed. 7 R2) — colunas Método/Evidência
  deste plano rastreiam cada linha da matriz.

## 2. Pirâmide de testes

```
            /\   Ambiental (vibração/térmico/choque) — pós-freeze, unidade de voo
           /  \
          /____\  Campo (RSSI×distância, PER, ejeção horizontal)
         /      \
        /________\  HIL/bancada (S3 + periféricos; falhas injetadas)
       /          \
      /____________\  Componente ESP-IDF (Unity TEST_CASE, no CI)
     /              \
    /________________\  Host (lógica pura, Unity nativo; sem hardware)
   /                  \
  /____________________\  Simulação (RocketPy, Monte Carlo N≥1000, MC SRAB)
```

## 3. Campanhas por gate

| Gate | Campanha | Casos | Saída |
|---|---|---|---|
| Alpha (20/12/26) | Componentes + baseline | TC-100..109, TC-200..205 | baseline compilando, exemplos ok |
| Beta (31/01/27) | Firmware core + link em bancada | TC-300..312, TC-400..403 | jitter medido, PER em bancada |
| Integration (28/02/27) | Satélite integrado + drone | TC-500..503 | 24 h sem reboot/WDT |
| **Design Freeze (31/03/27)** | Revisão de evidência | matriz completa | status `V`→verificado |
| V&V (30/04/27) | **Ambiental na unidade de voo** | TC-600..602 | sem dano; estável; boot ok |
| LRR (31/05/27) | Mock LRR + campo final | TC-603, TC-604 | sem pendências críticas |

## 4. Casos de teste e rastreabilidade

Formato do caso: template do skill `test-engineer` (Módulo/Prioridade/Pré-
condições/Passos/Resultado esperado/Evidência). Prioridade: `C`=Critical,
`M`=Major, `m`=Minor.

### 4.1 Simulação (valida requisitos GEN/PQB/REC por análise)

| ID | Caso | Requisito | Critério de aceite | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-100 | Trajetória de voo 2027 (RocketPy) + massa/CG do 1P | PQB 7.1.2/7.1.5, REC 10.1.5b | massa 200–250 g; CG ≤ 1 cm; deploy ≤ 1.500 m AGL | CSV + relatório | A4.2, A3.9 |
| TC-101 | Monte Carlo SRAB **N ≥ 1000** (corrige achado #5 do MR) | STR 8.2.3, MR | 13,33 m/s nominal com sensibilidade declarada (P95/max) | CSV MC | C1.5 |
| TC-102 | Vetores do Helike I como regressão: vz/EMA (α=0.4) e validação de faixas (30–120 kPa, \|vz\|<200 m/s, <20 g). **Vetor de apogeu excluído** (03/12/26): o satélite só é ativado após o apogeu do foguete, em descida — detecção de apogeu é papel da aviônica (`flight-computer`), não do satélite | SAT 1.1.2 | regressão passa idêntica | log Unity (CI `host-tests-native`) | A1.1–A1.8 |

### 4.2 Host (lógica pura, Unity nativo)

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-200 | Estado de descida: vz/EMA monotônico negativo, latch de fase DESCENT (bordas: NaN/Inf, dt=0) | — | só entra em DESCENT com vz < 0 consistente; ignora inválidos | log Unity (CI `host-tests-native`) | A1.8 |
| TC-201 | Validação de faixas dos sensores (NaN/Inf/range) | — | descarta amostra inválida, mantém último válido | log Unity (CI `host-tests-native`) | A1.3/A1.4 |
| TC-202 | Codificador/decodificador MAVLink (pacote válido/inválido/truncado) | SAT 1.1.2, ECS 9.2.3 | round-trip byte-a-byte; lixo descartado | log Unity | A2.2–A2.3, A2.6 |
| TC-203 | Encoder de telemetria → MAVLink 2 (`HELIKE_STATE`, `ROCKET_STATE`, `DRONE_STATE`) | ECS 9.2.3 | frames válidos e decodificados pelo pymavlink/GS; sem CSV legado; payloads 48/46/41 B | log/decodificação | A2.1–A2.3 |

### 4.3 Componente ESP-IDF (no CI)

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-300..305 | Drivers: BME280, BMP280/390, LSM6DS3 (D11), NEO-M8N, RFM95W (RegVersion), MicroSD/LittleFS | SAT 1.1.2, GEN 4.2 | leitura válida; erro tratado (`esp_err_t`) | log CI | A0.3, A1.3–A1.6 |
| TC-306 | SPI compartilhado (SD + RFM95W): transações atômicas | — | sem corrupção sob tráfego concorrente | log CI | A1.5 |

### 4.4 HIL/bancada (procedimento + wiring + aceite documentados)

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-400 | **Loop 5 Hz**: jitter e tempo por iteração | — | jitter < 10 ms por ≥ 1 h | log timestamped | A1.8 |
| TC-401 | Watchdog TWDT: reset correto em travamento | — | recupera e loga causa | log | A1.9 |
| TC-402 | **Falhas injetadas**: sensor off, SD ausente, rádio mudo, brownout | GEN 4.2, ECS 9.1 | degradação segura; último valor válido; sem hang | log/procedimento | A1.x |
| TC-403 | Soak 24 h (sem reboot/WDOG) + energia: **≥ 4 h ligado** | GEN 4.3.1, ECS 9.1.3 | 24 h ok; corrente dentro do orçamento | log corrente/soak | A1.10 |
| TC-404 | Kill switches ×2 + RBF pin + master switch | SAF 3.3.6, PQB 7.1.9–11, ECS 9.1.5 | satélite 100% offline com pin/switches; liga ao remover RBF | foto+multímetro+log | A3.2 |
| TC-405 | SRAB: acionamento servo-free por ejeção (bench) | SAF 3.3.5, REC | asas deployam consistentemente | vídeo/foto | A3.6 |

### 4.5 Campo

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-500 | **RSSI × distância + PER** (do Caminho crítico) | ECS 9.2.3 | **PER < 5%** até o alcance projetado | CSV RSSI/PER | A2.7 |
| TC-501 | Airtime/duty cycle com TX 1 Hz nos 3 nós em SF7/CR 4/5 (D2: recalcular SF/CR antes de A2.4/A2.5) | ECS 9.2.5 | pacote cabe na janela de 1 s; 3 nós em slots sem colisão (bench/simulação); referência D13: frames 60/58/53 B ≈ 328,5 ms/s (~33%) | log airtime | D2, A2.4–A2.5 |
| TC-502 | Downlink de comandos Solo→Satélite + ACK | D1, ECS 9.2.3 | comando executado e confirmado < 5 s | log 2 nós | A2.6 |
| TC-503 | **Ejeção horizontal (simulador de deployer)**: V_ej, T_ej, T_ant, T_init, integridade | REC 10.1.5b/10.1.6, GEN 4.1.4 | ≤ 20 g; deploy ≤ 1.500 m extrapolado; sem dano | relatório | A3.9 |
| TC-504 | Drop tests de desenvolvimento (3 quedas válidas) | STR 8.1.1 | descida autorrotativa nominal | vídeo/CSV | A3.7 |
| TC-505 | Teste ~200 m (Asa3, 2 asas) — fecha achado #8 do MR | STR 8.1.1 | executado/documentado | relatório | A3.8 |
| TC-506 | Mapeamento RSSI/SNR do drone: RX dedicado + Yagi down-looking; satélite primário; foguete secundário | ECS 9.2.3, D12 | pacotes válidos com RSSI/SNR; piso de ruído com motores; satélite priorizado em slots; mapa reproduzível | log SD/CSV + atitude/GPS | B1.2, B3.5, B5.1, B5.3 |

### 4.6 Ambiental (pós-freeze, unidade de voo — A4.5–A4.7)

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-600 | Vibração | GEN 4.1.4 | sem dano; telemetria ok pós-teste | relatório+foto | A4.5 |
| TC-601 | Térmico (faixa operacional) | — | estável, sem reset | log temperatura | A4.6 |
| TC-602 | Choque | GEN 4.1.4 | sem dano; boot ok | relatório+foto | A4.7 |

### 4.7 LRR

| ID | Caso | Requisito | Critério | Evidência | Tarefa |
|---|---|---|---|---|---|
| TC-603 | **Mock LRR** (checklist SCSM/RCSM completo) | GEN 4.4 | sem pendências críticas (vermelho) | checklist assinado | A4.9 |
| TC-604 | Campo final (link na unidade de voo) | ECS 9.2.3 | PER < 5% com satélite real | log | A4.8 |

## 5. Métricas de sucesso agregadas

- **Jitter do loop 5 Hz < 10 ms** (TC-400).
- **PER < 5%** em campo (TC-500/604) — a métrica que falhou em 2026.
- **24 h sem reboot/WDT** na integração (TC-403).
- **Massa 200–250 g e CG ≤ 1 cm** comprovados (TC-100/A4.2).
- **≥ 10 modos de falha no FMECA** com crítica ≤ 3 antes do LRR (achado do SCSM Ed. 7).

## 6. Regras

1. Pós-freeze: qualquer correção **re-executa o teste afetado** e atualiza a matriz (§5.7).
2. Evidência anexada à issue/PR correspondente (log/CSV/foto/relatório).
3. Falha de teste `C` bloqueia o gate; `M` requer justificativa registrada.
4. Vetores do Helike I (apogeu, vz/EMA, faixas) rodam como regressão em todo gate de firmware.
