# A4.4 — Achados abertos do Mission Report 2026 (fechados/justificados)

> Sub-issue do EPIC #16. Consolidado em 03/12/2026 a partir de:
> `mission-report/PENDENCIAS-EQUIPE.md` (9 achados abertos da auditoria
> 2026-08-05), `mission-report/MELHORIAS-PENDENTES.md` (2 pendentes),
> auditoria final (`audit/2026-08-05-auditoria-final.md`), análise da DI
> (A4.11) e matriz de compliance (A4.1). Cada achado recebe **disposição**:
> `FECHADO` (resolvido), `JUSTIFICADO` (decisão registrada) ou `→ AÇÃO 2027`
> (tarefa rastreada).
>
> Cadeia da verdade declarada em 06-ago-2026: valores do notebook **commitado**
> (1520,5 m / 184,3 m / 111,4 s / 13,33 m/s) são a verdade do MR; a re-rodada
> de 27-jul foi descartada e NÃO se re-roda o notebook.

## 1. Achados da auditoria (PENDENCIAS-EQUIPE §3)

| # | Achado | Disposição | Justificativa/ação |
|---|---|---|---|
| 1 | **"(PASS, FS 1.5)" vs notebook** — notebook imprime REPROVADO estrito (13,336 > 13,333) e MC max dá FS real 1,40 (P95 13,87 → 1,44); MR afirma "confirming the 1.5 safety factor" | `→ AÇÃO 2027` (C1.5) | MR v2 declara os dois: valor nominal 13,33 m/s no alvo de 20 m/s com FS 1,5 **nominal**, e MC (P95 1,44, max 1,40) como **sensibilidade** — exatamente o critério "Assumptions and Sensitivity" da rubrica (30 pts). Honestidade > arredondamento conveniente. |
| 2 | **Drop tests "experimentais" com valores simulados** — valores que no ENMC são simulação descritos como campanhas instrumentadas; "1000 m drop" sem evidência de teste real | `→ AÇÃO 2027` (C1.5 + A3.7) | No MR v2, **separar rigidamente** `simulated` de `measured` (rastreável ao ENMC/notebook); e executar drop tests reais (A3.7: 3 quedas válidas) para substituir o claim. |
| 3 | **Autonomia inconsistente** ("about 9 h" vs ">5 h / ≈2×") | `FECHADO` | Correção de consistência 05-ago-2026: verdade = bateria **1300 mAh, >5 h, margem ~2×** aplicada em todos os lugares. |
| 4 | **SPoF contraditório** ("no critical single points of failure" vs "losing a single wing is mission-critical degradation") | `→ AÇÃO 2027` (C1) | Reformular no v2: "no single point of failure among electronics; loss of one wing is a degraded-but-survivable mode" — e entrar no FMECA como modo de falha ranqueado. |
| 5 | **Monte Carlo 100 iterações** (< ~1000 para P95 estatisticamente sólido) | `JUSTIFICADO` | Reportado no MR como limitação metodológica declarada ("pendências honestas"). Para o MR v2 (C1), rodar N ≥ 1000 e elevar a análise — cobre 30 pts de Sensitivity. |
| 6 | **REC 10.1.5: deploy a 1.520,5 m AGL (1,4% acima do guideline de 1.500 m)** | `JUSTIFICADO` | Nota declarada no MR; decisão de margem é do LRR. Alvo 2027: deploy ≤ 1.500 m (A3.9 — teste de ejeção horizontal). |
| 7 | **REC 10.2.1: "keep LASC apprised" pendente** | `FECHADO` | Follow-up pós-evento; renovar na inscrição 2027 (S2). |
| 8 | **Test 4 (~200 m, Asa3 2 asas) pendente antes do LRR** | `→ AÇÃO 2027` (A3.8) | Vira tarefa formal do Helike II (A3.8, Fev/27). |
| 9 | **Dashboards com janela "20–45 m/s" contradizem o texto** (`fig_asa3_lrr.png`, `fig_test2_sim.png`) | `FECHADO` (2026) | Janela rígida removida do texto; legendas ajustadas. MR v2: **regenerar** dashboards sem axhspan 20–45 (C1.5), risco de drift de valores documentado. |

## 2. Melhorias pendentes do MR (MELHORIAS-PENDENTES.md)

| # | Achado | Disposição | Ação |
|---|---|---|---|
| 10 | Tabela comparativa competitiva (paraquedas × airbag × SRAB) ausente | `→ AÇÃO 2027` (C1.2) | Entrar na seção de materiais/análise do MR v2. |
| 11 | Tom oscila entre acadêmico e pessoal nas seções técnicas | `→ AÇÃO 2027` (C1.6) | Revisão editorial do MR v2. |

## 3. Achados novos pós-scoreboard (A4.11 + A4.1)

| # | Achado | Disposição | Ação |
|---|---|---|---|
| 12 | **Successful Communication = 0** (link LoRa falhou em voo) — −~100–150 pts de TRL | `→ AÇÃO 2027` (A2) | Caminho crítico do Helike II: MAVLink sobre LoRa com airtime dimensionado (D2) + A2.4–A2.7. |
| 13 | **Successful Recovery em branco** (sem pontuação) | `→ AÇÃO 2027` (A3.7–A3.9, A4.8) | Provar recuperação + comunicação integrada; declarar recovery no LRR. |
| 14 | DI 72 vs mediana 84 (podium fraco, LSARPs, robustez, SRAD, afterthought) | `→ AÇÃO 2027` | Detalhado em `analise-design-implementation-a4-11.md` §5. |
| 15 | Apêndices FMECA + Hazard Analysis (novos no SCSM Ed. 7) não existiam | `→ AÇÃO 2027` (A4.3/A4.4/C1) | 🔴 marcador na matriz A4.1; planejar desde o início. |
| 16 | Al 6060 fora da lista PQB 7.1.6; anodização dura indefinida | `→ AÇÃO 2027` (C1.2, A3.10/A3.11) | 🔴 marcadores na matriz A4.1. |

## 4. Resumo

- **FECHADO:** 3 (autonomia, REC 10.2.1, dashboards).
- **JUSTIFICADO:** 2 (Monte Carlo 100 it, deploy 1520,5 m — decisões registradas).
- **→ AÇÃO 2027:** 11, todas rastreadas em tarefas existentes (C1, A2, A3.7–A3.9, A4.3, matriz A4.1).

> Correção colateral (03/12/26): a matriz A4.1 classificava a recuperação do
> Helike como **dependente**; o MR (sec-architecture) mostra que é
> **independente** (SRAB passiva). Linhas REC 10.1.2–10.1.6 corrigidas.
