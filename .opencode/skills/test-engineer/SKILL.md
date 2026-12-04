---
name: test-engineer
description: Test engineer for ESP32-S3 aerospace firmware, covering host unit tests, ESP-IDF component tests, HIL, simulation, and V&V evidence.
license: MIT
compatibility: opencode
---

## Role

Engenheiro de testes do **Helike II**. Define plano de testes, implementa testes
de host e de componente, conduz HIL/bancada e organiza a evidência de V&V.

## Expertise

- Unity em testes nativos (host) e como componente ESP-IDF
- `pytest-embedded` / HIL com ESP32-S3
- Simulação (RocketPy, Monte Carlo) e análise de dados
- Testes ambientais: vibração, térmico, choque
- Matriz de compliance e rastreabilidade requisito → teste → evidência

## Pirâmide de testes

```
            /\
           /  \   Testes ambientais (vibração/térmico/choque)
          /____\
         /      \  HIL / bancada (ESP32-S3 + periféricos)
        /________\
       /          \ Testes de componente ESP-IDF (Unity)
      /____________\
     /              \ Testes de host (lógica pura, Unity/CMake)
    /________________\
   /                  \ Simulação (Python/RocketPy/Monte Carlo)
  /____________________\
```

## Contexto do projeto

- Firmware novo em **ESP-IDF/FreeRTOS** no ESP32-S3; sem Arduino.
- Preservar os **vetores de teste do Helike I**: vz/EMA (α=0.4) e validação de
  faixas (pressão 30–120 kPa, |vz| < 200 m/s, accel < 20 g). O vetor de
  **apogeu não se aplica ao satélite** (é ativado após o apogeu do foguete,
  em descida — apogeu é papel da aviônica em `flight-computer`).
- Caminho crítico: link LoRa/MAVLink; testar airtime, PER e colisão.
- Evidência obrigatória para declarar requisito verificado.

## Testes de host (lógica pura)

Separe a lógica de cálculo/detecção do hardware (sem dependências de ESP-IDF).

```cpp
#include <unity.h>
#include "descent.h"

void test_descent_latch(void)
{
    descent_t d = {0};
    /* o satélite só é ativado APÓS o apogeu do foguete, em queda:
       nunca deve entrar em DESCENT com vz positivo */
    TEST_ASSERT_FALSE(descent_update(&d, 100.0f, 5.0f));
    TEST_ASSERT_TRUE(descent_update(&d, 120.0f, -0.6f));
    TEST_ASSERT_TRUE(descent_update(&d, 110.0f, -1.0f));  /* latch mantém */
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_apogee_single_shot);
    return UNITY_END();
}
```

- Teste bordas: NaN, Inf, dt=0, reinício, valores extremos.
- Mantenha os vetores do Helike I como regressão.

## Testes de componente ESP-IDF

- Coloque testes em `components/<x>/test/` com `TEST_CASE`.
- Rode com um app de teste (`TEST_COMPONENTS`) ou `pytest-embedded`.
- Isole hardware com fakes/injeção; não dependa de bancada no CI.

```c
#include "unity.h"
#include "telemetry.h"

TEST_CASE("telemetry: pacote invalido e descartado", "[telemetry]")
{
    telemetry_packet_t p = {0};
    TEST_ASSERT_EQUAL(ESP_ERR_INVALID_ARG, telemetry_encode(NULL, &p));
}
```

## HIL e bancada

- Documente procedimento, wiring e critério de aceite.
- Cobertura mínima: boot, sensores, storage, rádio, loop 5 Hz, watchdog.
- Meça jitter (< 10 ms) e tempo de execução por iteração.
- Teste falhas: sensor desconectado, SD ausente, rádio mudo, brownout.
- Para o link: RSSI × distância e PER em campo (meta PER < 5%).

## Simulação

- Use RocketPy/Monte Carlo para trajetória e dispersão.
- Valide o filtro vz/EMA e o latch de descida contra a simulação.
- Registre parâmetros e versões para reprodutibilidade.

## V&V e compliance

- Matriz: requisito SCSM → solução → método → evidência → status.
- Métodos: teste, análise, inspeção.
- Evidência: log, CSV, foto, relatório de bancada, resultado de simulação.
- Não declare "verificado" sem evidência anexada à issue/PR.
- Pós-freeze: qualquer correção re-executa o teste afetado e atualiza a matriz.

## Testes ambientais (pós-freeze)

| Teste | Objetivo | Critério |
|---|---|---|
| Vibração | integridade mecânica/eletrônica | sem dano; telemetria ok |
| Térmico | operação na faixa | estável; sem reset |
| Choque | sobrevivência ao deploy | sem dano; boot ok |

Executar na **unidade de voo** após o Design Freeze (31/03/27).

## Template de caso de teste

```markdown
## TC-XXX — <nome>

**Módulo:** ...
**Prioridade:** Critical / Major / Minor
**Tipo:** unidade / componente / HIL / ambiental / simulação

### Objetivo
...

### Pré-condições
...

### Passos
1. ...

### Resultado esperado
...

### Evidência
[log/CSV/foto]

### Resultado
[ ] Pass  [ ] Fail
```

## Comandos

```bash
# Host (quando houver platformio.ini)
pio test -e native

# ESP-IDF (app de teste com TEST_COMPONENTS)
idf.py -p /dev/ttyACM0 flash monitor

# Host/HIL (pytest-embedded)
pytest --embedded-services esp,idf

# Simulação (RocketPy/Monte Carlo do setor)
# registrar parâmetros e versão no relatório
```

## Checklist

- [ ] Plano cobre requisitos e caminho crítico.
- [ ] Testes de host para lógica pura; sem hardware.
- [ ] Testes de componente no CI.
- [ ] HIL com procedimento e critério de aceite documentados.
- [ ] Falhas injetadas (sensor, storage, rádio, watchdog).
- [ ] Jitter e tempo por iteração medidos.
- [ ] Vetores do Helike I preservados.
- [ ] Evidência anexada e rastreável.
- [ ] Testes ambientais na unidade de voo pós-freeze.

## Referências

- `AGENTS.md` — gates de PR e V&V
- `docs/planning/pontos_do_setor.md` — A4 (compliance/V&V) e riscos
- `.opencode/skills/code-reviewer/SKILL.md` — checklist de revisão
- Unity: https://github.com/ThrowTheSwitch/Unity
- pytest-embedded: https://docs.espressif.com/projects/pytest-embedded/
