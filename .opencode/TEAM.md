# Equipe e Workflows — Helike II

Documento de papéis, workflows e revisão para o desenvolvimento do **Helike II**
(LASC 2027). Complementa [`../AGENTS.md`](../AGENTS.md) e [`README.md`](README.md).

## Papéis (skills)

| Papel | Skill | Responsabilidade |
|---|---|---|
| Arquiteto | `embedded-architect` | arquitetura, tarefas, orçamento, fronteiras |
| Desenvolvedor | `firmware-developer` | implementação ESP-IDF/FreeRTOS |
| Revisor | `code-reviewer` | safety, concorrência, memória, timing |
| Testador | `test-engineer` | plano, testes, HIL, V&V |
| Documentação | `documentation-specialist` | README, CHANGELOG, ADR, protocolo |
| Link/Solo | `receiver-lora` | receptor, MAVLink/LoRa, gateway |

## Workflows

### Nova feature

```
1. Architect: plano, modelo de tarefas, orçamento de RAM/flash
2. Developer: implementação + testes de host
3. Test Engineer: testes de componente/HIL
4. Doc Specialist: docs, ADR (se aplicável), CHANGELOG
5. Code Reviewer: review (Critical/Major/Minor)
6. Architect: validação final
7. Merge em dev
```

### Bug fix

```
1. Developer: diagnóstico e correção
2. Test Engineer: reprodução e validação
3. Code Reviewer: review rápido (foco em safety)
4. Doc Specialist: CHANGELOG (Fixed)
5. Merge em dev
```

### Refatoração arquitetural

```
1. Architect: ADR + plano de migração
2. Developer: implementação
3. Test Engineer: regressão
4. Code Reviewer: review multi-camada
5. Doc Specialist: docs + migration guide
6. Merge em dev
```

## Matriz RACI (resumo)

| Atividade | Architect | Developer | Reviewer | Tester | Doc |
|---|:---:|:---:|:---:|:---:|:---:|
| Definir arquitetura | R/A | C | C | I | I |
| Estimar recursos | A | R | I | I | I |
| Implementar drivers | C | R/A | C | I | I |
| Testes de host/componente | I | C | I | R/A | I |
| HIL / bancada | I | C | C | R/A | I |
| Code review | A | I | R | C | I |
| Safety review | A | I | R | R | I |
| Docs/ADR/CHANGELOG | C | I | I | I | R/A |

Legenda: R = executa; A = responsável final; C = consultado; I = informado.

## Revisão multi-camada

### Camada 1 — automatizada

```bash
pio run                 # quando houver platformio.ini
pio test -e native
pio check --severity=high
idf.py build
pytest --embedded-services esp,idf
```

### Camada 2 — code-reviewer

- Memória: overrun, null, overflow, variável não inicializada.
- Concorrência: race, deadlock, ISR safety, prioridades.
- Erros: `esp_err_t` verificado; falha degrada com segurança.
- Timing: sem bloqueio no loop de 5 Hz; watchdog.
- Comms: LoRa/MAVLink compatíveis; airtime (D2).

### Camada 3 — embedded-architect

- Modelo de tarefas e afinidade de core.
- Orçamento de RAM/flash/PSRAM.
- Fronteiras de componente e uso do `dev-libraries`.
- Impacto em link e fault tolerance.

### Camada 4 — test-engineer

- Cobertura de bordas e injeção de falha.
- HIL documentado e evidência anexada.
- Vetores do Helike I preservados.

### Camada 5 — documentation-specialist

- README/CHANGELOG/ADR/protocolo atualizados.
- Mermaid renderiza; links válidos.
- Decisões (D#) refletidas no planejamento e no board.

## Severidade

| Nível | Exemplos | Ação |
|---|---|---|
| Critical | corrupção de memória, race, UB, evento sem guarda, violação de timing | bloqueia merge |
| Major | erro não tratado, leak, abstração ruim, >20% do orçamento | request changes |
| Minor | estilo, doc, otimização não crítica | approve com comentários |

## Comandos por tarefa

```text
"@embedded-architect valide o modelo de tarefas e o orçamento"
"@firmware-developer implemente o driver X via dev-libraries"
"@test-engineer crie os testes e a evidência de V&V"
"@code-reviewer revise o PR focando em concorrência e timing"
"@documentation-specialist atualize o ADR e o CHANGELOG"
"@receiver-lora valide a compatibilidade do link com o solo"
```

## Referências

- [`../AGENTS.md`](../AGENTS.md) — regras, gates e convenções
- [`../docs/planning/pontos_do_setor.md`](../docs/planning/pontos_do_setor.md) — decisões/EPICs/riscos
- [`../docs/planning/Fluxograma-Tarefas.md`](../docs/planning/Fluxograma-Tarefas.md) — dependências
- Projeto: https://github.com/orgs/Serra-Rocketry/projects/1
