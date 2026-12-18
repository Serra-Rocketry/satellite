# OpenCode Skills — Helike II

Skills e workflows para o desenvolvimento do **Helike II** (LASC 2027), o
satélite da Serra Rocketry. O firmware é novo em **ESP-IDF/FreeRTOS** sobre
**ESP32-S3**; o drone S&F é ferramenta do setor / missão secundária.

> Este diretório cobre **workflows e especialidades**. Para comandos, convenções
> e regras do repositório, leia [`../AGENTS.md`](../AGENTS.md).

## Estrutura

```
.opencode/
├── README.md             # este arquivo
├── TEAM.md               # papéis, workflows e matriz RACI
├── SKILLS_INDEX.md       # índice rápido das skills
├── opencode.yaml         # configuração/metadata das skills
├── opencode.json         # schema do opencode
└── skills/
    ├── embedded-architect/SKILL.md
    ├── firmware-developer/SKILL.md
    ├── code-reviewer/SKILL.md
    ├── test-engineer/SKILL.md
    ├── documentation-specialist/SKILL.md
    └── receiver-lora/SKILL.md
```

## Skills

| Skill | Use quando |
|---|---|
| `embedded-architect` | arquitetura, modelo de tarefas, orçamento de RAM/flash, fronteiras de componente |
| `firmware-developer` | implementar drivers/módulos ESP-IDF, FreeRTOS, I2C/SPI/UART, MAVLink |
| `code-reviewer` | revisar PR safety-critical: memória, concorrência, timing, comms |
| `test-engineer` | plano de testes, host/componente ESP-IDF, HIL, V&V, simulação |
| `documentation-specialist` | README, CHANGELOG, ADRs, protocolo, diagramas Mermaid |
| `receiver-lora` | receptor de solo, MAVLink 2 sobre LoRa, RSSI, gateway serial |

## Workflows

### Nova feature

```
Architect (plano + orçamento)
  → Developer (implementação)
  → Test Engineer (testes)
  → Documentation Specialist (docs/ADR)
  → Code Reviewer (review)
  → Architect (validação final)
  → merge em dev
```

### Bug fix

```
Developer (diagnóstico/correção)
  → Test Engineer (validação)
  → Code Reviewer (review rápido)
  → Documentation Specialist (CHANGELOG)
```

### Refatoração arquitetural

```
Architect (ADR)
  → Developer (implementação)
  → Test Engineer (regressão)
  → Code Reviewer (multi-camada)
  → Documentation Specialist (docs + migration)
```

Detalhes e RACI: [`TEAM.md`](TEAM.md).

## Checklist de review (resumo)

- [ ] Compila para ESP32-S3 (quando houver firmware).
- [ ] Testes de host/componente passam.
- [ ] Sem item Critical (memória, race, UB, timing).
- [ ] `esp_err_t` verificado; falhas degradam com segurança.
- [ ] Sem alocação dinâmica no caminho crítico.
- [ ] Watchdog alimentado; jitter < 10 ms.
- [ ] Parâmetros LoRa/MAVLink compatíveis com o solo.
- [ ] Docs/CHANGELOG/ADR atualizados.
- [ ] Submódulo `dev-libraries` pinado, sem drift.

## Contexto do projeto

- **MCU:** ESP32-S3 (S3FH4R2), dual-core, 512 KB SRAM, 2 MB PSRAM, 4 MB flash.
- **Firmware:** ESP-IDF/FreeRTOS; sem Arduino.
- **Sensores:** NEO-M8N, BME280 (satélite), BMP280/BMP390 (foguete), LSM6DS3 (D11), RFM95W, MicroSD.
- **Comunicação:** MAVLink 2 sobre LoRa; dialect XML como fonte única.
- **Storage:** MicroSD primário + fallback LittleFS.
- **Bibliotecas:** `dev-libraries` por submódulo pinado.

## Adicionar/atualizar skill

1. Crie/edite `.opencode/skills/<nome>/SKILL.md`.
2. Use o frontmatter:

```markdown
---
name: <nome>
description: <descrição curta>
license: MIT
compatibility: opencode
---
```

3. Atualize `SKILLS_INDEX.md` e `opencode.yaml`.
4. Se a mudança afetar o processo, atualize também `TEAM.md` e `AGENTS.md`.

## Referências

- [`../AGENTS.md`](../AGENTS.md) — regras e convenções do repositório
- [`../docs/planning/README.md`](../docs/planning/README.md) — planejamento
- [`../docs/planning/pontos_do_setor.md`](../docs/planning/pontos_do_setor.md) — decisões/EPICs/riscos
- `dev-libraries`: https://github.com/Serra-Rocketry/dev-libraries
- Projeto: https://github.com/orgs/Serra-Rocketry/projects/1
