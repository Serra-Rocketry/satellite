# Matriz de Compliance — Helike II (PocketQube 1P)

> Tarefa **A4.1** do EPIC #16 — [A4] Compliance & V&V. Gerada em 03/12/2026.
> Fonte: **SCSM Ed. 7 Rev. 2 (Jun/2026)** — referência vigente até sair a 8ª
> edição (decisão D4); revisar contra a Ed. 8 quando anunciada. Regras de
> organização movedas para o **LGR Ed. 1** (citar em S2/S4).
>
> Status: `S` = solução definida | `V` = pendente verificação/evidência |
> `⚠` = gap/lacuna a decidir. Verificação só é fechada nos gates (§5.7 AGENTS.md).

## 1. Missão e categoria (SAT §1)

| Requisito | Resumo | Solução (Helike II) | Método | Evidência | Status |
|---|---|---|---|---|---|
| SAT 1.1.1 | Categoria PocketQube/CanSat ou CubeSat | **PocketQube 1P**, categoria Satellite Challenge | Inspeção (inscrição) | Form de inscrição | `S` |
| SAT 1.1.2 | Mínimo: coletar **temperatura, umidade e pressão**; armazenar ou transmitir | BME280 (T+U+P, I2C) — cobre os três; downlink LoRa 915 MHz + log MicroSD/LittleFS redundante | Teste de bancada | Log CSV + pacote LoRa | `S` |
| SAT 1.1.4/1.1.5 | Participar onsite; prospectar lançamento em foguete da Rocket Challenge | Presença no evento + integração com foguete (Dual-Challenge bonus, 25 pts) | Gestão | Presença/integração | `S` |
| SAT 1.2.1 | Qualidade mínima em todos os milestones | Cadência do board + PUs (S3) e checklist de gates | Revisão | Board/PU | `V` |

## 2. Entregáveis (SAT §1.3)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| SAT 1.3.1–1.3.2 | 4 Progress Updates, completos e no prazo | S3 (4 PUs, 20 pts); datas oficiais pendentes (D4) | Revisão | Submissões | `V` |
| SAT 1.3.4 | Mission Patch no PU1: Mission ID + referência do evento + ano | C2 (quest 2); **patch é a nota baixa de 2026** | Revisão | Assets SVG/PNG | `V` ⚠ |
| SAT 1.3.5–1.3.9 | Pitch Video 2–5 min, qualidade, link YouTube com subtítulo padrão | C3 (roteiro/edição); antecipar (foi tardio em 2026) | Revisão | Link | `V` ⚠ |
| SAT 1.3.10–1.3.12 | Marketing: posts com patch oficial LASC, tag, ≤ 20 links | C4/C5 (quest 3) | Revisão | Links | `V` |
| SAT 1.3.13–1.3.15 | MR PDF, template LASC, **≤ 50 páginas** (com apêndices) | C1 MR v2; usar template Word oficial; controlar contagem | Revisão | PDF final | `V` |
| SAT 1.3.16 | Subtítulo "Mission Report <ID> to the 8th LASC" | C1 (definir Mission ID após inscrição) | Revisão | PDF | `S` |
| SAT 1.3.17–1.3.22 | Podium Session (opcional): abstract, slides EN, 7–10 min | **Adesão decidida: participar** (pontos extra em Design Implementation — 20 pts) (lead, 03/12/26) | Gestão | Abstract/slides | `V` |

## 3. Segurança (SAF §3)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| SAF 3.3.3 | Sem dispositivos energéticos | Nenhum (só eletrônica + SRAB passiva) | Inspeção | Checklist LRR | `S` |
| SAF 3.3.4 | Sem propulsão | Nenhum | Inspeção | Checklist LRR | `S` |
| SAF 3.3.5 | Recuperação independente: considerar ativação pela eletrônica do foguete | Deploy acionado pela aviônica do foguete (mesmo esquema do Helike I/Thonyan) | Teste de bancada (FSM) | Log do voo | `S` |
| SAF 3.3.6 | **Kill switch externo acessível** isolando bateria | Já implementado no Helike I (documentado no MR, não nos docs internos); portar para o circuito do backplate A3.2 | Inspeção | Foto/esquemático | `V` |
| SAF 3.3.7 | Nenhum ponto exposto com tensão em operação | Encapsulamento/gaiola do frame; revisão de layout | Inspeção | Foto | `V` |

## 4. Requisitos gerais (GEN §4)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| GEN 4.1.1 | Orçamento ≤ USD 1.000 (GS fora) | BOM com custos de mercado (sponsor declarado) | Análise | BOM/C6.2 | `V` |
| GEN 4.1.2 | Objetivos mínimos da seção 1 | Ver SAT 1.1.2 | Teste | Log | `S` |
| GEN 4.1.3 | Nenhum desprendimento deliberado de componente | SRAB fixada; antena restrita (ver GEN 4.3.4) | Inspeção | Foto/drop test | `V` |
| GEN 4.1.4 | Suportar até 20 g | Estrutura Al 6060; qualificação V&V (vibração/choque ≥ 20 g equivalentes) | Teste (A4.5–A4.7) | Relatório V&V | `V` |
| GEN 4.1.5 | Recomendado: beacon de recuperação (beeper, radio beacon, GPS) | GPS NEO-M8N no downlink + **beeper acústico previsto (decisão lead, 03/12/26)** | Teste | Teste de beeper | `S` |
| GEN 4.2.1–4.2.2 | Materiais proibidos (explosivos, tóxicos; Li-Ion ok com proteção térmica) | Al 6060/PETG/FR4, LiPo com proteção de carga/descarga | Inspeção | BOM + ficha de proteção | `S` |
| GEN 4.3.1 | Alimentação bateria e/ou solar; **ligado por 4 h contínuas** | LiPo único; orçamento de energia para 4 h+ (A1.10) | Teste (soak 24h) | Log de corrente/soak | `V` |
| GEN 4.3.2 | Bateria de fácil acesso para troca | Bateria fixada no frame com conector quick-release | Inspeção | Foto | `⚠` |
| GEN 4.3.3 | Master power switch acessível | Switch externo + **2 kill switches** (ver PQB 7.1.9) | Inspeção | Foto | `⚠` |
| GEN 4.3.4 | Antenas/transdutores não se estendem além do diâmetro até a ejeção | Antena interna ou deployable ≤ 10 mm (PQB 7.1.4) acionado no deploy | Inspeção | Foto/CAD | `V` |
| GEN 4.3.5 | Frequência atribuída respeitada; projeto RF modificável | LoRa 915 MHz (faixa ISM legal); RFM95W com canal/sync word configuráveis | Análise | `config.h` | `S` |
| GEN 4.4.1–4.4.6 | LRR obrigatório p/ lançar; checklist do SCSM/RCSM | Mock LRR (A4.9) + checklist; LRR real no MCC | Revisão (mock) | A4.9 | `V` |

## 5. PocketQube (PQB §7) — formato 1P

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| PQB 7.1.1 | Formato 1P: **50×50×50 mm**; backplate 58×64×1,6 | Frame usinado no tubo 50,8 mm (seção final ≤ 50 mm); backplate A3.2 em desenho | Análise (CAD) | frame.pdf + backplate | `V` ⚠ |
| PQB 7.1.2 | Massa 1P: **200–250 g** | Orçamento de massa (A4.2); **lead confirma que a massa caberá no limite** | Análise | Tabela de massa | `V` |
| PQB 7.1.3 | Envelope de componentes ≤ 7 mm fora do corpo | Layout PCB/stack com componentes ≤ 7 mm | Inspeção | CAD | `V` |
| PQB 7.1.4 | Deployables ≤ 10 mm, **restritos pelo satélite** (não pelo deployer) | Antena/SRAB fixados pela estrutura | Inspeção | CAD | `V` |
| PQB 7.1.5 | CG ≤ 1 cm do centro geométrico (estiva) | Orçamento de massa com CG (A4.2); **lead confirma que o CG caberá no limite** — baterias em posição central | Análise | Cálculo CG | `V` |
| PQB 7.1.6 | Baseplate: FR4 ou Al (7075/6061/6065/6082) | Al **6060** — *fora da lista recomendada*: justificar no MR pela **praticidade de aquisição e preço** do material (justificativa a constar em C1.2) | Análise | Nota no MR (C1.2) | `⚠` |
| PQB 7.1.7 | Estrutura: PLA/ABS/PP/PETG ou liga de alumínio | Al 6060 (ok: "metallic materials ... may also be used") | Análise | — | `S` |
| PQB 7.1.8 | Metais em contato com deployer/standoffs: **hard anodizado** | 🔴 **ATENÇÃO (A3.10/A3.11):** não definida ainda — decidir fornecedor e processo de anodização dura antes do freeze estrutural; sem isso, o frame em contato com o deployer não está conforme | Inspeção | Orçamento/espec de anodização | `⚠` |
| PQB 7.1.9 | **Mínimo 2 kill switches** mantendo satélite offline no deployer | Já implementado no Helike I (ver SAF 3.3.6); portar para o circuito do backplate A3.2 e posicionar no eixo Z (7.1.10) | Inspeção | Esquemático | `V` |
| PQB 7.1.10 | Kill switches só no eixo Z: laterais a ≤ 20 mm do Z-face tocando rails, ou alinhados ao backplate | Posicionar conforme (a) ou (b) com o circuito do backplate | Inspeção | CAD | `V` |
| PQB 7.1.11 | Kill switches não obstruem ejeção | Verificar altura/vanqueiro no CAD do deployer | Análise | CAD/deploy test | `V` |

## 6. Estrutura e materiais (STR §8)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| STR 8.1.1 | Integridade estrutural em manuseio/transporte/lançamento | Frame + análise/drop tests (A3.7–A3.9) | Teste | Relatório drops | `V` |
| STR 8.2.1–8.2.3 | Materiais leves; simular/testar propriedades | Al 6060 + PETG; simulações estruturais; análise de materiais no MR (corrige falha de 2026, C1.2) | Análise/Teste | MR/C1.2 | `V` |
| STR 8.2.4 | Sem chumbo, mercúrio, urânio/radioativos | Nenhum | Inspeção | BOM | `S` |

## 7. Energia e comunicação (ECS §9)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| ECS 9.1.1–9.1.4 | EPS próprio; energia p/ missão; **≥ 4 h de bateria**; proteção de carga/descarga | LiPo + TP4056/proteção; dimensionar 4 h+ | Teste | Soak A1.10 | `V` |
| ECS 9.1.5–9.1.7 | **RBF pin**: corta toda energia quando inserido; removido após integração | Já implementado no Helike I (ver SAF 3.3.6); portar para o circuito do backplate A3.2 | Inspeção | Foto/esquemático | `V` |
| ECS 9.2.1–9.2.3 | Comms próprios, **wireless**, comando de local isolado | LoRa 915 MHz full-duplex (downlink + comandos D1) | Teste campo (A2.7) | PER/RSSI log | `V` |
| ECS 9.2.4–9.2.7 | Frequências legais (BR/EUA); coordenar com organizadores; responsabilidade de licenças | 915–928 MHz ISM; declarar uso à LASC; receptor de solo em conformidade | Análise | E-mail/registro | `V` ⚠ |

## 8. Recuperação (REC §10)

| Requisito | Resumo | Solução | Método | Evidência | Status |
|---|---|---|---|---|---|
| REC 10.1.1 | Satélite independente do foguete, sem conexão elétrica fixa; não comanda o deployer | Sem enlace elétrico com a aviônica; deploy via ejeção mecânica | Inspeção | Foto integração | `S` |
| REC 10.1.2–10.1.3 | Definir recuperação dependente (fica no bay) ou independente | **Independente** — SRAB (2 asas autorrotativas passivas, sem servo/pirotecnia), deployado por ejeção; correção de 03/12/26 (a matriz anterior classificava errado como dependente) | Análise | ConOps (C1) | `S` |
| REC 10.1.4–10.1.5 | Se independente: tamanho/massa fora do form factor; recuperação destacável da estrutura | SRAB integrada à estrutura (não destacável por ser o próprio meio de recuperação); massa fora do envelope do deployer? validar | Análise | CAD/ConOps | `V` ⚠ |
| REC 10.1.5b/10.1.6 | Deploy independente ≤ **1.500 m AGL**, descida 20–45 m/s; proteger satélite do deploy do foguete | Helike I deployou a **1.520,5 m (1,4% acima do guideline)** — nota declarada no MR; margem é decisão do LRR. Alvo 2027: deploy dentro de 1.500 m (arremesso/calibração do deployer, A3.9) | Análise/Teste | Log de voo 2027 | `V` |

## 9. Mission Report (Appendix A) — insumo da C1

| Item | Resumo | Status |
|---|---|---|
| Abstract | Categoria + características únicas + objetivos | `V` |
| Introduction | Programa acadêmico, stakeholders, time, gestão | `V` (corrige falha de 2026: C1.4) |
| System Architecture & ConOps | Visão top-level com cutaway; fases; operação por subsistema | `V` |
| Weights, Measures & Performance | Tabela do template (massa, potência, link etc.) | `V` (A4.2) |
| Conclusions & Lessons Learned | Lições técnicas + gestão + transferência de conhecimento | `V` (C1.3) |
| **Hazard Analysis Appendix** | Ameaças + mitigação por processo/design | `⚠` novo |
| **Risk Assessment/FMECA** | ≥ 10 modos de falha ranqueados (P×S), por fase do ConOps | 🔴 **ATENÇÃO (A4.3/A4.4 + C1):** apêndice obrigatório e novo — planejar desde o início (não foi feito em 2026); sem FMECA o MR perde 20 pts de Completitude | `⚠` |
| Engineering Drawings Appendix | Desenhos revisionados | `V` (frame/backplate) |

## 10. Pendências abertas desta matriz

1. **Portar para o circuito do backplate (A3.2) os itens de safety do Helike I** — kill switches ×2 (PQB 7.1.9/7.1.10), RBF pin (ECS 9.1.5–7) e master switch: já existem em hardware, mas só estão documentados no MR do Helike I; desenhar/esquematizar no Helike II.
2. **Material Al 6060 fora da lista PQB 7.1.6** — decidiu-se manter; justificar no MR (C1.2) pela **praticidade de aquisição e preço**.
3. 🔴 **Anodização dura** das superfícies em contato com o deployer (PQB 7.1.8) — **ponto de atenção obrigatório**: decidir fornecedor/processo antes do freeze estrutural (A3.10/A3.11).
4. Massa/CG (PQB 7.1.2/7.1.5) — lead confirma que caberão nos limites; evidência formal em A4.2.
5. 🔴 **FMECA com ≥ 10 modos de falha + Hazard Analysis** — apêndices obrigatórios do MR, novos em 2026; planejar desde A4.3/A4.4 e não deixar para o fim.
6. **Podium Session** — adesão decidida: participar (SAT 1.3.17+).
7. **Coordenação de frequência** com a organização (ECS 9.2.5) — formalizar junto da inscrição.
8. Revisar tudo contra a **SCSM Ed. 8** quando o LASC anunciar (D4).

> Nenhum item desta matriz é "verificado" sem evidência anexada à issue/PR
> (AGENTS.md §5.7). A verificação formal ocorre nos gates Alpha→LRR (A4.5–A4.9).
