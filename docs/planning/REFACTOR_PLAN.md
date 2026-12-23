# REFACTOR_PLAN — Estratégia de Repositórios (Helike II)

> Tarefa **A5.1** do EPIC #17 — [A5] Gestão de Conhecimento & Repo.
> Escrito em 03/12/2026. Guia o consumo de bibliotecas e a organização
> de produto do Helike II (foi o plano do Kickoff).

## 1. Objetivo

Separar **produto** de **biblioteca compartilhada**: cada produto tem seu
repositório e consumo versionado; código reutilizável (drivers, protocolo,
KiCad) vive em `dev-libraries` e nunca é editado "dentro" do produto.

## 2. Arquitetura de repositórios

| Repo | Papel | Branch de trabalho |
|---|---|---|
| `Serra-Rocketry/dev-libraries` | Biblioteca compartilhada: componentes ESP-IDF, libs KiCad, ferramentas | `main` (features via `feat/*`) |
| `Serra-Rocketry/satellite` | **Produto** Helike II (este repo) | `dev` (features via `feature/*`), `main` no marco |
| `Serra-Rocketry/flight-computer` | **Produto** aviônica do foguete | idem |
| `helike-i` / `sr-coutinho` (branches) | EOL — congela histórico | não desenvolver |

Fluxo: `feature/*` → PR → `dev` → PR → `main` no marco/release.
Nunca push direto em `main`.

## 3. Estrutura do `dev-libraries`

```
dev-libraries/
├── embedded/
│   ├── components/<modelo>/      # componente ESP-IDF puro
│   │   ├── CMakeLists.txt
│   │   ├── include/<modelo>.h    # API pública com Doxygen
│   │   └── <modelo>.c
│   └── examples/test_<modelo>/   # exemplo de bancada (firmware completo)
├── kicad/                        # symbols/footprints/packages3d
├── CAD/
└── python/                       # ferramentas de solo/validação
```

Regras do componente (issues #1–#12):

- **ESP-IDF puro**: sem Arduino, sem PlatformIO dentro da biblioteca; a casca
  de build (PlatformIO `espidf` no Alpha, `idf.py` no produto — decisão D7)
  fica no produto.
- **Naming**: diretório = nome do chip, sem prefixo (`bme280/`, `neo_m8n/`,
  `rfm95w/`) — decisão D10; renomear `sensor_lsm6ds3` → `lsm6ds3` (A0.2).
- Componentes planejados: NEO-M8N (#7), BMP280 (#8), BMP390 (#9), RFM95W (#10),
  MicroSD (#11), LSM6DS3 (#12, D11 — substitui o ICM20602) + **BME280** (satélite, higrômetro obrigatório)
  e o componente MAVLink/telemetria (A0.4 — nasce no satélite, migra depois, D8).
- Cada componente entra com **exemplo `test_<modelo>` funcionando** e CI
  compilando os exemplos (A0.5).
- Drivers de referência do Helike I (bench testado em 2026): `pins SPI 4/5/6,
  CS=7, RST=1, DIO0=2, SD_CS=10, I2C 8/9` — reutilizar como esqueleto e
  validar retornos (`esp_err_t`) em todos.

## 4. Consumo por submódulo (produto → biblioteca)

```
<produto>/
└── external/dev-libraries/       # submódulo pinado por commit/tag
```

- **Pinar por tag** (`v0.1.0`+) — nunca `main` flutuando; pin só por commit
  em caso de hotfix pontual, normalizado em tag na janela seguinte.
- Atualizar pin é um commit explícito no produto:
  `chore(repo): pina dev-libraries em vX.Y.Z`.
- **Nada de editar o submódulo** para resolver problema do produto: abrir
  issue/PR no `dev-libraries`, mergear, taggear, atualizar o pin.
- CI canário no produto compara o pin com a última tag publicada e alerta
  drift > 30 dias (A5.5).

## 5. Estrutura de produto (satélite Helike II)

```
satellite/
├── external/dev-libraries/       # submódulo pinado
├── hardware/                     # CAD/mecânica (chassis/), eletrônica
├── firmware/                     # projeto PlatformIO espidf, target S3
├── protocol/                     # dialect MAVLink 2 (fonte única)
├── docs/
│   ├── planning/                 # fonte de verdade de gestão
│   └── compliance/               # matriz A4.1, V&V, auditorias
├── extras/                       # ferramentas auxiliares (testes, scripts)
└── embedded/ → removido          # firmware vive no produto, não aqui
```

## 6. Versionamento

- `dev-libraries`: SemVer; `v0.1.0` na primeira leva de componentes
  (A0.6). Mudança de API = major; correção sem quebra = patch.
- Produtos: tag por marco (Alpha/Beta/Integration/Freeze/LRR), não SemVer.
- CHANGELOG em cada repo; docs atualizadas quando o comportamento muda
  (§5.8 AGENTS.md).

## 7. Riscos e mitigação

| Risco | Mitigação |
|---|---|
| Drift produto × biblioteca | submódulo pinado + CI canário (A5.5) |
| Componente "quase pronto" sem exemplo | critério DoD: exemplo compila e roda |
| Fork de comportamento (produto hackeia driver) | proibido editar submódulo; PR na biblioteca |
| Naming inconsistente | convenção `<modelo>/` desde o 1º commit (D10) |

## 8. Pendências relacionadas

- A0.2 renomear `sensor_lsm6ds3` → `lsm6ds3` (D10).
- A0.4 componente MAVLink — nasce em `satellite`, migra p/ `dev-libraries`
  após estabilizar (D8).
- A5.5 CI canário; A5.6 governança (CODEOWNERS, política de pin).
