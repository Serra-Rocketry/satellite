# A4.11 — Investigação da nota de Design Implementation (Helike I, LASC 2026)

> Sub-issue do EPIC #16. Investigado em 03/12/2026 a partir do
> **2026 LASC Final Scoreboard** (oficial) e da **rubrica do SCSM Ed. 7 R2**
> (Appendix B, Tables 16–17). Objetivo: causa provável documentada e ações
> verificáveis para 2027.

## 1. Os números (Satellite Challenge 2026)

| Métrica | Helike (#213) | Categoria (nota > 0, n=20) |
|---|---|---|
| **Design Implementation** | **72/100** | média **82,5**, mediana 84, top = 100 |
| Team Effort | 93/100 | — |
| Mission Report | **188,62/200** (o maior da edição) | — |
| Presentation Materials | 10 | — |
| Tech & Ops Readiness | **316/550** | top: Pandora 550 |
| Successful Communication | **0** | top: 150 |
| Successful Recovery | (em branco) | top: 150 |
| Final | 669,62 | vencedor: 869,04 |

**Correlações na categoria (n=20):** DI × Mission Report = **−0,57**;
DI × TRL = **+0,56**; DI × Pitch Video = −0,11; DI × Patch = +0,42.

## 2. Como o júri pontua a Design Implementation (SCSM Ed. 7, Tabela 16–17)

| Critério | Máx. | Nota provável do Helike (inferida) |
|---|---|---|
| Team Design Vision, Goals & System Engineering | 20 | ~15 |
| Team Knowledge (compreensão dos princípios) | 10 | ~8 |
| Presentation Session (podium) | 20 | **10** ("minimally complies") |
| Compliance com LSARPs | 15 | **baixa** — LSARPs não eram citados em nenhum doc |
| Design Quality & Robustness | 15 | ~10 (robustez provada só no SRAB) |
| Fabrication & Construction Methods (SRAD) | 10 | ~5 (processo pouco documentado) |
| Design Consistency (nada como afterthought) | 10 | ~5 (integração aviônica percebida como tardia) |
| **Total** | **100** | **~72** |

## 3. Causas prováveis (ordenadas por evidência)

1. **O Mission Report não comprou a nota (corr = −0,57).** Mesmo com o maior MR
   da edição (188,62), a DI ficou 12 pontos abaixo da mediana. Conclusão
   dura: **a DI é avaliada on-site (inspeção do hardware + narrativa de
   sistemas), não pelo texto**. As equipes com DI = 100 (SIGHT ×2, SMEK,
   Pandora) tinham MR de 82–166 — baixos — mas hardware demonstrado e
   TRL alto (300–550).
2. **Presentation Session fraca (10/20).** O Helike participou do podium
   ("Minimally complies"). 10 pts perdidos por uma rubrica cuja adesão forte
   vale 20 — e foi exatamente o que a matriz A4.1 registrou ao decidir
   **participar** em 2027.
3. **LSARPs não atendidos/documentados (até −10).** Os LSARPs são obrigatórios
   na rubrica de Build Quality; nenhum documento interno de 2026 os citava
   (a matriz A4.1 de 2026/27 agora os mapeia explicitamente).
4. **Robustez de design documentada só para o SRAB (até −10).** A auditoria
   do MR de 2026 já apontava: aviônica validada com "bench test at 20%
   margin", sem V&V de vibração/choque/link. O júri lê isso como design não
   robusto para "reasonably expected variations".
5. **Fabricação SRAD pouco documentada (até −10).** Frames usinados no IPRJ
   existem, mas sem relatório de processo (método, custo, tempo, performance).
6. **Design consistency: impressão de "afterthought" (até −10).** Integração
   aviônica tardia e contingências acionadas durante o evento contaminam a
   percepção de um design consistente.

## 4. Nota lateral: a maior perda de 2026 não foi a DI

A DI custou ~12–28 pts, mas **Successful Communication = 0 + Recovery em
branco** custaram **~234 pts de TRL** (316 vs 550 do Pandora). A causa raiz
conhecida — link LoRa saturado/colisões — é o alvo central do Helike II
(Track A2 + D2). Corrigir o link vale ~10× mais pontos que consertar a DI.

## 5. Ações para 2027 (já rastreadas)

| Ação | Onde |
|---|---|
| Podium Session forte (slides EN, abstract dentro do padrão) | SAT 1.3.17+ — matriz A4.1, adesão decidida |
| Compliance com LSARPs explícita (matriz + MR) | A4.1 (`matriz-compliance-helike-ii.md`) |
| V&V equilibrado: vibração, térmico, choque, teste de campo | A4.5–A4.8 + plano V&V A4.3 |
| FMECA ≥ 10 modos de falha + Hazard Analysis | 🔴 marcador na matriz A4.1 |
| Documentação de fabricação SRAD (método, custo, tempo) | C1.2 + registro do lote A3.11 |
| Design consistency: ADRs e gates registrados no repo | §5.6/§5.5 AGENTS.md (a prática já instituída) |
| **Link de comunicação que funcione** | Track A2 (o vetor de pontos) |
| Meta: DI ≥ 90 | +20 pts vs 2026 |

**Meta 2027 (da análise):** Satellite ~850 pts = DI ≥ 90 **+ TRL ≥ 550
(comunicação OK + recovery)** — o segundo é o caminho crítico.
