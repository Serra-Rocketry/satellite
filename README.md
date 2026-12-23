# Satellite — Serra Rocketry

[![firmware-ci](https://github.com/Serra-Rocketry/satellite/actions/workflows/firmware-ci.yml/badge.svg?branch=dev)](https://github.com/Serra-Rocketry/satellite/actions/workflows/firmware-ci.yml)

Repositório do subsistema de satélite da Serra Rocketry.

## Missões

| Missão | Status | Referência |
|---|---|---|
| SR-Coutinho (#261) | EOL | branch `sr-coutinho` · tag `sr-coutinho/eol` |
| Helike I (#213) | EOL | branch `helike-i` · tag `helike-i/eol` / `v2.0.0` |
| Helike II | Em desenvolvimento | branch `dev` → `main` |

A `main` foi reiniciada para o **Helike II** (firmware novo em ESP-IDF/FreeRTOS,
consumindo os componentes do `dev-libraries`). O código do Helike I permanece
congelado em `helike-i` / tag `helike-i/eol`. O desenvolvimento do Helike II
acontece na branch `dev`, integrada na `main`.

## Documentação

- [Planejamento do Helike II](docs/planning/README.md) — decisões, Gantts, fluxograma e riscos
- [Dialect MAVLink](protocol/helike.xml) — fonte única de `HELIKE_STATE`, `ROCKET_STATE` e `DRONE_STATE`
- [`dev-libraries`](https://github.com/Serra-Rocketry/dev-libraries) — componentes ESP-IDF compartilhados

## Firmware

Projeto PlatformIO ESP-IDF em `firmware/` (env `helike_s3`, alvo ESP32-S3).
Inicialize o submódulo e compile:

```bash
git submodule update --init --recursive
pio run -d firmware -e helike_s3
```

Testes de host (Unity) e baseline virtual em QEMU (loop 5 Hz):

```bash
pio test -d firmware -e native
firmware/tools/run_qemu_baseline.sh
```

O CI (`.github/workflows/firmware-ci.yml`) roda `host-tests`, `qemu-baseline`,
build/lint `helike_s3` e o canário de drift do `dev-libraries`.
