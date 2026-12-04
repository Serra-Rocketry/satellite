# S5 — Confirmação de requisitos de scoring (OR-TECH-X, OR-DUPLEX, B-DUAL)

> Tarefa **S5** do EPIC #27. Resolvida em 03/12/2026 com o lead.
> Os códigos `OR-*`/`B-*` são do **SCSM Ed. 6** (2025); a **Ed. 7 Rev. 2 (2026)**
> reestruturou o scoring (Appendix B, Tables 12–18) e estes códigos deixaram de
> existir. Este documento registra a tradução para a Ed. 7 e a decisão do lead.

## Mapeamento Ed. 6 → Ed. 7

| Código antigo | O que era | Equivalente na Ed. 7 | Decisão do lead (03/12/26) |
|---|---|---|---|
| **OR-DUPLEX** (50 pts) | Comunicação half/full-duplex | **Successful Communication** (150 pts dentro do Tech & Ops Readiness 550): 50 recepção de pacote + 50 coleta em voo + **50 bônus half/full-duplex** | ✅ **Meta confirmada**: satélite transmite telemetria **e** recebe comandos (downlink + uplink — D1/A2.6). O bônus de 50 pts só é possível com RX funcionando em voo. |
| **B-DUAL** (25 pts) | Bônus por missão dupla (foguete + satélite) | **Dual-Challenge Bonus** (SAT 1.1.5): +25 se o satélite voa integrado ao foguete da Rocket Challenge | ✅ **Meta confirmada**: Helike II voa integrado ao foguete. Notificar a organização na LRR (regra do manual). |
| **OR-TECH-X** (bloco de leitura técnica) | Leitura/demonstração de prontidão tecnológica no onsite | **Technological Readiness** (250 pts): apresentação oral (100) + **demonstração na bancada** — ligar o satélite e mostrar coleta de dados em tempo real, com fio ou wireless (100) | ✅ **Meta confirmada**: demonstração na bancada com recepção de dados real no onsite. |

## Impacto nas tarefas existentes

| Requisito confirmado | Onde já está planejado |
|---|---|
| Duplex (RX em voo) | A2.6 (decoder de comandos + ACK), TC-502 do plano V&V, D1 |
| Dual-Challenge (voar no foguete) | SAT 1.1.5 na matriz A4.1; integração A1.10/A3.9; declarar na LRR (A4.9) |
| Demo na bancada (200 pts) | TC-403 (soak + coleta em tempo real); C2.1/S4 (apresentação oral) |

## Consequência prática para 2027

- **Duplex é dependente do D2** (janelas de RX dependem de airtime/SF/CR) — o
  50 pts de duplex e os 100 de coleta em voo caem juntos se o link não for
  confiável. Reforça a prioridade da Track A2.
- Sem RX em voo em 2026, a equipe marcou **0 em Successful Communication** —
  os 150 pts desta linha são o maior gap de scoring do projeto.
- Dual-Challenge: coordenar com o lead da Rocket Challenge durante a inscrição
  (S2) e informar intenção na LRR.
