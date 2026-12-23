# Planejamento — Helike II (LASC 2027)

Documentos de planejamento do subsistema de satélite para o **Helike II**.
Os diagramas Mermaid renderizam nativamente no GitHub.

> **Aviso:** estes documentos são de uso interno da equipe. O repositório é público.

## Índice

| Documento | Conteúdo |
|---|---|
| [pontos_do_setor.md](pontos_do_setor.md) | Visão geral, decisões (D1–D13), EPICs A0–A5/B/C, riscos e cronograma |
| [Gantt-Marcos.md](Gantt-Marcos.md) | Marcos críticos (Alpha, Beta, Integration, Freeze, V&V, LRR, LASC) |
| [Gantt-TrackA.md](Gantt-TrackA.md) | Gantt do satélite (A0–A4) |
| [Gantt-TrackB.md](Gantt-TrackB.md) | Gantt do drone (B1–B5) |
| [Gantt-TrackC.md](Gantt-TrackC.md) | Gantt de produção/documentação (C1–C6) |
| [Fluxograma-Tarefas.md](Fluxograma-Tarefas.md) | Fluxo de dependências, caminho crítico e gates |
| [conversa_google_AI_keypoints.md](conversa_google_AI_keypoints.md) | Resumo verificado sobre payload binário/MAVLink e airtime |
| [Competições.md](Competições.md) | Competições de interesse e prazos |
| [REFACTOR_PLAN.md](REFACTOR_PLAN.md) | Estratégia de repositórios, `dev-libraries` e consumo por submódulo pinado |
| [A3-alpha-2026-12.md](A3-alpha-2026-12.md) | A3 do gate Alpha virtual (20/12/26): planejado, aconteceu, divergência e próximos passos |
| [capacidade-s1.md](capacidade-s1.md) | Orçamento bottom-up de capacidade (S1) |
| [compliance/matriz-compliance-helike-ii.md](../compliance/matriz-compliance-helike-ii.md) | Matriz SCSM Ed.7 → solução → evidência |
| [compliance/plano-vv-a4-3.md](../compliance/plano-vv-a4-3.md) | Plano V&V: pirâmide, campanhas e rastreabilidade |
| [compliance/mr-v2-gap-matrix-c1-1.md](../compliance/mr-v2-gap-matrix-c1-1.md) | Gaps do Mission Report v2 vs SCSM Ed.7 |
| [compliance/achados-abertos-a4-4.md](../compliance/achados-abertos-a4-4.md) | Achados abertos do MR 2026 |
| [compliance/analise-design-implementation-a4-11.md](../compliance/analise-design-implementation-a4-11.md) | Análise da nota de Design Implementation 2026 |
| [compliance/confirmacao-score-s5.md](../compliance/confirmacao-score-s5.md) | Confirmação dos requisitos de scoring (S5) |
| [branding/mission-patch-brief-c2-1.md](../branding/mission-patch-brief-c2-1.md) | Brief do mission patch Helike II (C2.1) |

## Decisões em destaque

- **MCU:** ESP32-S3 (S3FH4R2), dual-core, 2 MB PSRAM, 4 MB flash.
- **Build:** PlatformIO com `framework = espidf` no Alpha; `idf.py` no produto.
- **Biblioteca compartilhada:** `dev-libraries` consumido via submódulo pinado.
- **Comunicação:** MAVLink 2 sobre LoRa; dialect XML como fonte única (`HELIKE_STATE`/`ROCKET_STATE`/`DRONE_STATE`, D13); TX base **1 Hz nos 3 nós** (loop local 5 Hz, D2); SF/CR a recalcular em A2.4/A2.5.
- **Drone S&F:** link GS com transceptor + omni; mapeamento com segundo LoRa **RX-only** + Yagi de discos down-looking; satélite primário e foguete secundário (D12).
- **Storage:** MicroSD primário + fallback LittleFS.
- **Missões anteriores:** SR-Coutinho (#261) e Helike I (#213) arquivadas por branch/tag.
