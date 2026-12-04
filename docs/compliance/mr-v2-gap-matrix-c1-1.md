# C1.1 — Matriz de gaps: Mission Report v2 vs SCSM Ed. 7 R2

> Tarefa **C1.1** do EPIC #24 — [C1] Mission Report v2. Gerada em 03/12/2026.
> Fontes: `sec-*.tex` do MR 2026 (`~/Documentos/mission-report/`),
> `achados-abertos-a4-4.md` (16 achados), `analise-design-implementation-a4-11.md`,
> matriz de compliance A4.1 e **SCSM Ed. 7 R2 Appendix A** (seções mínimas
> obrigatórias). Nota: MR 2026 = 188,62/200, o maior da edição — o objetivo do
> v2 não é consertar texto ruim, é **cobrir o que não existia** e equilibrar.

## 1. Seções obrigatórias (SCSM Appendix A) vs MR atual

| Seção exigida | Estado no MR 2026 | Gap | Tarefa | Prioridade |
|---|---|---|---|---|
| Abstract | ✅ Ok (condensado 06-ago) | — | — | — |
| Introduction (time, gestão, stakeholders) | ⚠️ Paga; **não apresenta organograma/divisão de responsabilidades** | "Filosofia dos Três Filtros" solta, sem estrutura documentada | **C1.4** | Alta (era a falha da gestão em 2026) |
| System Architecture & ConOps | ✅ Forte (5 blocos, fases, SRAB) | Atualizar p/ Helike II (MAVLink, kill switches, backplate) | C1.2/C1.7 | Média |
| Weights, Measures & Performance | ✅ Tabela existe (104 linhas) | Recalcular tudo p/ o Helike II (massa 1P 200–250 g, CG, link 915 MHz) — o MR v2 descreve **outro satélite** | **C1.2 + A4.2** | **Crítica** |
| Conclusions & Lessons Learned | ⚠️ Curto (51 linhas) + Lições técnicas apenas | Incluir lições de **gestão** e transferência de conhecimento (aprendizes); Future Work já ok | **C1.3** | Alta |
| **Hazard Analysis Appendix** | ⚠️ Existe (48 linhas, 3 mitigacoes) | Ed. 7 exige ameaças + mitigação por processo **e** design; expandir | **C1.7/A4.3** | Alta |
| **Risk Assessment / FMECA** | ⚠️ 9 modos de falha; Ed. 7 exige **≥ 10 ranqueados** por fase do ConOps (P×S) | +1 modo mínimo; garantir fases = arcos do ConOps; justificativas por linha | **C1.7** | **Crítica** (20 pts de Completitude) — 🔴 marcador na A4.1 |
| Engineering Drawings Appendix | ⚠️ 6 figuras, sem desenhos dimensionais | Faltavam desenhos c/ dimensões (dependia do CAD) — **agora temos frame.pdf (A3.1)** e backplate virá | **C1.5** | Média |

## 2. Gaps de conteúdo/credibilidade (da auditoria do MR e da DI)

| # | Gap | Origem | Tarefa | Prioridade |
|---|---|---|---|---|
| 1 | **Análise de materiais superficial** (Al/FRP/PETG citados sem análise de engenharia; justificar 6060 por aquisição/preço) | Auditoria 2026 + PQB 7.1.6 | **C1.2** | Alta |
| 2 | Tabela comparativa de recuperação (paraquedas × airbag × SRAB) | MELHORIAS #4 | C1.2 | Média |
| 3 | **V&V desequilibrado** — SRAB com dashboards, aviônica com "bench test at 20% margin"; separar `simulated` × `measured` | Auditoria + A4.11 | C1.2 + evidência do plano V&V | **Crítica** |
| 4 | FS 1,5 declarado vs MC max 1,40 — declarar **nominal + sensibilidade** (P95 1,44) | A4.4 #1 | C1.5 | Alta |
| 5 | Regenerar dashboards sem janela 20–45 m/s (figuras contradizem texto) | A4.4 #9 | C1.5 | Média |
| 6 | SPoF reformulado ("no SPoF electronics; wing loss = degraded-but-survivable") | A4.4 #4 | C1.5 | Média |
| 7 | Tom acadêmico×pessoal nas seções técnicas | MELHORIAS #5 | C1.6 | Baixa |
| 8 | **Design Implementation se prova on-site** → MR deve narrar disciplina de sistemas (ADRs, gates, FMECA, V&V) e não só resultados | A4.11 (corr −0,57) | C1.4/C1.5 | Alta |
| 9 | Comunicar o que 2026 falhou (comm 0/TRL 316) e como o Helike II resolve (MAVLink, airtime, PER<5%) | A4.11 | C1.3/C1.5 | Alta |

## 3. Conformidade de forma (risco de penalidade, não de nota)

| # | Item | Estado | Tarefa |
|---|---|---|---|
| 10 | Template Word/estilo LASC vigente | ✅ seguia template 2026; conferir 8ª ed. quando anunciar (D4) | C1.7 |
| 11 | ≤ 50 páginas (com apêndices) | ⚠️ v2 vai crescer; controlar contagem desde o draft | C1.7 |
| 12 | Subtítulo "Mission Report \<ID\> to the 8th LASC" + filename | Pendente de Mission ID (inscrição) | C1.7 |
| 13 | Figuras/tabelas/eqs em inglês e todas citadas com \ref{} | ✅ padrão já praticado; manter | C1.6 |

## 4. Resumo e sequência

- **Críticos:** #1 Weights/Measures p/ o Helike II, #3 V&V equilibrado, FMECA ≥ 10.
- **Sequência sugerida:** C1.2 (materiais + weights/measures, alimenta tudo) → C1.4 (gestão/organograma) → C1.3 (conclusões/lições) → C1.5 (figuras + evidência) → C1.6 (formatação/unificação) → C1.7 (draft Jun / final Jul, forma).
- Datas oficiais continuam dependentes do anúncio da 8ª edição (D4); cenário antecipado mantém freeze de texto V&V em Mai/27.
