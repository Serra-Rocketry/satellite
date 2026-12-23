# Key points — Conversa com o Google AI sobre comunicação do payload

> **Origem:** resumo da conversa transcrita em `conversa_google_AI.md` (Google AI Studio), com anotações de verificação independente via busca web em inglês.
> **Data do resumo:** 30/09/2026 · **Projeto:** payload Serra Rocketry (satélite/foguete) + drone Linceu.
> **Atualização (21/12/2026):** a decisão D2 fixou a transmissão em **1 Hz nos 3 nós** (satélite, foguete e drone), mantendo o loop local em 5 Hz. As menções a "satélite a 5 Hz" abaixo descrevem a premissa original da conversa; ver D2 em [pontos_do_setor.md](pontos_do_setor.md).
> **Como ler:** os links em cada item indicam de onde veio a informação verificada.

---

## TL;DR

1. **Diagnóstico:** mandar CSV em texto pelo LoRa a 5 Hz é ineficiente (~120 B/pacote, airtime colado no teto da janela de 5 Hz).
2. **Solução em duas fases:** (a) trocar CSV por **struct binária empacotada** no ar, mantendo a WebUI intacta (o receptor reconstrói o CSV); (b) quando entra o drone **Linceu**, migrar para **MAVLink v2** com SYSID, porque aí passa a haver três nós no ar.
3. **Correções importantes** (ver seção final): as structs da IA são **69 B** e **75 B** (não 52 B e 71 B), e a configuração sugerida **SF8 + CR 4/7 não cabe em 5 Hz**.

---

## 1. Contexto inicial — MAVLink vs ELRS

- MAVLink **não é concorrente** do ELRS: MAVLink é protocolo de telemetria/comunicação; ELRS é um link de rádio RC que **pode transportar** MAVLink ([expresslrs.org/software/mavlink](https://www.expresslrs.org/software/mavlink/)).
- A comparação real é **modo CRSF (nativo) vs modo MAVLink embutido** do ELRS. ArduPilot confirma que ELRS usa CRSF e pode ser configurado para MAVLink com RC embutido ([ardupilot.org/copter/docs/common-tbs-rc.html](https://ardupilot.org/copter/docs/common-tbs-rc.html), [ardupilot.org/plane/docs/common-crsf-telemetry.html](https://ardupilot.org/plane/docs/common-crsf-telemetry.html)).
- Modo MAVLink do ELRS: elimina rádio de telemetria separado e permite GCS sem fio; porém tem overhead maior e exige baud de **460800** ([expresslrs.org/software/mavlink](https://www.expresslrs.org/software/mavlink/)) e versões específicas (v3.5+/v4.0+).
- **Relevância para o projeto:** o caminho escolhido foi *outro* — LoRa próprio (RFM95W), não ELRS. Essa primeira resposta serviu só de referência conceitual.

## 2. Diagnóstico do link atual (satélite → solo)

- Setup: LoRa 915 MHz, SF7, BW 125 kHz, CR 4/5, 17 dBm, sync word 0xF3, **pacote CSV de texto com 22 campos a ~5 Hz** (gravado também no LittleFS).
- Problema: CSV em texto gasta airtime, aumenta risco de colisão, reduz alcance efetivo e gasta mais bateria.
- **Conferido por cálculo próprio** (fórmula Semtech): CSV de ~120 B em SF7/CR 4/5 = **199,9 ms** de airtime — praticamente **no limite exato** dos 200 ms do período de 5 Hz, sem margem. Com ~140 B já estoura (230,7 ms). Fórmula e valores de calibração: ver seção "Anotações e fontes".

## 3. Recomendações da fase 1 (link satélite → solo)

- **Trocar CSV por struct binária empacotada** (`#pragma pack`) — menos bytes no ar = menos airtime = link mais estável.
- Truques: `team_id` como `uint16_t` (213 em vez de `"#213"`), remover `umi` (sempre 0) do ar, `state` e `parachute` como `uint8_t`.
- **Manter a WebUI intacta:** o receptor de solo reconstrói o **CSV de 24 colunas** exato via USB Serial, reinjetando o `0` da umidade, o `#` do Team ID e o RSSI medido localmente.
- Satélite continua gravando o CSV completo no LittleFS (flash local não sofre com banda).
- **Sobre protocolos padrão:** Protobuf/MessagePack/CBOR (~75 B, fácil manutenção, mas com metadados) e MAVLink nativo (~90 B) foram comparados; o veredito da IA para *máximo ganho* foi a **struct pura** (mínimo de bytes).

## 4. Hardware

- **ESP32-S3 + RFM95W** (RMF95W = chip Semtech SX1276). Datasheet: SF 6–12, BW 7,8–500 kHz, sensibilidade **-111 a -148 dBm**, link budget 168 dB ([PDF](https://cdn.sparkfun.com/assets/7/7/3/2/2/SX1276_Datasheet.pdf)).
- Código entregue pela IA: `payload.h` com a struct compacta, envio no satélite (`TelemetryTask.cpp`), reconstrução no receptor (`main.cpp`) e bloco de configuração de rádio (`setSpreadingFactor(8)`, `setCodingRate4(7)`...).

## 5. Fase 2 — o drone Linceu e a virada para MAVLink v2

- **Linceu:** drone do lab (ESP32 com **ArduPilot rodando direto no chip**, placa custom) + ESP32-CAM + módulo LoRa dedicado. Missão: voar até a última posição conhecida do foguete (ou posição simulada), fazer **grid NxN** tirando fotos e **medindo RSSI** do LoRa do foguete, e voltar sozinho (RTL) — para ajudar o recovery.
- Com 3 nós no ar (satélite + drone + base), struct pura sem identificação fica frágil → **MAVLink v2** com endereçamento nativo:
  - `SYSID 1` = satélite/foguete (5 Hz) · `SYSID 2` = Linceu (1–2 Hz, parâmetro `SYSID_THISMAV`) · `SYSID 255` = estação de solo.
- **Multiplexação temporal:** drone a 1–2 Hz para não colidir com o satélite a 5 Hz; canais/sync words diferentes como opção.
- **Comando manual:** botão na WebUI → string `CMD_LINCEU,lat,lon` pela serial → receptor empacota **`MAV_CMD_DO_REPOSITION` (#192)** → drone entra em **GUIDED** e navega até o ponto ([ardupilot.org/dev/docs/copter-commands-in-guided-mode.html](https://ardupilot.org/dev/docs/copter-commands-in-guided-mode.html)).
- **WebUI sem quebrar:** CSV ganha coluna de origem — linha `SAT,...` para o foguete e `DRO,LINCEU,...` para o drone ([doc do modo GUIDED](https://ardupilot.org/copter/docs/ac2_guidedmode.html)).
- **Grid + fotos:** ArduPilot navega o grid (`MAV_CMD_NAV_WAYPOINT`) e aciona um **GPIO** a cada vértice como gatilho do ESP32-CAM, que salva foto + RSSI no SD.

## 6. Fase 2 — arquitetura de software

- **Receptor de solo vira *transparent gateway*:** só copia bytes rádio ↔ serial, sem parsing, liberando CPU para o RFM95W.
- **Backend Python** usa **`pymavlink`** (`mavutil.mavlink_connection()`) para decodificar por `sysid` e mandar JSON via WebSocket ([mavlink.io/en/mavgen_python](https://mavlink.io/en/mavgen_python/index.html)).
- **Frontend React** recebe JSON e mantém dois marcadores no mapa (`rocketPos`, `dronePos`); botão dispara `command_linceu`.
- **Rotas avaliadas:** Rota A = MAVLink v2 (recomendada, encaixa no ArduPilot) · Rota B = Protobuf (mais fácil de manter, mas o ArduPilot não lê nativamente).

## 7. Pendências (a conversa terminou em aberto)

- Biblioteca MAVLink nos ESP32 ainda **não decidida** (C oficial via mavgen vs encapsulada).
- Próximo passo proposto (não executado): script Python escutando a serial com dados simulados chegando no React, ou o código C++ de empacotamento MAVLink no satélite.

---

## Anotações e fontes (verificação independente)

### Correção 1 — as structs não têm o tamanho anunciado

| Struct declarada | Tamanho real (`#pragma pack(1)`) |
|---|---|
| `TelemetryPacket` ("exatamente 71 bytes") | **75 bytes** |
| `CompressedTelemetry` ("Total exato: 52 bytes!") | **69 bytes** |

Para chegar de fato a ~52 B seria preciso comprimir mais: `lat`/`lon`/`alt` como inteiros escalados (como o próprio MAVLink faz, `lat = graus × 1e7`) ou fixed-point de 16 bits na IMU.

### Correção 2 — a configuração sugerida (SF8 + CR 4/7) não cabe em 5 Hz

Fórmula oficial Semtech (BW 125 kHz, CRC on, header explícito, preâmbulo 8), **calibrada** contra valores publicados — 20 B em CR 4/5: SF7 = 56,6 ms, SF8 = 102,9 ms, SF10 = 370,7 ms, SF11 = 741,4 ms (bateu). Janela de 5 Hz = **200 ms**.

| Cenário | Airtime | Cabe em 5 Hz? |
|---|---|---|
| CSV ~120 B, SF7, CR 4/5 (atual) | 199,9 ms | Limite exato, zero margem |
| CSV ~140 B, SF7, CR 4/5 | 230,7 ms | Não |
| Struct real 69 B, SF7, CR 4/5 | 128,3 ms | Sim |
| Struct real 69 B, SF8, CR 4/7 | 299,5 ms | **Não** |
| Struct "52 B", SF8, CR 4/5 | 184,8 ms | Sim (apertado) |
| Struct "52 B", SF8, CR 4/7 (sugerida) | 242,2 ms | **Não** |
| MAVLink ~90 B, SF8, CR 4/5 | 277,0 ms | Não |
| MAVLink ~90 B, SF8, CR 4/7 | 371,2 ms | Não |

**Conclusão:** a estimativa "~120 ms" da IA está subestimada em ~2×. Para manter 5 Hz: ficar em **SF7 + CR 4/5** com o binário (102–128 ms), ou usar **SF8 + CR 4/5** só se o pacote ficar em ~52 B (185 ms). Ganhar os +2,5 dB do SF8 **e** manter 5 Hz com CR 4/7 não é possível.

Ganho de sensibilidade por SF — fonte: [Semtech FAQ](http://semtech.com/design-support/faq) ("~2.5 dB improvement in sensitivity for each increase in SF", ao custo de dobrar a duração do símbolo). Datasheet do chip: [SX1276 (PDF)](https://cdn.sparkfun.com/assets/7/7/3/2/2/SX1276_Datasheet.pdf). Calculadoras: [embedwise](https://embedwise.com/calculators/lora-time-on-air/) · [bigdas](https://bigdas.com/tool/calculators/lora-airtime-calculator).

### Verificações que confirmaram a IA

- **Overhead do MAVLink v2 = 12 bytes** (10 de cabeçalho + 2 de checksum) — [mavlink.io/en/guide/serialization.html](https://mavlink.io/en/guide/serialization.html). A IA disse "11–12 bytes": correto.
- **`pymavlink` / `mavutil.mavlink_connection()`** é o caminho oficial — [mavlink.io/en/mavgen_python](https://mavlink.io/en/mavgen_python/index.html).
- **`MAV_CMD_DO_REPOSITION` (#192) é aceito em GUIDED** — [ardupilot.org/dev/docs/copter-commands-in-guided-mode.html](https://ardupilot.org/dev/docs/copter-commands-in-guided-mode.html).
- **ELRS + MAVLink** funciona como a IA descreveu, com baud 460800 — [expresslrs.org/software/mavlink](https://www.expresslrs.org/software/mavlink/).

### Riscos não mencionados na conversa

- **ArduPilot no ESP32 tem lacunas:** o porte oficial existe ([AP_HAL_ESP32 README](https://github.com/ArduPilot/ardupilot/blob/master/libraries/AP_HAL_ESP32/README.md)), mas **GPIO driver**, DShot, pin remapping e logging em SD aparecem como *future development* / não funcionais. Como o grid depende de **acionar um GPIO** para o gatilho da foto, validar antes.
- **`msg.get_msgbuf()[-1]` como RSSI é frágil** — o RSSI não é campo de `GLOBAL_POSITION_MESSAGE`; ler o RSSI do link no receptor e anexar (ou `RADIO_STATUS`).
- **Gatilho de câmera tem caminho nativo:** `MAV_CMD_DO_SET_CAM_TRIGG_DIST` ([ardupilot.org/dev/docs/mavlink-camera.html](https://ardupilot.org/dev/docs/mavlink-camera.html)) — o GPIO é alternativa, não a única opção.
- **Localização por RSSI é viável e já medida na literatura:** erros de **~4 m** (865 MHz, [VTC2022 Polimi](https://re.public.polimi.it/bitstream/11311/1220294/1/VTC2022_Spring_final.pdf)), **< 10 m** ([sensorfusion.se DSAR](http://sensorfusion.se/projects/digitized-search-and-rescue/)), **5–10 m** ([MDPI RS 16/16/3031](https://www.mdpi.com/2072-4292/16/16/3031)); mais pontos de medida melhoram de 2 a 6× ([MDPI Sensors 25/17/5452](https://www.mdpi.com/1424-8220/25/17/5452)) — o que valida o grid NxN.
- **Protobuf em MCU** é viável via [nanopb](https://github.com/nanopb/nanopb/blob/master/docs/index.md), com overhead de tags por campo.
