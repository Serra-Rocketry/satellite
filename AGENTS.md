# AGENTS.md — Helike II (LASC 2027)

> Instruções para agentes de código (opencode) que trabalham neste repositório.
> Leia antes de editar firmware, documentação, issues ou o board.
> Documentação e comentários em **PT-BR**; identificadores de código em inglês.

## 0. Mapa rápido

| Preciso de... | Seção |
|---|---|
| Entender a missão e o que o Helike I representou | §1 |
| Arquitetura, decisões e cronograma do Helike II | §2 |
| Branches, commits, submódulo e build | §3 |
| Convenções de código | §4 |
| **Revisão de código, design, docs e V&V** | **§5** |
| **Gerenciamento de projeto (GitHub Projects, issues, milestones)** | **§6** |
| Riscos, gates e caminho crítico | §7 |
| Regras para agentes | §8 |

---

## 1. Contexto da missão

### 1.1 O projeto

Serra Rocketry, setor de **Payload**. Este repositório é o subsistema de satélite.
O foguete (aviônica) vive em `flight-computer`; os drivers e bibliotecas
compartilhadas vivem em `dev-libraries`. Os produtos são repositórios separados
e consomem `dev-libraries` por **submódulo pinado**.

### 1.2 Helike I (#213, LASC 2026) — o que foi e o que representa

- **Hardware:** PocketQube em **ESP32-C3 Super Mini** (single-core RISC-V, 400 KB RAM),
  BME280 (I2C 0x76), ICM-20602 (I2C 0x69), GPS NEO-8M (UART 9600),
  RFM95W 915 MHz (SPI), MicroSD + LittleFS.
- **Firmware:** Arduino, loop único a **5 Hz**, CSV de 18 campos + terminador `#`,
  `lib/calc/` header-only (`VerticalVelocity` com EMA α=0.4, `ApogeeDetection`,
  `DataValidation`), testes nativos Unity (`pio test -e native`).
- **Comunicação:** LoRa 915 MHz, SF7, BW 125 kHz, CR 4/5, sync word `0xF3`.
- **O que funcionou:** o **SRAB** (Asa3, 2 asas) foi o grande trunfo — simulação,
  calibração com testes reais e Monte Carlo em nível profissional.
- **O que falhou:** o **operacional**, sobretudo o link LoRa — airtime no limite
  da janela de 5 Hz, colisão com os pacotes do foguete e consequente falha da
  missão secundária.
- **Mission Report:** tecnicamente forte, porém **desequilibrado** — provou o
  SRAB com maestria, mas não provou com o mesmo rigor a aviônica, os materiais,
  os testes de vibração/choque e a gestão/time. O Design Implementation e o
  mission patch ficaram abaixo do esperado; o pitch video foi bom, mas tardio;
  faltou divulgação interna do Helike II.
- **Estado:** congelado em `helike-i`, tags `helike-i/eol` e `v2.0.0`
  (Release v2.0.0). **Não é fallback do Helike II**: o hardware mudou.

> Regra: o Helike I é **referência histórica e fonte de vetores de teste**
> (apogeu, vz/EMA, validação de faixas), não base de código a ser reaproveitada.

### 1.3 Helike II — objetivos

- Competir na **LASC 2027** (8ª edição, estimada em **Set/2027**).
- Uma missão do setor: **satélite Helike II**. O **drone S&F** é ferramenta do
  setor / missão secundária do Helike — **não** é uma segunda missão da LASC (D3).
- Reescrever o firmware do zero em **ESP-IDF/FreeRTOS** sobre **ESP32-S3**.
- Corrigir o caminho crítico do Helike I: **link de comunicação**.
- Elevar o Mission Report a uma cobertura equilibrada de todo o satélite.
- Antecipar patch, pitch e divulgação.

---

## 2. Arquitetura e planejamento do Helike II

### 2.1 Arquitetura revisada (01/12/2026)

| Item | Decisão |
|---|---|
| MCU | **ESP32-S3 (S3FH4R2)** — dual-core Xtensa LX7 @ 240 MHz, 512 KB SRAM, 2 MB PSRAM quad, 4 MB flash |
| Firmware | **ESP-IDF/FreeRTOS**, sem Arduino; reescrita do zero |
| Build | **PlatformIO `framework = espidf`** no Alpha; `idf.py` no produto |
| Sensores | GPS **NEO-M8N**; **BME280** (satélite, higrômetro obrigatório); **BMP280/BMP390** (foguete); IMU **LSM6DS3** (D11); rádio **RFM95W** |
| Storage | **MicroSD primário + fallback LittleFS** (D9, revê ADR-003) |
| Comunicação | **MAVLink 2 sobre LoRa**; dialect XML como fonte única (`HELIKE_STATE`/`ROCKET_STATE`/`DRONE_STATE`, D13); **TX base 1 Hz nos 3 nós** com loop local em 5 Hz (D2) |
| Bibliotecas | `dev-libraries` via **submódulo pinado**; componentes ESP-IDF puros |
| Repositórios | `satellite` + `flight-computer` (produtos) e `dev-libraries` (compartilhado) |

### 2.2 Decisões (D1–D13)

| ID | Tema | Status |
|---|---|---|
| D1 | Downlink de comandos Solo→Satélite | **Entra no MVP** (A2.6) |
| D2 | Taxa de TX, SF e CR | **TX base 1 Hz nos 3 nós** (satélite, foguete e drone; loop local 5 Hz, 21/12/26); SF/CR a recalcular antes de A2.4/A2.5 (Jan/27); manter SF7/CR 4/5 até lá |
| D3 | Papel do drone | **Ferramenta do setor / missão secundária**; não é 2ª missão da LASC |
| D4 | Data do Mission Report e PUs | **Sem data** (8ª edição não anunciada); planejar cenário antecipado |
| D5 | Frames 1P | Meta ≥ 3 frames até Dez/26; lote de merch em Abr/27 indefinido |
| D6 | MCU | **ESP32-S3 (S3FH4R2)** |
| D7 | Build | **PlatformIO `espidf`** no Alpha; `idf.py` no produto |
| D8 | Onde vive o MAVLink | Dialect nasce no satélite; componente em `dev-libraries` depois |
| D9 | Storage | **MicroSD primário + fallback LittleFS** |
| D10 | Naming | Seguir issues #7–#12 (`<modelo>/`); renomear `sensor_lsm6ds3` → `lsm6ds3` |
| D11 | IMU | **LSM6DS3** substitui o ICM-20602 (12/12/26) |
| D12 | RF do drone | **2 LoRa**: link GS (transceptor + omni) e mapeamento (RX-only + Yagi de discos down-looking); satélite primário, foguete secundário (21/12/26) |
| D13 | Dialect MAVLink | **Uma mensagem por nó**: `HELIKE_STATE` (42100), `ROCKET_STATE` (42101), `DRONE_STATE` (42102), IDs provisórios; `compid=1`; XML em `protocol/helike.xml` (23/12/26) |

### 2.3 Cronograma e milestones

| Data | Marco |
|---|---|
| 29/09/26 | 1ª Revisão — mapeamento |
| 13/10/26 | 2ª Revisão — escopo |
| 20/10/26 | 3ª Revisão — marcos críticos |
| 27/10/26 | 4ª Revisão — Gantt/rede |
| 03/11/26 | 5ª Revisão — validação final |
| 30/11/26 | Kickoff |
| 20/12/26 | **Alpha** — componentes ESP-IDF + baseline |
| 31/01/27 | **Beta** — firmware core + drone em bancada |
| 28/02/27 | **Integration** — satélite integrado |
| **31/03/27** | **Design Freeze / Construction Complete** |
| 30/04/27 | **Qualificação V&V** (vibração, térmico, choque) |
| 31/05/27 | **LRR** + freeze do drone |
| 15/07/27 | **Mission Report finalizado** |
| Set/27 | **LASC 2027** |

> **Alpha (20/12/26)** é checkpoint virtual (HAL + mocks + host tests + loop
> 5 Hz em QEMU). Tarefas com alvo **31/12/26** são fechamento de dezembro e não
> bloqueiam o checkpoint; ver `docs/planning/pontos_do_setor.md`.

### 2.4 Tracks e EPICs (issues #12–#27)

| Track | EPICs | Issues |
|---|---|---|
| A — Satélite | A0 `dev-libraries`, A1 migração ESP-IDF, A2 comunicações, A3 estrutura/SRAB, A4 compliance/V&V, A5 conhecimento/repo | #12–#17 |
| B — Drone S&F | B1 hardware, B2 firmware/protocolo, B3 lógica de missão, B4 solo/WebUI, B5 V&V | #18–#22 |
| C — Produção/Docs | C1 Mission Report v2, C2 mission patch, C3 pitch video, C6 frames 1P | #23–#26 |
| S — Gestão | capacidade, PUs, apresentação, confirmação de requisitos | #27 |

As tarefas (`A0.1`…`S5`) são **sub-issues dos EPICs #12–#27**; o corpo do EPIC
mantém um índice com links. O status vive nas sub-issues/board.
Detalhes, dependências e critérios de sucesso: `docs/planning/pontos_do_setor.md`.

---

## 3. Repositório, branches e build

### 3.1 Remotes e branches

- `upstream` = `Serra-Rocketry/satellite` (canônico, público).
- `origin` = `ViniciusCMB/satellite` (fork pessoal).
- `main` = default; índice das missões + `docs/planning/`.
- `dev` = desenvolvimento do Helike II (feature branches saem daqui).
- `helike-i` = Helike I **congelado** (EOL) — não desenvolver.
- `sr-coutinho` = SR-Coutinho #261 **congelado** (EOL) — não desenvolver.

Fluxo: `feature/*` → PR → `dev` → PR → `main`.
Nunca faça push direto em `main` nem altere `helike-i`/`sr-coutinho`
sem pedido explícito de correção de arquivo.

### 3.2 Commits

Conventional Commits, mensagens curtas em PT-BR, escopo quando útil:

```
feat(fw): adiciona driver BME280 no componente
fix(comms): corrige cálculo de airtime em SF7
docs(planning): atualiza matriz de riscos
chore(repo): pina submódulo dev-libraries em v0.1.0
ci: adiciona build dos exemplos do dev-libraries
```

### 3.3 Submódulo `dev-libraries`

- Consumido em `external/dev-libraries` (pinado por commit/tag).
- Componentes ESP-IDF puros em `embedded/components/<modelo>/`.
- Exemplos de bancada em `embedded/examples/test_<modelo>/`.
- Não editar o submódulo diretamente para "resolver" algo do produto:
  abra issue/PR no `dev-libraries` e atualize o pin.
- CI canário deve detectar drift entre produto e biblioteca.

### 3.4 Build e testes

**Helike II (a partir de A1.1):** projeto em `firmware/` (PlatformIO
`framework = espidf`, env `helike_s3`), alvo ESP32-S3 (S3FH4R2),
`board_build.flash_size = 4MB`, PSRAM quad 2 MB e console USB Serial/JTAG em
`sdkconfig.defaults`. Inicialize o submódulo antes do primeiro build:

```bash
git submodule update --init --recursive
pio run -d firmware -e helike_s3
pio run -d firmware -e helike_s3 -t upload --upload-port /dev/ttyACM0
pio device monitor -d firmware -p /dev/ttyACM0 -b 115200
pio test -d firmware -e native        # testes de host (Unity)
firmware/tools/run_qemu_baseline.sh   # loop 5 Hz no QEMU (perfil qemu_s3)
```

**CI:** `.github/workflows/firmware-ci.yml` roda em PRs/pushes para `dev`/`main`,
executa testes de host (`host-tests`), baseline 5 Hz em QEMU (`qemu-baseline`),
compila `helike_s3`, executa `pio check` e publica `firmware.bin`/`firmware.elf`
e os logs de evidência por 14 dias. O job `drift-canary` compara o pin do submódulo com a última tag do
`dev-libraries` (cron semanal e `workflow_dispatch`).

**`dev-libraries`:**

```bash
pio run -d embedded/examples/test_bme280
pio run -d embedded/examples/test_neo_m8n
```

**Helike I (histórico, somente no branch `helike-i`):**

```bash
pio run -e helike_esp32c3
pio run -e helike_esp32c3 -t upload --upload-port /dev/ttyACM0
pio test -e native          # Unity: test_vz, test_apogee, test_validation
pio device monitor -b 115200
```

### 3.5 Pinout

O pinout do Helike II **ainda não está fechado** (A1.1/A3.1). Restrições do S3:

- GPIO19/20 são **USB D-/D+**; não usar como GPIO comum.
- Pinos de strapping: GPIO0, 3, 45, 46 — cuidado no boot.
- Console padrão: **USB Serial/JTAG**.
- PSRAM quad e flash de 4 MB precisam estar corretos no `sdkconfig`.
- O pinout do Helike I está em `helike-i:docs/hardware.md` (referência histórica).

---

## 4. Convenções de código

- **Linguagem:** C/C++ para ESP-IDF; FreeRTOS; **sem Arduino** no Helike II.
- **Memória:** prefira alocação estática; evite `new`/`malloc` em caminho crítico.
- **Nomenclatura:** `snake_case` para funções/variáveis, `PascalCase` para classes,
  `SCREAMING_SNAKE_CASE` para constantes/macros, `_snake_case` para membros privados.
- **Comentários/docs:** PT-BR; Doxygen em APIs públicas.
- **Erros:** sempre valide retornos (`esp_err_t`, `ESP_OK`), nunca ignore falhas de
  sensor/rádio. Use `esp_log` com TAG do módulo.
- **Sensores:** valide NaN/Inf e faixas físicas antes de propagar; em falha, use
  último valor válido e registre o erro.
- **Tempo:** loop de 5 Hz no satélite; transmissão de rádio a 1 Hz nos 3 nós (D2); meça jitter e mantenha < 10 ms.
- **Sem números mágicos:** centralize em `config.h`/Kconfig.
- **Sem segredos:** o repositório é público. Não commitar chaves, tokens,
  transcrições internas cruas ou dados sensíveis.

---

## 5. Revisão

Esta seção define **quando e como revisar**. Use as skills locais quando o
trabalho casar com a descrição.

### 5.1 Skills de revisão disponíveis

| Skill | Use para |
|---|---|
| `code-reviewer` | Revisão de PR de firmware safety-critical (C/C++), memória, timing, fault tolerance |
| `embedded-architect` | Decisões de arquitetura, fronteiras de módulo, orçamento de RAM/flash, concorrência |
| `test-engineer` | Plano de testes, unit tests, HIL, simulação, evidência de V&V |
| `documentation-specialist` | README, CHANGELOG, ADRs, docs de arquitetura e protocolo |
| `firmware-developer` | Implementação de drivers/módulos e correções |
| `receiver-lora` | Compatibilidade do receptor de solo, parsing e parâmetros LoRa |

### 5.2 Tipos de revisão

1. **Code review (PR):** obrigatório antes de merge em `dev`/`main`.
2. **Design review:** antes de fechar arquitetura, pinout, protocolo e storage.
3. **Documentation review:** antes de release, freeze e entrega do MR.
4. **Test/V&V review:** antes de declarar um requisito verificado.
5. **Release/freeze review:** antes de tag e antes de cada gate (Alpha…LRR).

### 5.3 Code review — severidade

| Nível | Exemplos | Ação |
|---|---|---|
| **Critical** | corrupção de memória, race, UB, lógica de evento sem guarda, violação de timing | **bloqueia merge** |
| **Major** | erro não tratado, leak, abstração ruim, >20% do orçamento | request changes |
| **Minor** | estilo, doc, otimização não crítica | approve com comentários |

Checklist mínimo (detalhe em `.opencode/skills/code-reviewer/SKILL.md`):

- [ ] Loops limitados; sem null deref, overrun, overflow, variável não inicializada.
- [ ] Retornos de sensor/rádio/FS verificados; falhas degradam com segurança.
- [ ] NaN/Inf e faixas validadas antes de cálculo/detecção.
- [ ] Watchdog alimentado; nenhuma operação bloqueante no loop.
- [ ] Sem alocação dinâmica em caminho crítico.
- [ ] Parâmetros LoRa compatíveis com o receptor (915 MHz, `0xF3`, SF7, BW125, CR4/5, CRC on).
- [ ] Testes cobrindo bordas e injeção de falha; evidência anexada.
- [ ] Docs/CHANGELOG atualizados quando o comportamento muda.

### 5.4 Gates de PR

Um PR só entra em `dev` quando:

- compila para o alvo (quando houver firmware);
- lint/format e testes nativos passam;
- não há item Critical aberto;
- documentação/CHANGELOG e ADR (se aplicável) atualizados;
- submódulo pinado, sem drift silencioso;
- issue/board atualizados.

### 5.5 Design reviews e gates de projeto

| Gate | O que valida |
|---|---|
| 5 revisões (Set–Nov/26) | escopo, marcos, Gantt, rede de dependências, insumos |
| Kickoff (30/11/26) | `REFACTOR_PLAN`, compras, matriz de compliance, capacidade ≤ 0,8 |
| Alpha (20/12/26) | componentes + baseline, logging, loop 5 Hz, LoRa/MAVLink básico |
| Beta (31/01/27) | firmware core estável; drone em bancada |
| Integration (28/02/27) | satélite integrado + testes de desenvolvimento |
| **Design Freeze (31/03/27)** | satélite construído; congela firmware/protocolo/estrutura |
| V&V (30/04/27) | vibração, térmico, choque na unidade de voo |
| LRR (31/05/27) | prontidão para lançamento; freeze do drone |

**Regra do freeze:** depois de 31/03/27 só entram V&V e merch. Mudança de
feature exige justificativa, atualização dos docs de planejamento e novo teste.

### 5.6 ADRs

- Crie ADR para decisão difícil de reverter (arquitetura, storage, protocolo, build).
- Template: Contexto → Decisão → Consequências → Alternativas.
- Status: `Proposed` / `Accepted` / `Superseded` / `Deprecated`.
- Ao substituir, referencie `Supersedes`/`Superseded by`.
- **Pendência conhecida:** existem dois `ADR-003` (LittleFS-only e TinyGPSPlus) e
  o D9 do Helike II revê o LittleFS-only. Resolver a numeração/status no Helike II.

### 5.7 V&V e compliance

- Matriz de compliance: requisito SCSM → solução → método de verificação → evidência.
- Cada requisito precisa de método (teste/análise/inspeção) e evidência rastreável.
- Evidência = log, CSV, foto, relatório de bancada ou resultado de simulação.
- Não declarar "verificado" sem evidência anexada à issue/PR.
- Após qualquer correção pós-freeze, re-executar o teste afetado e atualizar a matriz.

### 5.8 Revisão de documentação

- README/CHANGELOG/ADRs refletem o estado real do branch.
- Diagramas Mermaid devem renderizar no GitHub.
- Não copiar transcrições internas cruas para o repo público.
- Ao mudar decisão (D#), atualize `pontos_do_setor.md`, os Gantts e o board.

---

## 6. Gerenciamento de projeto

### 6.1 Fontes de verdade

1. `docs/planning/pontos_do_setor.md` — decisões, EPICs, tarefas, riscos, cronograma.
2. `docs/planning/Gantt-*.md` e `Fluxograma-Tarefas.md` — datas, dependências, caminho crítico.
3. **GitHub Project #1** — execução (status, prioridade, alvo).
4. **Issues #12–#27** — EPICs (escopo e critério de sucesso).
5. **Sub-issues dos EPICs** — tarefas `A0.1`…`S5` (status e evidência).
6. `docs/planning/conversa_google_AI_keypoints.md` — referência técnica de airtime/MAVLink.

Se escopo/datas do doc e o board divergirem, **o doc de planejamento vence**
até ser atualizado; o status de execução vive nas sub-issues/board.

### 6.2 GitHub Project

- URL: https://github.com/orgs/Serra-Rocketry/projects/1
- Linkado ao repositório `Serra-Rocketry/satellite`.
- **Campos:** `Status` (Todo / In Progress / Blocked / Done), `Track` (A0–A5/B/C/S),
  `Priority` (Alta/Média/Baixa), `Target date`.
- **Views:** `Tabela (Track)`, `Board (Status)`, `Roadmap (Target date)`,
  `Tarefas (Status)` e `Tarefas (Roadmap)` (filtro `label:task`).
- Ao começar uma tarefa: `Status = In Progress`.
- Ao travar: `Status = Blocked` + comentário na issue com o bloqueio e o responsável.
- Ao concluir: `Status = Done` na sub-issue e fechar a issue.

### 6.3 Issues, labels e milestones

- 16 EPICs (#12–#27), conforme a tabela em §2.4.
- Labels: `epic` (EPIC), `task` (sub-issue) e `track:A0`…`track:S`.
- Milestones do repositório: Alpha, Beta, Integration, Design Freeze,
  Qualificação V&V, LRR, Mission Report.
- Tarefas: sub-issues dos EPICs (#12–#27), com `Target date`, `Track` e
  `Priority`. O corpo do EPIC mantém um índice com links; o status vive nas
  sub-issues/board.
- Toda issue/PR deve declarar: objetivo, critério de sucesso, dependências e
  evidência esperada.

### 6.4 Fluxo de trabalho

```
Issue (#12–#27 ou sub-issue)
  → branch feature/<tema> a partir de dev
  → commits convencionais
  → PR para dev (revisão §5)
  → merge em dev
  → PR dev → main no marco/release
```

- Um PR por tema; não misturar refactor com feature.
- Referencie a issue no PR (`Closes #NN` quando aplicável).
- Atualize o board no início e no fim do trabalho, não só no merge.

### 6.5 Definition of Ready / Done

**Ready (issue):** objetivo claro, critério de sucesso, dependências mapeadas,
milestone/track definidos, responsável.

**Done (tarefa):** código revisado e merged; testes/evidência anexados;
docs/CHANGELOG atualizados; sub-issue fechada e índice do EPIC atualizado;
board em `Done`.

### 6.6 Cadência

- Atualização semanal do board e do status das issues.
- Progress Updates (S3) conforme o SCSM (4 entregas, 20 pts) — datas oficiais
  dependem do anúncio da 8ª edição (D4).
- Revisão de riscos e capacidade (S1) antes do Kickoff e a cada gate.
- Ao fim de cada gate, registrar decisão e próximos passos na issue do EPIC.

### 6.7 Capacidade, escopo e riscos

- Capacidade-alvo ≤ 0,8 (S1). Sobrecarga → sequenciar: satélite primeiro,
  drone depois do freeze.
- Mudança de escopo: atualizar `pontos_do_setor.md` (tabela D#), Gantts,
  Fluxograma e board; comunicar no mesmo dia.
- Riscos principais: atraso da migração ESP-IDF, drift do `dev-libraries`,
  atraso de construção (freeze em Mar), falha do link LoRa, lead-time de
  usinagem/gráfica, falha de qualificação pós-freeze, reprovação no LRR,
  capacidade insuficiente, prazo do MR anterior ao previsto.
- Helike I **não** é plano de contingência (EOL e hardware diferente).

---

## 7. Gates técnicos embutidos

| Gate | Condição para avançar |
|---|---|
| **D2 — TX/SF/CR** | taxa base de TX **1 Hz nos 3 nós** (loop local 5 Hz) já decidida; recalcular airtime SF/CR antes de A2.4/A2.5; até lá SF7/CR 4/5 e 1 Hz |
| **Kickoff** | 5 revisões fechadas + capacidade ≤ 0,8 |
| **Freeze 31/03** | satélite construído; se atrasar, reduzir escopo |
| **B5.4** | 3 nós satélite→drone→solo visíveis; depende de A4.8 |
| **PUs ×4** | datas oficiais da 8ª edição confirmadas (S2) |

Orçamento de airtime (referência, BW 125 kHz; baseline de TX 1 Hz com loop local de 5 Hz):

| Cenário | Airtime | Cabe em 5 Hz? |
|---|---|---|
| CSV ~120 B, SF7, CR 4/5 | 199,9 ms | no limite, sem margem |
| Struct 69 B, SF7, CR 4/5 | 128,3 ms | sim |
| Struct 69 B, SF8, CR 4/7 | 299,5 ms | não |
| `HELIKE_STATE` 60 B, SF7, CR 4/5 | 112,9 ms | sim |
| `ROCKET_STATE` 58 B, SF7, CR 4/5 | 112,9 ms | sim |
| `DRONE_STATE` 53 B, SF7, CR 4/5 | 102,7 ms | sim |
| MAVLink ~90 B, SF8, CR 4/5 | 277,0 ms | não |

Baseline do Helike II: **TX de 1 Hz nos 3 nós** (satélite, foguete e drone),
com loop local de 5 Hz, usando **SF7 + CR 4/5** e o dialect D13 (um frame
MAVLink por nó). Os três nós devem ser escalonados em slots de 1 s com base de
tempo comum (GPS/PPS ou sincronização do solo) e guarda para comandos/ACK. Com
os frames de pior caso (60/58/53 B; o MAVLink 2 faz trim de zeros à direita),
os três ocupam ~328,5 ms/s (~33%), sobrando ~671,5 ms/s para guarda, comandos,
ACK e retries. 5 Hz no rádio só para um único nó com payload reduzido, após o
gate D2.

---

## 8. Regras para agentes

1. **Não** altere `helike-i` nem `sr-coutinho` sem pedido explícito de correção
   de arquivo/arquivamento.
2. **Não** commite, faça push ou abra PR sem pedido explícito.
3. **Não** invente comandos de build, pinos ou nomes de env: confira o repo.
4. Trabalhe em `dev` (ou branch `feature/*` criada a partir dela) para Helike II.
5. Prefira alocação estática, valide retornos e trate falhas de hardware.
6. Mantenha a compatibilidade LoRa/MAVLink com o receptor de solo.
7. Atualize docs/CHANGELOG/ADR e o board quando o comportamento ou a decisão mudar.
8. Preserve os vetores de teste do Helike I (apogeu, vz/EMA, faixas) na reescrita.
9. O repositório é público: nada de segredos ou material interno cru.
10. Se uma decisão não estiver clara, consulte `pontos_do_setor.md` e o Project;
    se ainda faltar, pergunte antes de implementar.

---

## 9. Referências

- Planejamento: [`docs/planning/README.md`](docs/planning/README.md)
- Decisões/EPICs/riscos: [`docs/planning/pontos_do_setor.md`](docs/planning/pontos_do_setor.md)
- Dialect MAVLink: [`protocol/helike.xml`](protocol/helike.xml)
- Dependências e caminho crítico: [`docs/planning/Fluxograma-Tarefas.md`](docs/planning/Fluxograma-Tarefas.md)
- Airtime/MAVLink: [`docs/planning/conversa_google_AI_keypoints.md`](docs/planning/conversa_google_AI_keypoints.md)
- Projeto: https://github.com/orgs/Serra-Rocketry/projects/1
- `dev-libraries`: https://github.com/Serra-Rocketry/dev-libraries
- Helike I (EOL): branch `helike-i`, `docs/software.md`, `docs/hardware.md`, `docs/adr/`
- Release Helike I: https://github.com/Serra-Rocketry/satellite/releases/tag/v2.0.0
