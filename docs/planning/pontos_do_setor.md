# Pontos a serem desenvolvidos

## Principais

- Dossiê do setor
- Definir escopo de melhoria da missão Helike II
- Definir se a missão Helike II será a única a ser enviada para a LASC 8th
- Desenvolver melhor a ideia do drone S&F
- Alinhar tópicos de interferência com telemetria e controle
- Definir governança do `dev-libraries` (naming, versionamento por submódulo, CI) e como satélite/foguete consomem
- Fechar decisões de build do satélite (PlatformIO `espidf` agora, `idf.py` no futuro), storage (MicroSD + LittleFS) e local do componente MAVLink
- Montar cronograma condicional

## Secundários

- Produzir frames 1P para merchandising;

### Dossiê

Um dossiê do setor já está sendo desenvolvido, de maneira a guiar próximos membros e passos no desenvolvimento de tecnologias para a LASC e outras competições.

### Iterferência com Telemetria e Controle

Foi definido que começaremos a utilizar o framework do ESP-IDF (via PlatformIO, `framework = espidf`) para os MCUs do projeto baseados em ESP32 (praticamente todos são). Logo as bibliotecas utilizadas precisam estar de acordo, então será necessária uma migração de todo o ecossistema das bibliotecas existentes para nossos use cases em C/C++.

Essa migração é materializada no repositório compartilhado **`dev-libraries`**, que já adota o padrão de componentes ESP-IDF (`embedded/components/<modelo>/` + `embedded/examples/test_<modelo>/`, conforme issues #7–#12). Satélite e foguete consomem esses componentes via **submódulo pinado**, mantendo os repositórios de produto separados por setor. Os componentes são ESP-IDF puros (sem Arduino e sem dependência de PlatformIO), então a build de cada produto pode ser diferente sem alterar a biblioteca.

Também foi definido que usaremos o protocolo **MAVLink 2** sobre LoRa (afetado pelo tópico do drone S&F). O **dialect XML é a fonte única** do protocolo e nasce no repositório do satélite, migrando para o `dev-libraries` quando estabilizar; é consumido por satélite, foguete, drone (ArduPilot/pymavlink) e gateway de solo.

### Helike II

Algumas coisas podem ser melhoradas do Helike para o Helike II. Nossos principal ponto de falha foi o operacional, muito por conta da falha na comunicação LoRa (problemas no air time da comunicação, frequência dos envios, choque com os pacotes do foguete e consequentemente falha na missão secundária). O mission report, apesar de muito bom, ainda falta um pouco de informações, falar dos materiais de construção, testes realizados além do SRAB, os membros e a gestão da missão. A nota referente ao design implementation está estranha, de fato, mas devemos tentar olhar o que pode ter acontecido para ter sido a nota que foi. A nota do pitch video foi boa, mas podemos melhorar se trabalharmos com antecedencia. O mission patch pode melhorar muito, sua nota foi horrível. Por fim, devemos fazer mais propaganda do Helike II, mesmo os membros da equipe não sabiam direito sobre ele ou não saberiam explicar se necessário.

**Arquitetura do Helike II (revisada em 01/12/2026):**

- **MCU:** ESP32-S3 (S3FH4R2 — dual-core Xtensa LX7 @ 240 MHz, 512 KB SRAM, 2 MB PSRAM quad, 4 MB flash), alinhado ao drone (S3).
- **Sensores:** GPS **NEO-M8N**; barômetros **BMP280/BMP390** (foguete) e **BME280** (satélite — higrômetro obrigatório); IMU **LSM6DS3** (decisão D11, 12/12/26 — substitui o ICM20602); rádio **RFM95W**; armazenamento **MicroSD com fallback LittleFS**.
- **Firmware:** reescrito do zero em ESP-IDF/FreeRTOS (sem reaproveitar `lib/calc`; preservar vetores de teste e especificações de apogeu, vz/EMA e validação de faixas).
- **Repositórios:** produtos separados (`satellite`, `flight-computer`) consumindo `dev-libraries` por submódulo; Helike I congelado por tag.

> Segundo o Hermes, para o mission report:
> O relatório é tecnicamente brilhantena parte aerodinâmica, mas é desequilibrado.
> 
> Se analisarmos o report agora como um todo, considerando essas lacunas, a avaliação muda de "quase perfeito" para "excelente em um pilar, incompleto em outros".
> 
> Reavaliação Holística do Mission Report
> 
> O Grande Trunfo: A Vertical do SRAB
> O relatório trata o SRAB não como um componente, mas como uma tese de engenharia. A profundidade da simulação, a calibração com testes reais e a análise de Monte Carlosão de nível profissional. Se a competição avaliasse apenas a recuperação, a nota seria 200.
> 
> As Lacunas (Onde a nota caiu):
> 
> 1. Desequilíbrio de Validação (V&V):
>     • Existe um abismo entre a validação do SRAB e a de todo o resto. Enquanto as asas têm dashboards de certificação e iterações documentadas, a aviônica é validada comfrases como "bench test at 20% margin".
>     • Faltou: Detalhar testes de estresse da eletrônica, testes de link LoRa em campo (alcance real vs. teórico) e testes de vibração/choque para a estrutura.
> 
> 2. Análise de Materiais Superficial:
>     • O relatório cita que usa Alumínio, FRP e PETG, mas não faz a análise de engenharia desses materiais.
>     • Faltou: Justificar o PETG frente a outros polímeros (resistência térmica, rigidez), discutir a massa específica da estrutura de alumínio e como a interfaceFRP-Alumínio se comporta sob carga.
> 
> 3. Invisibilidade da Gestão e do Time:
>     • A "Filosofia dos Três Filtros" é um ótimo indício de gestão, mas ela está solta. O relatório não apresenta a estrutura da equipe, a divisão de responsabilidades ouum cronograma de marcos (milestones) quantitativo.
>     • Faltou: Um organograma simples ou a descrição de quem foi responsável por qual subsistema, transformando a "gestão" de um conceito filosófico em um processoorganizacional documentada.
> 
> Veredito Final
> 
> O relatório foi penalizado por ser especialista demais. Ele provou que o SRAB funciona com maestria, mas falhou em provar com o mesmo rigor que o resto do satélite eraigualmente confiável.
> 
> Em resumo: a nota 188.62 reflete um trabalho de altíssimo nível técnico, mas que deixou de ser um "Relatório de Missão" (que deve cobrir o todo) para se tornar um"Relatório de Subsistema" (focado no SRAB) com anexos de aviônica.

### Levar ou não outra missão

Julgo que pode ser interessante, mas acho que seria válido apenas se no momento da inscrição do Helike II, ele já estivesse contruido ao menos. Do contrário, será apenas um peso extra para a equipe. Além do mais tem a chance de nossos amigos indianos tentarem vir novamente na próxima edição, logo, deixar o Thonyan II livre pode ser uma boa para fazermos a parceria com eles novamente.

### O drone S&F

> **Papel (decidido em 08/10/2026):** ferramenta do setor e missão secundária do Helike — não é uma segunda missão da LASC.

- **Hardware:** ESP32‑S3 com dois módulos LoRa — transceptor principal para o link com a GS (antena omnidirecional) e receptor dedicado **RX-only** para mapeamento (Yagi de discos apontada para baixo) — e ESP32‑CAM acoplado; roda ArduPilot como companion computer.
- **Comunicação:** utiliza o protocolo MAVLink v2 sobre LoRa (915 MHz, SF7 ou SF8, CR 4/5 ou 4/7) para troca de telemetria e comandos entre satélite, drone e estação de solo.
- **Missão:** ao receber a coordenada da última posição conhecida do satélite (alvo principal; foguete como referência secundária) ou do foguete, o drone entra em modo _GUIDED_ e voa até o ponto, executa um grid NxN para capturar fotos (via ESP32‑CAM) e medir o RSSI/SNR dos sinais LoRa do satélite e do foguete em cada vértice.
- **Retorno:** concluído o grid, o drone aciona o comando `MAV_CMD_NAV_RETURN_TO_LAUNCH` (`RTL`) e retorna autonomamente à base.
- **Integração com a WebUI:** o gateway de solo decodifica MAVLink e entrega JSON canônico ao WebUI novo; não há reconstrução do CSV legado. O RSSI/SNR do mapeamento vem do receptor dedicado do drone, não do link GS.
- **Nota de airtime (ver D2):** SF8 com CR 4/7 não cabe em janela de 5 Hz (struct 69 B = 299,5 ms; MAVLink ~90 B em SF8/CR 4/5 = 277 ms). O baseline do Helike II é **TX de 1 Hz por nó** (loop local de 5 Hz, D2); satélite, foguete e drone operam a 1 Hz no baseline. Em 5 Hz no rádio, só um nó com SF7 + CR 4/5 e payload compacto.
- **Perspectivas:** futuro desenvolvimento inclui suporte a múltiplos drones, otimização de parâmetros LoRa (SF 8 + CR 4/5) e uso de mensagens MAVLink customizadas para transmitir métricas de RSSI e estado de câmera.
- **Arquitetura de software:** um gateway Python (pymavlink) no solo lê os pacotes LoRa brutos, decodifica MAVLink e normaliza a telemetria em JSON para o WebUI novo; o mesmo processo envia comandos de missão ao drone via MAVLink sobre LoRa.
- **Grid de busca NxN:** o ponto alvo gera um quadrado de cobertura definido por um tamanho de célula (ex.: 10 m); são gerados waypoints `MAV_CMD_NAV_WAYPOINT` que o ArduPilot segue em modo GUIDED, garantindo sobreposição de 30 % entre células para robustez de RSSI.
- **Acionamento da câmera:** o ArduPilot aciona um pino GPIO ao alcançar cada waypoint; o ESP32‑CAM conectado ao mesmo GPIO tira a foto, grava em SD com metadados (timestamp, lat/lon, RSSI) e opcionalmente transmite a miniatura via LoRa (payload ≤ 50 B).
- **Medição de RSSI:** o receptor dedicado no drone registra `packet RSSI` + `SNR` dos pacotes válidos do satélite (primário) e do foguete (secundário), com filtro por `sysid`/CRC; os valores são logados no SD e enviados à WebUI para o mapa de calor.
- **Segurança e fail‑safe:** watchdog hardware monitorado, fallback automático para `RTL` após perda de link > 5 s ou bateria < 20 %; modo de emergência pode ser acionado por comando `MAV_CMD_DO_SET_MODE`.
- **Riscos e mitigação:** interferência entre satélite, foguete e drone mitigada por escalonamento temporal/fases e taxa base de **1 Hz por nó**, com base de tempo comum e jitter; uso de diferentes `sync_word` opcional; monitoração de carga de transmissão para evitar saturação do canal LoRa.

---

## Decisões e pendências (status em 21/12/2026)

> Revisão cruzada dos documentos + respostas do lead do payload. Os docs sinalizam "D#" onde o item ainda afeta o texto.

| ID | Tema | Status | O que foi decidido / o que falta | Docs afetados |
|---|---|---|---|---|
| **D1** | Downlink de comandos (Solo→Satélite) | ✅ **Decidido: ENTRA no MVP** | Vira F11 (PRD), S11 (user-stories, estimativa preliminar 5 pts), Prompt 6 (vibe-spec) e A2.6 sem condicionante. Atende o **bônus de half/full-duplex (50 pts) do Successful Communication** (SCSM Ed. 7). Timing das janelas de RX depende de D2. | PRD, user-stories, vibe-spec, prototype-plan, A2.6 |
| **D2** | Taxa de TX, SF e CR | 🟡 **Taxa base de TX decidida: 1 Hz nos 3 nós** (21/12/26); SF/CR a recalcular em Jan/27 | Loop de amostragem/controle em **5 Hz**; rádio a **1 Hz por nó** (satélite, foguete e drone), com slots/fases, base de tempo comum e jitter. Até A2.5, manter **SF7/CR 4/5**; comandos/ACK fora da cadência. Com o dialect D13 (um frame/nó), `HELIKE_STATE` 60 B ≈ 112,9 ms; `ROCKET_STATE` 58 B ≈ 112,9 ms; `DRONE_STATE` 53 B ≈ 102,7 ms; 3 nós ≈ 328,5 ms/s (~33%). Após a calibração, reavaliar aumento pontual de taxa com novo cálculo de airtime. | PRD, S8/S9/S11, vibe-spec, A2.1–A2.5 |
| **D3** | Papel do drone | ✅ **Decidido: ferramenta do setor / missão secundária do Helike** — *não* é uma segunda missão da LASC | Não depende de regra de inscrição de 2ª missão. Contin uma competindo por capacidade (S1). **Em aberto, separado:** levar *outro satélite* (ex.: Thonyan II), conforme "Levar ou não outra missão" e "Definir se o Helike II será o único". | Track B, S1/S2, riscos |
| **D4** | Data do Mission Report e dos Progress Updates | ⏳ **Sem data: 8ª edição ainda não anunciada** | Planejar com cenário antecipado (congelar texto de V&V em Mai/27). Revisar quando o SCSM 2027 sair; enquanto isso, usar os prazos do SCSM E07 R01 (2026) como referência. | C1, PU (S3), marcos |
| **D5** | Frames 1P | 🟡 **Meta do lead: ≥ 3 frames prontos até Dez/26.** Lote de merch (Abr/27): **indefinido** | A meta cabe em A3.3 (compras, Nov) → A3.4 (usinagem IPRJ, Dez); comprar tubo para ≥ 3 + reserva e reservar slot do IPRJ em Nov. **A3.3 concluída em 01/12/26**: tubo Al 6060 50,8×50,8 mm × 1,5 m (R$ 78,99, ~20 frames) e slot IPRJ reservado; composição dos 3 (1º artigo, candidato a voo, protótipo/merch) decidida. | A3.3–A3.4, A3.10, C6, quest-1p-frames-plan |
| **D6** | MCU do Helike II | ✅ **Decidido: ESP32-S3 (S3FH4R2)** | Dual-core Xtensa LX7 @ 240 MHz, 2 MB PSRAM quad, 4 MB flash. A1.1 já atualizada para ESP32-S3; revisar a matriz de riscos. | A1.1, riscos |
| **D7** | Build do satélite | 🟡 **Recomendado: PlatformIO `espidf` no Alpha; `idf.py` no produto** | Componentes são ESP-IDF puros; a casca de build é reversível. Mesmo `CMakeLists.txt`/componentes servem para os dois. | A1.1, A5.5 |
| **D8** | Onde vive o componente MAVLink | ⏳ **Dialect começa no satélite; issue/componente em `dev-libraries` depois** | Fonte única do XML consumida por satélite, foguete, drone e solo. | A0.4, A2.1, A2.2 |
| **D9** | Storage do Helike II | ✅ **Decidido: MicroSD primário + fallback LittleFS** | Revê o ADR-003 (LittleFS-only) para o Helike II. | A1.7 |
| **D10** | Naming dos componentes | ✅ **Decidido: seguir as issues #7–#12 (`<modelo>/`)** | Renomear o único componente existente `sensor_lsm6ds3` → `lsm6ds3`. | A0.2 |
| **D11** | IMU do satélite | ✅ **Decidido: LSM6DS3 substitui o ICM-20602** (12/12/26) | Sem oferta BR do ICM-20602; LSM6DS3 tem preço BR (Curto Circuito, R$ 22,00, esgotado na data — evidência na cotação C6.2), ~R$ 7 no AliExpress, menor consumo (~1 mA) e o `dev-libraries` já nomeia o componente `lsm6ds3` (D10). | A0.3, A1.4, C6.2 |
| **D12** | Arquitetura de RF do drone | ✅ **Decidido: 2 LoRa — link GS (transceptor + omni) e mapeamento (RX-only + Yagi de discos down-looking)** (21/12/26) | O RX dedicado ouve satélite (primário) e foguete (secundário) no mesmo canal/SF, em slots TDMA, e registra `packet RSSI` + `SNR` de pacotes válidos; o TX do drone ocorre fora dos slots de escuta. Validar frequência/VSWR/ganho/beamwidth/polarização/conector da Yagi em 915 MHz e risco de null de polarização. | A2.1, B1.1, B1.2, B2.2, B3.5, B5.1, B5.4 |
| **D13** | Dialect MAVLink / pacotes | ✅ **Decidido: uma mensagem por nó (`HELIKE_STATE`, `ROCKET_STATE`, `DRONE_STATE`), IDs 42100–42102 provisórios, compid=1** (23/12/26) | XML em `protocol/helike.xml`; cada nó envia um único frame MAVLink 2 a 1 Hz (60/58/53 B, ~33% de ar para os 3 nós). `sysid` provisórios: 213 satélite, 11 foguete, 2 drone, 255 solo. Comandos/ACK continuam no `common.xml`; gateway sintetiza JSON/MAVLink padrão localmente. Reavaliar IDs quando saírem os Mission IDs de 2027. | A2.1–A2.3, B2.2, B4.1, V&V |

### Decisão D2 — taxa de transmissão (21/12/2026)

- **Loop local em 5 Hz:** amostragem, filtro de `vz`, detecção de apogeu/FSM, validação e controle permanecem em 5 Hz; o log local segue sua própria cadência, independente do rádio.
- **Rádio em 1 Hz por nó:** satélite, foguete e drone transmitem uma vez por segundo; cada nó envia **uma mensagem do dialect Helike** (D13): `HELIKE_STATE`, `ROCKET_STATE` ou `DRONE_STATE`. O pacote no ar é MAVLink, não CSV, e o WebUI/receptor não deve assumir 5 Hz no enlace.
- **Escalonamento:** os três nós transmitem em slots/fases diferentes (ex.: satélite 0,00–0,25 s; foguete 0,30–0,55 s; drone 0,60–0,85 s; 0,85–1,00 s reservado a comandos/ACK e guarda), com base de tempo comum (GPS/PPS ou sincronização do solo). Comandos e ACKs têm prioridade e saem fora da cadência.
- **Orçamento de airtime (SF7/BW125/CR4/5, CRC on, D13):** `HELIKE_STATE` 60 B ≈ 112,9 ms, `ROCKET_STATE` 58 B ≈ 112,9 ms e `DRONE_STATE` 53 B ≈ 102,7 ms por segundo; os três nós ocupam ~328,5 ms/s (~33%), sobrando ~671,5 ms/s para guarda, comandos, ACK e retries. Em 5 Hz os três não cabem.
- **Reavaliação:** após a calibração A2.4/A2.5, só considerar aumento de taxa com novo cálculo de airtime, slots e margem de comando; 5 Hz continua restrito a um único nó com payload reduzido. Até lá, **SF7 + CR 4/5** e **1 Hz nos três** são o baseline.
- **Trade-off aceito:** o mapa em tempo real fica menos denso (ex.: ~100 m entre atualizações a 100 m/s), mas a recuperação depende da posição após o pouso e o log local não depende da taxa de rádio.

### Decisão D12 — arquitetura de RF e mapeamento do drone (21/12/2026)

- **Dois rádios LoRa no drone:** (1) link GS com transceptor e antena omnidirecional; (2) mapeamento com **segundo LoRa RX-only** e **Yagi de discos** apontada para baixo. O link GS não é usado para o mapeamento, preservando comando/telemetria e evitando a disputa half-duplex.
- **Alvos:** o **satélite é o alvo principal**; o foguete é referência secundária/fallback. O receptor dedicado ouve os dois no mesmo canal/SF/BW, filtra por `sysid`/CRC e prioriza o slot do satélite. Se satélite e foguete usarem canais diferentes, reavaliar hopping/segundo RX antes de fechar.
- **Tempo:** usar os slots TDMA de 1 s da D2, com base de tempo comum (GPS/PPS ou sincronização do solo) e guarda; o drone não transmite durante os slots de escuta do satélite/foguete.
- **Aquisição de RSSI:** registrar `packet RSSI` + `SNR` apenas de pacotes válidos; descartar RSSI instantâneo/raw; mediana de 3–5 amostras por vértice; como a taxa é 1 Hz, prever dwell de alguns segundos por vértice. Logar GPS, timestamp, atitude, ID do vértice e foto associada.
- **Antena:** Yagi de discos é direcional e de polarização linear; validar faixa/915 MHz, VSWR/return loss, ganho, largura de feixe, polarização, conector e peso antes de embarcar. Montagem rígida, boom apontando para baixo, cabo curto de 50 Ω e antena afastada de motores/ESC/bateria/câmera/frame de carbono. Testar em atitudes/orientações representativas; se houver null de polarização, avaliar antena circular/dual-pol.
- **Ruído/interferência:** medir o piso de ruído com motores/ESC ligados; usar separação física entre os dois rádios/antenas; não confiar em carrier sense (hidden nodes); o escalonamento resolve colisões, e a Yagi só ajuda a rejeitar interferência de outras direções, não a do próprio TX ou de sinais na mesma direção.
- **Fallback:** compartilhar o rádio principal em “modo mapeamento” (pausando TX e re-sincronizando) só se peso/custo impedirem o segundo rádio; não é o baseline e aumenta o risco operacional.
- **Validação:** B1.2 (antena/bench), B5.1 (piso de ruído e isolamento entre rádios), B5.3 (voo de grid) e B5.4 (satélite→drone→solo); B3.5 deve salvar RSSI/SNR por vértice.

### Decisão D13 — dialect MAVLink e pacotes (23/12/2026)

- **Uma mensagem por nó, um frame por segundo:** `HELIKE_STATE` (satélite, ID provisório 42100, payload 48 B / frame 60 B), `ROCKET_STATE` (foguete, 42101, payload 46 B / frame 58 B) e `DRONE_STATE` (drone, 42102, payload 41 B / frame 53 B), no XML `protocol/helike.xml`. Cada frame inclui o cabeçalho MAVLink 2 e CRC (12 B), sem assinatura; são tamanhos de **pior caso** — o MAVLink 2 faz trim de zeros à direita e o frame real pode ficar menor.
- **Endereçamento provisório:** satélite `sysid=213`, foguete `sysid=11`, drone `sysid=2`, solo `sysid=255`; `compid=1` em todos os veículos (`MAV_COMP_ID_AUTOPILOT1`). Reavaliar quando saírem os Mission IDs de 2027.
- **Campos:** satélite e foguete compartilham tempo, GPS (lat/lon/alt), altitude barométrica e máxima, `vz` filtrada, pressão, temperatura, IMU (3 eixos de aceleração e giro), satélites/fix, estado e flags; só o satélite leva umidade. O drone leva posição/altitudes, `vz`, proa, bateria, GPS, modo ArduCopter, estado/flags e a última medição de RSSI/SNR do receptor dedicado para satélite (primário) e foguete (secundário).
- **Escalas:** lat/lon em `degE7`; altitudes em mm; `vz` em cm/s; pressão em hPa×10; temperatura em °C×100; umidade em %×100; acelerômetro em cm/s²; giro em deg/s×10; proa em centi-graus. Campos inválidos são cobertos pelas flags de validade e por `fix_type=GPS_FIX_TYPE_NO_GPS`; no satélite/foguete, GPS ausente zera lat/lon/alt.
- **Fora do ar:** o baseline **não envia** `HEARTBEAT`, `GLOBAL_POSITION_INT` nem CSV; comandos, ACK e mensagens de missão continuam usando `common.xml` fora da cadência de 1 Hz. O gateway pode sintetizar `GLOBAL_POSITION_INT`/JSON localmente para o WebUI.
- **Evidência A2.1:** `mavgen.py` (pymavlink, wire 2.0) gerou o dialect em Python e C e os três round-trips codificam/decodificam com `sysid`/`compid` corretos: payloads 48/46/41 B, frames máximos 60/58/53 B, `crc_extra` 19/58/230; o frame C de `HELIKE_STATE` (60 B, todos os campos preenchidos) foi decodificado pelo dialect Python. Com SF7/BW125/CR4/5: ~112,9/~112,9/~102,7 ms por nó; 3 nós ≈ 328,5 ms/s (~33%).

---

## Artefatos Gerados (Fonte da Verdade)

| Arquivo | Finalidade | Quando usar |
|---|---|---|---|
| `discovery-plan_helike-ii_lasc2027.md` | Ciclo completo de discovery (10 ideias → 4 selecionadas → hipóteses → experimentos G2/G3). | Validar decisões e justificar mudanças de escopo. |
| `PRD-helike-ii-comms-mvp.md` | PRD do Reliable-Comms MVP (objetivo, KRs, segmentos, solução F1–F10). | Alinhar stakeholders e servir de base para Issues. |
| `user-stories_helike-ii-comms-mvp.md` | 10 histórias (S1–S10), 54 pontos, 4 sprints. S4 e S9 marcados como Alto Risco. | Criar Issues no GitHub com critérios de aceite. |
| `prototype-plan_helike-ii-comms-mvp.md` | Plano de protótipo (5 sessões, 12–17h, ferramentas, riscos). | Executar o bring-up passo a passo. |
| `vibe-spec_helike-ii-comms-mvp.md` | Spec pronta para Cursor/Claude Code (seções 1–9 + prompt sequence). | Colar direto no agent para gerar firmware. |
| `payload-sector-quests-prompts.md` | 7 quests para cobrir tudo exceto firmware (frames, patch, marketing, report v2, ENMC, compliance, score-backlog). | Rodar cada quest em chat separado para gerar planos detalhados. |
| `quest-1p-frames-plan.md` | Quest 1 — frames 1P (CAD, BOM, usinagem IPRJ, custo, QA). | Compras e usinagem (A3.3/A3.4/A3.10, C6). |
| `quest-mission-patch-spec.md` | Quest 2 — brief, paleta, variantes e validação do mission patch. | Executar C2 e alimentar C4/C5. |
| `quest-marketing-plan.md` | Quest 3 — calendário, LCCA, merch, hashtags, métricas, orçamento. | Executar C4/C5. |
| `quest-mission-report-plan.md` | Quest 4 — plano de reescrita do Mission Report v2. | Executar C1 (Jun–Jul/27). |
| `quest-compliance-pack.md` | Quest 6 — matriz SCSM, plano V&V, mock LRR, dossiê. | Executar A4/A5/A7. |
| `quest-score-backlog.md` + `rubric-mapping.csv` | Quest 7 — modelo de pontos (índice de priorização) e fonte de verdade em CSV (v2, normalizado). | Ordenar o board do GitHub; recalibrar com scorecards 2026. |
| `conversa_google_AI_keypoints.md` | Resumo verificado da conversa sobre payload binário/MAVLink e airtime. | Referência para D2 e A2.4–A2.5. |
| [`protocol/helike.xml`](../../protocol/helike.xml) | Dialect MAVLink 2 do setor: `HELIKE_STATE`, `ROCKET_STATE`, `DRONE_STATE` (D13). | Fonte única para satélite, foguete, drone e gateway; validar com `mavgen`. |
| `confirmacao-score-s5.md` | S5 — metas de scoring confirmadas com o lead (Successful Communication + bônus duplex; Dual-Challenge Bonus; Technological Readiness na bancada). Códigos antigos da Ed. 6 removidos dos docs. | Priorizar A2 (duplex depende de D2); informar Dual-Challenge na LRR. |
| `plano-vv-a4-3.md` | A4.3 — plano V&V: ~35 TCs (sim→host→componente→HIL→campo→ambiental→LRR), rastreados à matriz A4.1, campanha por gate. | Executar testes por gate; evidência na issue/PR. |
| `analise-design-implementation-a4-11.md` | A4.11 — investigação da nota DI 2026 (72 vs mediana 84; DI avaliada on-site, corr DI×MR −0,57; link LoRa custou ~234 pts de TRL). | Alinhar meta 2027 (DI ≥ 90, TRL ≥ 550) e prioridade da A2. |
| `matriz-compliance-helike-ii.md` | A4.1 — matriz de compliance SCSM Ed. 7 R2 → solução → método → evidência (8 gaps em aberto, seção 10). | Base do plano V&V (A4.3) e do mock LRR (A4.9); revisar na Ed. 8. |
| `capacidade-s1.md` | S1 — orçamento bottom-up de capacidade (Dez/26→Set/27, 2×6h/sem; Dez 4,4× sobrecarregada, ciclo total 1,07×). | Gates e revisão de riscos (recalibrar em Jan/27). |
| [`REFACTOR_PLAN.md`](REFACTOR_PLAN.md) | A5.1 — estratégia de repos (produtos separados + `dev-libraries`), padrão de componente e consumo por submódulo. | Executar A5.1; guiar o kickoff. ✅ (03/12/26, issue #58) |
| [`dev-libraries`](https://github.com/Serra-Rocketry/dev-libraries) | Repositório compartilhado de componentes ESP-IDF e libs KiCad (issues #7–#12). | Fonte dos drivers; consumir via submódulo pinado. |

---

## Cronograma & Master Plan (LASC 2027)

> **Premissas revisadas em 08/10/2026**
> 1. **Data-alvo:** LASC 2027 (8ª edição), estimada em **Set/2027**.
> 2. **Uma missão sob o setor de Payload — Helike II (satélite)** — com o **Drone S&F como ferramenta do setor / missão secundária do Helike** (decisão D3).
> 3. **Construção 100% pronta em Mar/2027** → **Design Freeze** em **31/03/2027**. Testes de qualificação pós-freeze sobre a unidade de voo.
> 4. **Após Mar/2027** restam apenas entregáveis de produção/divulgação/documentação: mission report v2, mission patch, pitch video e frames 1P.

> **Execução (02/12/2026):** as tarefas `A0.1`…`S5` foram convertidas em
> sub-issues dos EPICs #12–#27, com `Target date`, `Track` e `Priority` no
> Project #1. As tabelas abaixo continuam sendo a fonte de escopo, datas e
> critérios; o status de execução vive nas sub-issues/board.

### Marcos (Milestones)

| Data | Marco | Objetivo | Depende de |
|---|---|---|---|
| 29/09/26 | 1ª Revisão | Mapeamento detalhado de tarefas e divisão de escopo. | - |
| 13/10/26 | 2ª Revisão | Validação de escopo e planos de contingência. | 1ª |
| 20/10/26 | 3ª Revisão | Cronograma reverso e marcos críticos. | 2ª |
| 27/10/26 | 4ª Revisão | Gantt geral + Diagrama de Rede (precedência). | 3ª |
| 03/11/26 | 5ª Revisão | Validação final, LARA e mapeamento de insumos. | 4ª |
| 30/11/26 | Kickoff | Refactor plan, compras e matriz de compliance. | 5ª |
| 20/12/26 | **Alpha** | Componentes base em `dev-libraries` (BME280, LSM6DS3 — D11, NEO-M8N, MicroSD, RFM95W) com exemplos; `helike-ii` consumindo via submódulo; logging + loop 5 Hz; LoRa/MAVLink 2 básico. **Entrega virtual (re-baseada 03/12/26, sem hardware este ano):** HAL + mocks com testes de host no CI + loop 5 Hz rodando em QEMU; sem Wokwi/demo de hardware — RSSI, PER e airtime ficam pendentes p/ hardware real. Critério revisado com o lead. | A0.1–A0.3, A1.1–A1.8, A2.1–A2.3, A3 |
| 31/01/27 | Beta | Firmware core estável + drone voando em bancada. | Alpha |
| 28/02/27 | Integration | Integração do satélite + testes de desenvolvimento. | Beta |
| **31/03/27** | **CONSTRUCTION COMPLETE / DESIGN FREEZE** | Satélite construído e congelado. | Integration |
| 30/04/27 | **Qualificação V&V** | Vibração, térmico e choque sobre a unidade de voo. | Freeze |
| 31/05/27 | LRR + Freeze do Drone | Launch Readiness Review; drone congelado. | V&V |
| 30/06/27 | Pós-LRR | Ações corretivas e Draft Final do MR. | LRR |
| 31/07/27 | Entrega MR | Finalização e revisão do Mission Report v2. | Pós-LRR |
| 31/08/27 | Logística | Organização de transporte e checklist de viagem. | Produção |
| Set/27 | **LASC 2027** | Lançamento. | Logística |

> **Fechamento de dezembro (07/12/2026):** o Alpha de **20/12** é o checkpoint
> virtual (HAL + mocks + testes de host + loop 5 Hz em QEMU). As tarefas do
> Alpha com alvo **31/12** são o fechamento de dezembro e **não bloqueiam** o
> checkpoint; permanecem no milestone Alpha para rastreabilidade.
>
> **A3 do Alpha (19/12/2026):** baseline virtual entregue com HAL/mock,
> interface de filtro de vz (EMA como adaptador padrão), 20 testes Unity de
> host em 7 suítes, CI `host-tests`/`qemu-baseline` e loop de 5 Hz em QEMU
> (período médio 200,0 ms, mediana do jitter 0 ms; TC-400 em bancada fica no
> Beta). Drivers reais (A0.3/A1.3–A1.7), MAVLink
> (A2.1–A2.3) e medição em bancada seguem no fechamento de dezembro; ver
> [`A3-alpha-2026-12.md`](A3-alpha-2026-12.md).

---

### 🛰️ Track A — Helike II (Satélite)

#### 📦 EPIC A0 — Biblioteca compartilhada (`dev-libraries`)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A0.1** | Reconciliar local×origin; descartar `embedded/arduino/`; KiCad = origin; manter `tools/scan` e `docs` | Dez/26 | - | Repo limpo e sincronizado. |
| **A0.2** | Fixar convenção de nomes (seguir issues #7–#12) e renomear `sensor_lsm6ds3` → `lsm6ds3` | Dez/26 | A0.1 | `embedded/README.md` atualizado. |
| **A0.3** | Implementar componentes #7–#12 (NEO-M8N, BMP280, BMP390, **LSM6DS3** — D11 substitui ICM20602, RFM95W, MicroSD) + **BME280** | Dez/26 | A0.2 | Exemplos `test_<modelo>` funcionais. |
| **A0.4** | Abrir issue/componente **MAVLink/telemetria** (dialect XML + codec) | Jan/27 | A2.1 | Componente compilando. |
| **A0.5** | CI dos componentes + exemplos (`pio run -d examples/*`) | Jan/27 | A0.3 | Pipeline verde. |
| **A0.6** | Tag `v0.1.0` + política de pin por submódulo | Jan/27 | A0.5 | Tag e submódulo pinados nos produtos. |

#### 🚀 EPIC A1 — Migração Arquitetural (Arduino → ESP-IDF)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A1.1** | Setup ESP-IDF via PlatformIO (`framework = espidf`) + estrutura + Kconfig; target **ESP32-S3 (S3FH4R2)**; consumir `dev-libraries` via submódulo | Dez/26 | - | `pio run` ok para ESP32-S3. |
| **A1.2** | Wrapper de logging (`esp_log`) | Dez/26 | A1.1 | Substitui todos os `Serial.print`. |
| **A1.3** | Sensores de pressão: **BME280** (satélite) + BMP280/BMP390 (foguete), via `dev-libraries` | Dez/26 | A1.1, A0.3 | Leitura + umidade sem erros. |
| **A1.4** | **LSM6DS3** via `dev-libraries` (D11, 12/12/26 — substitui o ICM-20602) — decidir I2C ou SPI e documentar | Dez/26 | A1.1, A0.3 | Accel/gyro validados. |
| **A1.5** | SPI compartilhado (**MicroSD + RFM95W**) via `dev-libraries` | Dez/26 | A1.1, A0.3 | Transações atômicas, sem corrupção. |
| **A1.6** | Driver **NEO-M8N** (NMEA GGA/RMC + checksum) via `dev-libraries` | Dez/26 | A1.1, A0.3 | Fix válido. |
| **A1.7** | **MicroSD primário + fallback LittleFS** (D9) | Dez/26 | A1.5 | CSV com fallback funcional. |
| **A1.8** | Loop de 5 Hz (`esp_timer`/FreeRTOS) | Dez/26 | A1.3,A1.6 | Jitter < 10 ms. |
| **A1.9** | Watchdog (TWDT) | Jan/27 | A1.8 | Reset correto. |
| **A1.10** | Integração firmware (unidade de voo) | Fev/27 | A1.1–A1.9 | 24h sem reboot/WDOG. |
| **A1.11** | Freeze firmware v2.0 (tag/release) | Mar/27 | A1.10 | Tag no GitHub. |

#### 📡 EPIC A2 — Comunicações (MAVLink 2 + LoRa)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A2.1** | XML do dialect (`HELIKE_STATE`, `ROCKET_STATE`, `DRONE_STATE`; nasce no satélite, D13) | Dez/26 | - | `protocol/helike.xml` validado com `mavgen`/pymavlink; campos documentados. |
| **A2.2** | Integração MAVLink (C) no ESP-IDF — depende do componente A0.4 | Dez/26 | A1.1, A0.4 | Compila integrado. |
| **A2.3** | Encoder telemetria (state→MAVLink) | Dez/26 | A2.1,A2.2 | Pacotes válidos em GCS. |
| **A2.4** | Jitter adaptativo anti-colisão | Jan/27 | A1.8 | 3 nós em slots de 1 s com base de tempo comum; redução de colisão em bench/campo. |
| **A2.5** | Calibração airtime (SF/CR) | Jan/27 | A2.3 | Dentro do duty cycle com TX base 1 Hz nos 3 nós (D2). |
| **A2.6** | Decoder comandos (Solo→Satélite) + ACK | Fev/27 | A2.3, A2.5 | Comando recebido, executado e confirmado. |
| **A2.7** | Teste campo RSSI×distância/PER | Fev/27 | A2.5 | PER < 5%. |
| **A2.8** | Freeze protocolo | Mar/27 | A2.7 | Esquema versionado. |

> **Esboço de slots (A2.4, 21/12/2026):** com TX base 1 Hz nos três nós, usar
> janela de 1 s com fases fixas (ex.: satélite 0,00–0,25 s; foguete
> 0,30–0,55 s; drone 0,60–0,85 s) e reservar 0,85–1,00 s para comandos/ACK e
> guarda. As fases dependem de base de tempo comum (GPS/PPS ou sincronização
> do solo) e serão revalidadas em A2.4/A2.5; jitter aleatório não substitui o
> escalonamento.

#### 🔧 EPIC A3 — Estrutura, SRAB & Frames 1P

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A3.1** | Revisão CAD Helike II | Out/26 | - | **✅ Concluída em 03/12/26** (issue #53): frame 1P "Serra Rocketry" rev. A em `hardware/mechanical/chassis/` (PDF + SolidWorks). |
| **A3.2** | Backplate + circuito AND | Out/26 | - | Esquema/layout finalizados. |
| **A3.3** | Compras (tubos 50x50 para ≥ 3 frames + reserva) | Nov/26 | A3.2 | **✅ Concluída em 01/12/26** (issue #55): tubo Al 6060 50,8×50,8 mm × 1,5 m, R$ 78,99; rendimento ~20 frames. |
| **A3.4** | Usinagem frames IPRJ (meta: ≥ 3 frames) | Dez/26 | A3.3 | Conforme desenho; ≥ 3 unidades. |
| **A3.5** | Montagem estrutura | Jan/27 | A3.4 | Dentro de tolerância. |
| **A3.6** | Integração SRAB (Asa3 2 asas) | Fev/27 | A3.5 | Acoplada e liberada. |
| **A3.7** | Drop tests desenvolvimento | Fev/27 | A3.6 | 3 quedas válidas. |
| **A3.8** | Teste 4 (~200m Asa3 2 asas) | Fev/27 | A3.6 | Executou/documentado. |
| **A3.9** | Teste de Ejeção Horizontal (Simulação de Deployer) | Fev/Mar 27 | A3.6, A1.10 | Medição de V_ejeção, T_ejeção, T_antena, T_init e integridade mecânica. |
| **A3.10** | Design Freeze estrutural | Mar/27 | A3.9 | CAD/estrutura congelados. |
| **A3.11** | Produção frames 1P (merch) | Abr/27 | A3.10 | Lote fabricado/anodizado. |

#### 📋 EPIC A4 — Compliance, Qualificação (V&V)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A4.1** | Matriz Compliance (SCSM→solução→verif.) | Nov/26 | - | **✅ Concluída em 03/12/26** (issue #64): `docs/compliance/matriz-compliance-helike-ii.md` (SCSM Ed. 7 R2, 8 gaps em aberto). |
| **A4.2** | Massa/volume (PQB §7) | Dez/26 | A3.5 | Dentro dos limites. |
| **A4.3** | Plano V&V (aceite+evidência) | Dez/26 | A4.1 | **✅ Concluída em 03/12/26** (issue #66): `docs/compliance/plano-vv-a4-3.md` — ~35 TCs rastreados à matriz, campanha por gate. |
| **A4.4** | Achados abertos report | Dez/26 | - | **✅ Concluída em 03/12/26** (issue #67): `docs/compliance/achados-abertos-a4-4.md` — 16 achados: 3 fechados, 2 justificados, 11 → ações 2027. |
| **A4.5** | Vibração (pós-freeze) | Abr/27 | A3.9,A1.11 | Unidade de voo OK. |
| **A4.6** | Térmico (pós-freeze) | Abr/27 | A3.9,A1.11 | Estável. |
| **A4.7** | Choque (pós-freeze) | Abr/27 | A3.9,A1.11 | Sem danos. |
| **A4.8** | Campo (link final) | Mai/27 | A4.5 | Validado. |
| **A4.9** | Mock LRR | Mai/27 | A4.1,A4.5–A4.8 | Sem pendências críticas. |
| **A4.10** | Correções pós-LRR | Jun/27 | A4.9 | Ações fechadas. |
| **A4.11** | Investigar a nota de Design Implementation 2026 | Out–Nov/26 | - | **✅ Concluída em 03/12/26** (issue #74): `docs/compliance/analise-design-implementation-a4-11.md` — DI 72 vs mediana 84; avaliação é on-site; maior perda foi TRL (link LoRa, ~234 pts). |

#### 📚 EPIC A5 — Gestão de Conhecimento & Repo

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **A5.1** | `REFACTOR_PLAN.md` | Out/26 | - | **✅ Concluída em 03/12/26** (issue #58): `docs/planning/REFACTOR_PLAN.md`. |
| **A5.2** | Dossiê do setor | Nov/26–Fev/27 | A5.1 | Onboarding pronto. |
| **A5.3** | Saneamento/versionamento repo | Dez/26 | A1.10 | Tags v1.0/v2.0. |
| **A5.4** | Atualizar `docs/software.md` | Fev/27 | A1.10 | Reflete ESP-IDF+MAVLink2. |
| **A5.5** | CI (build+lint) dos produtos + componentes/exemplos do `dev-libraries` | Jan/27 | A1.1, A0.5 | Pipeline verde. |
| **A5.6** | Governança `dev-libraries` (CODEOWNERS, versionamento, pin por submódulo) | Jan/27 | A0.6 | Política documentada. |

### 🚁 Track B — Drone S&F (ferramenta do setor / missão secundária do Helike)

#### 🔌 EPIC B1 — Hardware

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **B1.1** | Integração ESP32-CAM, LoRa principal e 2º LoRa RX-only | Nov/26 | - | Câmera, dois rádios e antenas operacionais. |
| **B1.2** | Antenas do drone: omni no link GS + Yagi de discos down-looking no mapeamento | Nov/26 | B1.1 | Antenas instaladas e validadas em 915 MHz (VSWR/ganho/polarização). |

#### 📶 EPIC B2 — Firmware e Protocolo

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **B2.1** | ArduPilot companion | Dez/26 | B1.3 | Rodando. |
| **B2.2** | Bridge MAVLink↔LoRa (link GS + RX dedicado RX-only) | Jan/27 | B2.1 | Link GS e leitura de RSSI/SNR do RX dedicado OK. |
| **B2.3** | Comandos missão | Jan/27 | B2.2 | Executam corretamente. |
| **B2.4** | Heartbeat Drone↔Solo | Jan/27 | B2.2 | Detecção <5s. |

#### 🧭 EPIC B3 — Lógica de Missão

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **B3.1** | Alvo→centro grid | Fev/27 | B2.3 | Correto. |
| **B3.2** | Gerador waypoints NxN | Fev/27 | B3.1 | Grade gerada. |
| **B3.3** | Voo autônomo GUIDED | Fev/27 | B3.2 | Segue grade. |
| **B3.4** | Trigger câmera GPIO | Fev/27 | B3.3 | Foto por vértice. |
| **B3.5** | Metadados+RSSI/SNR | Mar/27 | B3.4 | RSSI/SNR do satélite (primário) e foguete (secundário) salvos por vértice, com GPS/atitude/ID. |
| **B3.6** | Fail-safe RTL | Mar/27 | B3.3 | Retorno automático. |

#### 🖥️ EPIC B4 — Solo e WebUI

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **B4.1** | Gateway pymavlink LoRa→JSON | Jan/27 | B2.2 | Decodifica e normaliza MAVLink; WebUI novo sem CSV legado. |
| **B4.2** | Mapa de calor RSSI/SNR | Fev/27 | B4.1 | Satélite (primário) e foguete (secundário) em tempo real. |
| **B4.3** | UI comandos missão | Fev/27 | B4.1 | Funcional. |

#### 🧪 EPIC B5 — V&V do Drone

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **B5.1** | Testes bancada | Mar/27 | B1–B4 | Integrados OK; piso de ruído com motores/ESC e isolamento entre os dois LoRa medidos. |
| **B5.2** | Voo manual assistido | Abr/27 | B5.1 | Estável. |
| **B5.3** | Voo grid autônomo | Mai/27 | B5.2 | Executou com fotos. |
| **B5.4** | Integrado satélite→drone→solo | Mai/27 | B5.3,A4.8 | 3 nós visíveis. |
| **B5.5** | Freeze drone | Mai/27 | B5.4 | Congelado. |

### 🎬 Track C — Produção, Divulgação e Documentação (pós-freeze)

#### 📄 EPIC C1 — Mission Report v2 (Quest 4)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **C1.1** | Matriz de gaps vs auditoria | Nov/26 | A4.4 | **✅ Concluída em 03/12/26** (issue #101): `docs/compliance/mr-v2-gap-matrix-c1-1.md` — 13 gaps mapeados, sequência C1.2→C1.7. |
| **C1.2** | Seção análise de materiais | Dez/26 | A3.6 | Justificativas completas. |
| **C1.3** | Expandir Conclusions + Future Work | Fev/27 | C1.1 | Seções completas. |
| **C1.4** | Gestão/time + organograma | Jan/27 | A5.2 | Documentado. |
| **C1.5** | Atualizar figuras (dashboards, mapa trajetória) | Mar/27 | A4.8 | Imagens em inglês e consistentes. |
| **C1.6** | Unificar tabelas + formatação | Abr/27 | C1.5 | Padrão uniforme. |
| **C1.7** | Mission Report v2 (Draft Jun/ Final Jul) | Jun–Jul/27 | A4.10, S2 | Cobertura balanceada (todo satélite). |

#### 🎨 EPIC C2 — Mission Patch & Identidade Visual (Quest 2)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **C2.1** | Brief (objetivos/audiência) | Nov/26 | - | **✅ Concluída em 03/12/26** (issue #108): `docs/branding/mission-patch-brief-c2-1.md` — conceito samara/SRAB, aprovado pelo lead. |
| **C2.2** | Iterações + validação não-membros | Dez/26–Fev/27 | C2.1 | Feedback incorporado. |
| **C2.3** | Variantes + exports (SVG/PNG/AI) | Mar/27 | C2.2 | Assets em alta resolução. |
| **C2.4** | Mockups (patch/camisa/backplate) | Abr/27 | C2.3 | Prontos para produção. |

#### 🎥 EPIC C3 — Pitch Video

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **C3.1** | Roteiro PT (com legenda EN no vídeo) | Abr/27 | A3.9 | Roteiro aprovado. |
| **C3.2** | Gravação/edição | Jun/27 | C3.1 | Vídeo edit whatever. |
| **C3.3** | Versão final | Jul/27 | C3.2 | Entregue. |

#### 🛠️ EPIC C6 — Frames 1P (Merch)

| ID | Tarefa | Janela | Depende | Critério de Sucesso |
|---|---|---|---|---|
| **C6.1** | Planejamento de Lote (Baseado no frame oficial) | Out/26 | A3.1 | Quantidade e custos definidos. |
| **C6.2** | Custeio unitário x preço venda | Dez/26 | C6.1 | Viabilidade financeira. |
| **C6.3** | Produção de Lote Merch (Usinagem IPRJ) | Dez/26 | A3.4 | Lote fabricado conforme design oficial. |
| **C6.4** | QA + embalagem | Jan/27 | C6.3 | Checklist aprovado. |

---

### ⏪ Cronograma Reverso (a partir de Set/2027)

- **Set/2027** — LASC 2027: lançamento.
- **Ago/2027** — Logística de Viagem.
- **Jul/2027** — Finalização do Mission Report v2.
- **Jun/2027** — Mission Report v2 e correções pós-LRR (C1.7, A4.10).
- **Mai/2027** — Qualificação concluída, LRR e freeze do Drone (A4.9, B5.5).
- **Abr/2027** — Qualificação V&V (vibração/térmico/choque).
- **Mar/2027** — **Construction Complete + Design Freeze** (A1.11, A2.8, A3.9).
- **Fev/2027** — Integração + testes desenvolvimento (A1.10, A2.7, A3.7–A3.8, B3).
- **Jan/27** — Firmware core + integração (A1.9, A2.4–A2.6, B1–B4).
- **Dez/26** — Componentes/Alpha, drivers, compliance/V&V (A0.3–A0.6, A1.7–A1.8, A2.3, A3.4, A4.3–A4.4) e Produção de Lote Merch (C6.3).
- **Nov/26** — Biblioteca compartilhada, drivers, aquisições (A0.1–A0.3, A1.3–A1.6, A2.2, A3.2–A3.3).
- **Out/26** — Setup, design, compliance, refactor plan (A1.1–A1.2, A2.1, A3.1–A3.2, A5.1). *Re-basear: A1.1 passou para Dez/26 (S3).*

---

### ⚠️ Matriz de Riscos e Contingência

| Risco | Impacto | Mitigação | Plano de Contingência |
|---|---|---|---|
| **Atraso migração ESP-IDF** | Médio | Componente `sensor_lsm6ds3` + issues #7–#12 já reduzem o risco; setup antecipado | Reduzir escopo de sensores; congelar firmware mínimo (Helike I não é fallback viável: hardware mudou) |
| **Drift entre `dev-libraries` e produtos** | Médio | Submódulo pinado + CI canário | Atualizar submódulo em janela controlada |
| **Atraso construção (não fechar Mar)** | Crítico | Compras Nov, usinagem Dez | Reduzir escopo / voar frame mínimo (Helike I não é fallback: EOL e hardware diferente) |
| **Falha link LoRa** | Médio | sync_word/SF adaptativo, taxas distintas | Reduzir grid ou beacons manuais |
| **Lead-time materiais (usinagem IPRJ)** | Médio | Alugar janela Dez, cotação antecipada | Substituir por similar local |
| **Lead-time produção gráfica/merch** | Baixo–Med | Cotação Nov/Dez, buffer Jul | Produzir menor lote ou postergar |
| **Qualificação falha pós-freeze** | Alto | Buffer Abr–Mai p/ retrabalho | Correções pontuais + reteste |
| **Reprovação LRR** | Crítico | Mock LRR Mai (A4.9/A7.5) | Força-tarefa p/ correções |
| **Capacidade insuficiente / sobreposição de papéis** | Alto | S1 (orçamento de capacidade) + redistribuir papéis antes do Kickoff | Sequenciar: satélite primeiro, drone pós-freeze |
| **Prazo oficial do Mission Report anterior ao previsto** | Alto | D4: edição não anunciada; planejar com cenário antecipado e revisar quando sair | Antecipar C1.1–C1.6 e congelar texto de V&V em Mai/27 |

## Método de execução (lean aplicado, 12/12/2026)

Decisão de método (lead, 12/12/26): o sistema de gestão existente (matriz de compliance,
gates, board, EPICs) já é o "sistema lean" do projeto — não criar camada de frameworks
paralela. Adota-se apenas o que ataca gargalo real (capacidade) ou cultura de qualidade:

1. **WIP limit no board:** cada pessoa com no máximo **2 tarefas `In Progress`
   simultâneas** (a 2×6 h/sem, mais que isso significa troca de contexto, não progresso).
   Tarefa nova só começa após mover/concluir uma das atuais. Aplica-se desde já; a
   análise S1 recalibra em Jan/27.
2. **A3 de meia página por gate** (Alpha, Beta, Integration, Freeze, V\&V, LRR):
   `Planejado → Aconteceu → Por que divergiu → O que muda`, anexado à issue do EPIC na
   semana do gate. Barato (30 min) e corrige a lição do Helike I (divergências
   descobertas tarde).
3. **5 Whys após falha de teste** (bancada/HIL/campo): causa raiz registrada na
   sub-issue antes de qualquer correção — corrige a classe do problema, não o sintoma.
4. **Checklists poka-yoke** para integração, calibração do deployer e procedimentos de
   bancada (mesmo princípio do checklist LRR, exigido pelo SCSM).
5. **Four-Box Business Case** (`four-box-business-case-helike-ii.tex`): artefato de
   aprovação/comunicação (lead, sponsors) — não é ferramenta de acompanhamento; não
   será revisado em cadência. Um lean canvas só se justifica para a frente C4/C5
   (divulgação/merch), onde existe "mercado" de fato.
