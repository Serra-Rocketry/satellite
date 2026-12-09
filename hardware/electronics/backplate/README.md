# Backplate — Helike II (kill switches)

> Parte da tarefa **A3.2** (Backplate + circuito AND, EPIC #15).
> Esquemático: `backplate.kicad_sch` (KiCad 10) · Preview: `backplate-preview.pdf`.
> **PCB: `backplate.kicad_pcb` — 58 × 64 mm, 1 camada de cobre** (preview: `backplate-pcb-preview.pdf/svg`).
> DRC: 0 violações, 0 itens desconectados (`kicad-cli pcb drc`, KiCad 10.0.8).
> **Arquitetura decidida (09/12/26):** o backplate leva **apenas os 2 kill switches**;
> **MASTER** (GEN 4.3.3) e **RBF** (ECS 9.1.5–7) ficam na **placa de EPS**, na cadeia de
> alimentação antes do conector de entrada.

## Circuito

```
EPS (BAT+ → MASTER → RBF) ──PWR_IN──► ●──[KS1]──┬── PWR_OUT ──► regulador/VIN (EPS)
                                      └──[KS2]──┘
GND ─────────────────────────────────────────┴── (bus comum)
```

- **KS1/KS2 em paralelo NC** (PQB 7.1.9–11): sem ação, fechados; no deployer ambos são
  pressionados (eixo Z) e abrem → satélite offline. KS em contato com o deployer — só
  podem morar no backplate.
- **Ejeção → auto-liga:** KS soltam ao ser ejetado; o satélite liga sozinho, mesmo que o
  RBF tenha ficado inserido por engano.
- **MASTER + RBF na placa de EPS** (decisão do lead 09/12/26, economiza espaço no backplate):
  MASTER atende GEN 4.3.3 (master power switch acessível — operável ao deslizar o backplate);
  RBF corta toda a alimentação (ECS 9.1.5–7). Ambos em série antes do PWR_IN.

## Verificação

- **ERC: 0 erros, 0 avisos** (`kicad-cli sch erc`, KiCad 10.0.8).
- **Netlist conferida:** `PWR_IN` = J1.1 + KS1.A + KS2.A · `PWR_OUT` = J2.2 + KS1.C + KS2.C ·
  `GND` = J1.2 + J2.1 · throws B em no_connect.

## BOM (backplate)

| Ref | Valor | Footprint | Qtde |
|---|---|---|---|
| SW1, SW2 | KS1 / KS2 | `Button_Switch_THT:SW_XKB_DM1-16UC-1` (mesma do Helike I) | 2 |
| J1, J2 | PWR_IN / PWR_OUT | `Connector_PinHeader_2.54mm:PinHeader_1x02_P2.54mm_Vertical` | 2 |

*(MASTER, RBF, LED de power e regulador → placa de EPS.)*

## Layout do PCB

- **Outline:** 0,0 → 58×64 mm (Edge.Cuts). **Furos de fixação no frame:** você adiciona depois
  — verificar folga ≥ 2 mm dos trilhos roteados (trilhas mais próximas da borda: GND no x=10 e
  x=46, y=10; margem atual ≥ 10 mm do outline).
- **KS1 (17, 35.56) e KS2 (41, 35.56), rot 90°** — atuador ao longo de Y = eixo de deslize (Z do
  deployer). Pads em coluna: pad1 (y=35.56, comum) / pad2 (y=30.48, NO) / pad3 (y=25.4, NC).
  **⚠ Conferir com multímetro qual pad é o comum antes de soldar** (labels C/NO/NC do footprint).
- **Pads do switch reduzidos para 1,8×1,8 mm** (pad 2,0 mm em pitch 2,54 gerava solder mask bridge).
- **Labels C/NO/NC em F.Fab** (no SilkS sobreposto aos pads após rotação).
- **Roteamento:** 1 camada (F.Cu), 0,8 mm — PWR_IN à esquerda do PWR_IN vertical, GND pelo
  contorno superior/esquerdo. Sem vias.
- Conectores J1 (PWR_IN) e J2 (PWR_OUT) na borda superior (y=12,7) — alinhar ao acoplamento
  com a placa de EPS.

## Pendências

0. **Preencher os furos de fixação no frame** (você) — e reposicionar os switches/conectores se
   colidir com os furos; re-rodar DRC depois.
2. **Footprints no PCB** e conexão física backplate ↔ EPS (avaliar JST vs header p/ vibração).
3. Placa de EPS: esquematizar BAT → MASTER → RBF → PWR_IN + LED de power (GEN 4.3.3, ECS 9.1.5–7).
4. Matriz A4.1: PQB 7.1.9–11 → `V` com evidência de bancada; GEN 4.3.3/ECS 9.1.5–7 → evidência na placa de EPS.
5. Material/espessura do sliding backplate + **anodização dura** (🔴 A4.1, PQB 7.1.8).
