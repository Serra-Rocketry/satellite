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
- **Furos de fixação (do frame):** 4× **M2,5 (furo PCB 2,7 mm, NPT)** nos cantos —
  H1 (13,6; 12,0), H2 (13,6; 52,0), H3 (44,6; 12,0), H4 (44,6; 52,0).
  Mapeamento: grade do frame (x_f = 5/45 mm, y_f = −15,6/+19,4 mm na face z = ±15,4) →
  PCB centrado na seção do frame (X_pcb = 29 ± 15,4; Y_pcb = 32 + (x_f − 25)).
  Furos **não metalizados** (sem cobre) — o grid é idêntico nas duas faces do frame,
  então o lado de montagem não muda as coordenadas.
- **KS1 (17; 35,56) e KS2 (41; 35,56), rot 90°.** Pads em coluna: pad1 (y=35,56, comum) /
  pad2 (y=30,48, NO) / pad3 (y=25,4, NC). **⚠ Conferir com multímetro o comum antes de soldar.**
  ⚠ **Atuação:** com a placa perpendicular ao eixo do deployer, o acionamento vem do
  PocketQube abaixo/pusher (⊥ à placa) — revisar a orientação/uso de switch lateral no CAD.
- **Pads do switch reduzidos para 1,8×1,8 mm** (2,0 mm em pitch 2,54 gerava solder mask bridge).
- **Labels C/NO/NC em F.Fab** (no SilkS sobrepunham os pads após rotação).
- **Roteamento:** 1 camada (F.Cu), 0,8 mm, sem vias — PWR_IN pelo centro-esquerda,
  PWR_OUT pelo corredor superior + riser direita (x=47), GND pelo contorno inferior (y=62).
  Conectores J1/J2 **dentro do envelope PQ** (lead: estavam fora): J1 (25; 10,7) e
  J2 (33; 10,7), pads para a borda inferior — PWR_IN/PWR_OUT nos pads baixos (y=10,7,
  barramento y=8) e GND nos pads superiores (y=13,24, ligados por cima, y=17).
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
