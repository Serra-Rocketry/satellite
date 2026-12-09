# Backplate — Helike II (kill switches)

> Parte da tarefa **A3.2** (Backplate + circuito AND, EPIC #15).
> Esquemático: `backplate.kicad_sch` (KiCad 10) · Preview: `backplate-preview.pdf`.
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

## Pendências

1. **Placement:** KS no eixo Z, alinhados ao sliding backplate, contato com o PocketQube
   abaixo / pusher plate (PQB 7.1.10 opção **b**). Alternativa (a): contato direto com os
   trilhos do deployer — decidir com o lead.
2. **Footprints no PCB** e conexão física backplate ↔ EPS (avaliar JST vs header p/ vibração).
3. Placa de EPS: esquematizar BAT → MASTER → RBF → PWR_IN + LED de power (GEN 4.3.3, ECS 9.1.5–7).
4. Matriz A4.1: PQB 7.1.9–11 → `V` com evidência de bancada; GEN 4.3.3/ECS 9.1.5–7 → evidência na placa de EPS.
5. Material/espessura do sliding backplate + **anodização dura** (🔴 A4.1, PQB 7.1.8).
