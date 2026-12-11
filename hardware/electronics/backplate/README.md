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

- **Outline:** 0,0 → 58×64 mm (Edge.Cuts).
- **Orientação (lead, 10/12/26):** o lado de **64 mm fica na direção dos 50 mm** do frame
  (seção 50,8 × 50); os 58 mm ficam ao longo dos 50,8 mm. Furos extraídos do `frame.STEP`
  (SolidWorks, 10/12/26).
- **Orientação (lead, 11/12/26): PCB girado 90° vs v3** — X_pcb (58) ao longo do frame X (50) e
  Y_pcb (64) ao longo do Z (50,8). Mapeamento: X_pcb = 29 + (x_f − 25); Y_pcb = 32 + z_f.
- **Furos de fixação (do frame):** 4× **M2,5 (furo PCB 2,7 mm, NPT)** —
  H1 (9; 16,6), H2 (9; 47,4), H3 (49; 16,6), H4 (49; 47,4) — do grid x_f 5/45, z_f ±15,4.
  Furos **não metalizados** (sem cobre).
- **KS1 (20; 36) rot 90° e KS2 (38; 28) rot 270°** — mesma direção (colunas em Y), **sentidos
  opostos** (alavancas espelhadas, conforme CAD). Pads: pad1 comum / pad2 NO / pad3 NC.
  **⚠ Conferir com multímetro o comum antes de soldar.**
- **Pads do switch reduzidos para 1,8×1,8 mm** (2,0 mm em pitch 2,54 gerava solder mask bridge).
- **Labels C/NO/NC em F.Fab** (no SilkS sobrepunham os pads após rotação).
- **Roteamento:** 1 camada (F.Cu), 0,8 mm, sem vias — PWR_IN pelo centro-esquerda,
  PWR_OUT pelo corredor superior + riser direita (x=47), GND pelo contorno inferior (y=62).
  Conectores dentro do envelope PQ: **J1 (7,7; 8)** à esquerda (GND pad baixo → rail x=3;
  PWR_IN pad de cima → coluna x=12,78) e **J2 (40; 48)** à direita (PWR_OUT via riser x=44;
  GND no rail y=50,54). Roteamento 1 camada F.Cu 0,8 mm, sem vias.
- **DRC: 0 violações, 0 desconexões** (KiCad 10.0.8).

## Verificações de furação (CAD)

- O backplate se fixa na face **oposta** às 3 fendas (y = −74,9 do frame). Essa face tem
  **4× Ø4** em (x_f = 10/40, z = ±16) — se essa for a furação real de fixação (e não o grid
  M2,5 das paredes), os furos do PCB viram (13/45; 17/47). **Confirmar no CAD antes de usinar.**
- As 3 fendas (A/B/C) e a janela retangular ficam no lado que NÃO recebe o backplate — sem
  impacto no PCB.

## Pendências

1. **Placement:** KS no eixo Z, alinhados ao sliding backplate, contato com o PocketQube
   abaixo / pusher plate (PQB 7.1.10 opção **b**) — confirmar no CAD 3D do frame.
2. **Footprints no PCB** e conexão física backplate ↔ EPS (avaliar JST vs header p/ vibração).
3. Placa de EPS: esquematizar BAT → MASTER → RBF → PWR_IN + LED de power (GEN 4.3.3, ECS 9.1.5–7).
4. Matriz A4.1: PQB 7.1.9–11 → `V` com evidência de bancada; GEN 4.3.3/ECS 9.1.5–7 → evidência na placa de EPS.
5. Material/espessura do sliding backplate + **anodização dura** (🔴 A4.1, PQB 7.1.8).
