# Marcos Principais - Helike II (LASC 2027)

```mermaid
%%{init: {'themeVariables': { 'ganttFontSize': '24px', 'sectionFontSize': '30px' }}}%%
gantt
    title Cronograma de Marcos Críticos
    dateFormat  YYYY-MM-DD
    axisFormat  %b %Y

    section Gestão/Revisões
    1ª Revisão (Mapeamento)           :milestone, m1, 2026-09-29, 0d
    2ª Revisão (Escopo)               :milestone, m2, 2026-10-13, 0d
    3ª Revisão (Marcos Críticos)      :milestone, m3, 2026-10-20, 0d
    4ª Revisão (Gantt/Rede)           :milestone, m4, 2026-10-27, 0d
    5ª Revisão (Validação Final)      :milestone, m5, 2026-11-03, 0d
    Kickoff                          :milestone, m6, 2026-11-30, 0d

    section Desenvolvimento
    dev-libraries v0.1.0             :milestone, dl1, 2027-01-31, 0d
    Alpha (Componentes ESP-IDF + Baseline) :milestone, a1, 2026-12-20, 0d
    Beta (Firmware Core)              :milestone, b1, 2027-01-31, 0d
    Integration (Satélite)           :milestone, i1, 2027-02-28, 0d
    DESIGN FREEZE / Const. Complete   :crit, milestone, f1, 2027-03-31, 0d
    Qualificação V&V                 :milestone, v1, 2027-04-30, 0d
    LRR (Launch Readiness Review)     :milestone, lrr, 2027-05-31, 0d

    section Missão
    MR Finalizado :milestone, mr_f, 2027-07-15, 0d
    LASC 2027 (Lançamento)            :crit, milestone, launch, 2027-09-01, 0d
```