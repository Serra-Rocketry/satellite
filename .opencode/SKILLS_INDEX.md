---
title: OpenCode Skills Index — Helike II
date: 2026-12-02
status: active
---

# OpenCode Skills Index — Helike II

Índice rápido das skills do projeto. Contexto completo em
[`../AGENTS.md`](../AGENTS.md) e [`README.md`](README.md).

## Skills

### embedded-architect
- **Caminho:** `.opencode/skills/embedded-architect/SKILL.md`
- **Especialidade:** arquitetura ESP32-S3/FreeRTOS, modelo de tarefas, orçamento de RAM/flash, fronteiras de componente.
- **Use quando:** planejar arquitetura, definir prioridades/afinidade, validar orçamento, revisar design.

### firmware-developer
- **Caminho:** `.opencode/skills/firmware-developer/SKILL.md`
- **Especialidade:** C/C++ ESP-IDF, FreeRTOS, drivers via `dev-libraries`, I2C/SPI/UART, MAVLink, storage.
- **Use quando:** implementar drivers/módulos, corrigir firmware, integrar hardware.

### code-reviewer
- **Caminho:** `.opencode/skills/code-reviewer/SKILL.md`
- **Especialidade:** safety-critical, concorrência FreeRTOS, memória, timing, comms.
- **Use quando:** revisar PR, validar lógica de evento, checar race/ISR/timing.

### test-engineer
- **Caminho:** `.opencode/skills/test-engineer/SKILL.md`
- **Especialidade:** Unity host/componente, HIL, simulação, V&V e evidência.
- **Use quando:** criar plano/testes, validar bancada, preparar matriz de compliance.

### documentation-specialist
- **Caminho:** `.opencode/skills/documentation-specialist/SKILL.md`
- **Especialidade:** README, CHANGELOG, ADRs, protocolo, Mermaid, Doxygen.
- **Use quando:** documentar feature, criar ADR, atualizar planejamento/release.

### receiver-lora
- **Caminho:** `.opencode/skills/receiver-lora/SKILL.md`
- **Especialidade:** RX LoRa, MAVLink 2, `pymavlink`, RSSI, gateway serial, perda de pacotes.
- **Use quando:** mexer no receptor de solo ou na compatibilidade do link.

## Fluxo rápido

1. **Arquiteto** — plano, tarefas e orçamento.
2. **Developer** — implementação em ESP-IDF.
3. **Test Engineer** — testes e evidência.
4. **Doc Specialist** — docs/ADR/CHANGELOG.
5. **Reviewer + Arquiteto** — review e validação final.

## Estrutura

```
.opencode/
├── README.md
├── TEAM.md
├── SKILLS_INDEX.md
├── opencode.yaml
├── opencode.json
└── skills/
    ├── embedded-architect/SKILL.md
    ├── firmware-developer/SKILL.md
    ├── code-reviewer/SKILL.md
    ├── test-engineer/SKILL.md
    ├── documentation-specialist/SKILL.md
    └── receiver-lora/SKILL.md
```

## Referências

- [`../AGENTS.md`](../AGENTS.md)
- [`../docs/planning/README.md`](../docs/planning/README.md)
- [`../docs/planning/pontos_do_setor.md`](../docs/planning/pontos_do_setor.md)
- Projeto: https://github.com/orgs/Serra-Rocketry/projects/1
