# S1 — Orçamento bottom-up de capacidade (LASC 2027)

> Sub-issue do EPIC #27. Gerado em 03/12/2026. Fonte do escopo:
> `docs/planning/pontos_do_setor.md`. Decisão registrada: **manter o cronograma
> e registrar o excesso como risco de atraso** (sem replanejar agora).

## 1. Premissas

| Premissa | Valor | Fonte |
|---|---|---|
| Membros ativos do setor | 2 (Vinicius + Pablo, trabalho conjunto) | Lead, 03/12/26 |
| Horas por membro | 6 h/semana | Lead, 03/12/26 |
| Capacidade do setor | **12 h/semana** (24 h/pessoa/mês) | cálculo |
| Horizonte | Dez/26 → Set/27 (LASC), 38 semanas úteis | cronograma |
| Capacidade total | **456 h** | cálculo |
| Interpretação do limite 0,8 | fração da capacidade semanal comprometida; janelas > 0,8 = sobrecarga | diretriz SCSM/lead — decidida com o lead |

> Nota: ainda **não existe** levantamento formal de esforço por tarefa; as
> estimativas abaixo são de head, agregadas por EPIC, com premissa de trabalho
> em conjunto nos dois membros. Recalibrar ao final de Dez/26 com horas reais.

## 2. Demanda bottom-up por janela

| Janela | Demanda (h) | Capacidade (h) | Utilização | Status vs 0,8 |
|---|---|---|---|---|
| Dez/26 | ~159 | 36 | **4,42** | ⛔ **sobrecarga crítica** |
| Jan/27 | ~72 | 48 | **1,50** | ⛔ sobrecarga |
| Fev/27 | ~55 | 48 | **1,15** | ⛔ sobrecarga |
| Mar/27 | ~31 | 48 | 0,65 | ✅ |
| Abr/27 | ~33 | 48 | 0,69 | ✅ |
| Mai/27 | ~41 | 48 | **0,85** | 🟡 levemente acima |
| Jun/27 | ~35 | 48 | 0,73 | ✅ |
| Jul/27 | ~33 | 48 | 0,69 | ✅ |
| Ago/27 | ~19 | 48 | 0,40 | ✅ |
| Set/27 (pré-LASC) | ~12 | 36 | 0,33 | ✅ |
| **Total** | **~490 h** | **456 h** | **1,07** | ⛔ acima da capacidade total |

Composição estimada da demanda por EPIC (h): A0 ~55 (Dez), A1 ~70, A2 ~70,
A3 ~64, A4 ~52, A5 ~20, B ~46 (pós-freeze, parcial), C ~66, S ~33.
> Track B orçada como **parcial** de Mai–Jul; o S1 exige sequenciar drone
> **depois do freeze** (§6.7 do AGENTS.md) — se B rodar antes, Mai/27 estoura mais.

## 3. Leitura e riscos

1. **Gate Alpha (20/12/26) inviável como escopado:** A0 (componentes + CI + tag)
   + A1 (migração) + A2 (XML/MAVLink/encoder) em 3 semanas × 12 h = 4,4× a
   capacidade. **Decisão (03/12/26): manter as datas e registrar como risco de
   atraso**, sem replanejar agora. Consequência provável: Alpha vira "baseline
   parcial" (A1 base) com A0.4–A0.6 e A2.1–A2.3 deslizando pra Jan/27.
2. **Jan–Fev/27 também acima de 1,0:** o atraso de Dez empurra carga pra
   Beta (31/01) e Integration (28/02) — mesma natureza de risco.
3. **Total do ciclo 1,07× a capacidade:** mesmo sem drone completo, o ciclo
   TODO está acima de 100%. Não há folga para imprevistos; qualquer dano ou
   retrabalho pós-V&V consome a margem de Ago/Set.
4. **Kickoff já ocorreu (30/11) sem o orçamento fechado** — registrar na
   issue do EPIC que o gate de capacidade ficou pendente desta tarefa.
5. **Mitigação sem replanejar (registrada):** caçar horas reais em Dez para
   recalibrar; priorizar por caminho crítico (A1 → A2 → A3) e deixar C/B
   por último; usar as janelas soltas de Ago/Set como absorvedoras de atraso.

## 4. Próximo passo

Recalibrar com horas reais em Jan/27 e revisar antes do gate Beta. Se a
utilização de Jan continuar > 1,0 com dados reais, escalar ao lead a decisão
de replanejar (D-replan) ou aumentar horas.
