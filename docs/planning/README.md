# Planejamento — Helike II (LASC 2027)

Documentos de planejamento do subsistema de satélite para o **Helike II**.
Os diagramas Mermaid renderizam nativamente no GitHub.

> **Aviso:** estes documentos são de uso interno da equipe. O repositório é público.

## Índice

| Documento | Conteúdo |
|---|---|
| [pontos_do_setor.md](pontos_do_setor.md) | Visão geral, decisões (D1–D10), EPICs A0–A5/B/C, riscos e cronograma |
| [Gantt-Marcos.md](Gantt-Marcos.md) | Marcos críticos (Alpha, Beta, Integration, Freeze, V&V, LRR, LASC) |
| [Gantt-TrackA.md](Gantt-TrackA.md) | Gantt do satélite (A0–A4) |
| [Gantt-TrackB.md](Gantt-TrackB.md) | Gantt do drone (B1–B5) |
| [Gantt-TrackC.md](Gantt-TrackC.md) | Gantt de produção/documentação (C1–C6) |
| [Fluxograma-Tarefas.md](Fluxograma-Tarefas.md) | Fluxo de dependências, caminho crítico e gates |
| [conversa_google_AI_keypoints.md](conversa_google_AI_keypoints.md) | Resumo verificado sobre payload binário/MAVLink e airtime |
| [Competições.md](Competições.md) | Competições de interesse e prazos |

## Decisões em destaque

- **MCU:** ESP32-S3 (S3FH4R2), dual-core, 2 MB PSRAM, 4 MB flash.
- **Build:** PlatformIO com `framework = espidf` no Alpha; `idf.py` no produto.
- **Biblioteca compartilhada:** `dev-libraries` consumido via submódulo pinado.
- **Comunicação:** MAVLink 2 sobre LoRa; dialect XML como fonte única.
- **Storage:** MicroSD primário + fallback LittleFS.
- **Missões anteriores:** SR-Coutinho (#261) e Helike I (#213) arquivadas por branch/tag.
