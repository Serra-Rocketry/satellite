#!/usr/bin/env bash
# Baseline Alpha (20/12/26): loop 5 Hz do Helike II em QEMU esp32s3.
#
# Uso:
#   firmware/tools/run_qemu_baseline.sh
#
# Variáveis úteis:
#   QEMU_SKIP_BUILD=1   não roda `pio run -e qemu_s3` antes
#   QEMU_BIN=...        binário qemu-system-xtensa (padrão: PATH/Espressif)
#   QEMU_LIB_DIR=...    diretório extra para LD_LIBRARY_PATH (ex.: libslirp)
#   QEMU_TIMEOUT=4      duração da captura (s)
#   QEMU_MAX_JITTER_MS=10 limite da mediana do jitter absoluto (ms)
#
# O jitter medido em QEMU inclui preempção do host (picos isolados no máximo);
# a validação de CI exige frequência média ~5 Hz e mediana dentro do limite.
# O critério TC-400 (jitter < 10 ms por >= 1 h) é medido na bancada (Beta).
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
BUILD="$ROOT/.pio/build/qemu_s3"
WORK="$ROOT/.pio/qemu"
LOG="$WORK/baseline.log"
PIO_CORE="${PLATFORMIO_CORE_DIR:-$HOME/.platformio}"
ESPTOOL="$PIO_CORE/packages/tool-esptoolpy/esptool.py"
QEMU_EXT="$PIO_CORE/packages/framework-espidf/tools/idf_py_actions/qemu_ext.py"
QEMU_TIMEOUT="${QEMU_TIMEOUT:-4}"
QEMU_MAX_JITTER_MS="${QEMU_MAX_JITTER_MS:-10}"

mkdir -p "$WORK"

if [[ "${QEMU_SKIP_BUILD:-0}" != "1" ]]; then
    pio run -d "$ROOT" -e qemu_s3
fi

for artefato in "$BUILD/bootloader.bin" "$BUILD/partitions.bin" \
                "$BUILD/firmware.bin" "$ESPTOOL" "$QEMU_EXT"; do
    if [[ ! -f "$artefato" ]]; then
        echo "ERRO: artefato ausente: $artefato" >&2
        exit 1
    fi
done

python3 "$ESPTOOL" --chip esp32s3 merge_bin \
    -o "$WORK/flash_image.bin" --fill-flash-size 4MB \
    0x0 "$BUILD/bootloader.bin" \
    0x8000 "$BUILD/partitions.bin" \
    0x10000 "$BUILD/firmware.bin" >/dev/null

python3 - "$QEMU_EXT" "$WORK/efuse.bin" <<'PY'
import binascii
import pathlib
import re
import sys

src = pathlib.Path(sys.argv[1]).read_text()
start = src.index("'esp32s3': QemuTarget(")
seg = src[start:]
match = re.search(r"binascii\.unhexlify\(\s*((?:'[0-9a-f]+'\s*)+)\)", seg)
if not match:
    raise SystemExit("efuse padrão do esp32s3 não encontrado em qemu_ext.py")
hexstr = "".join(re.findall(r"'([0-9a-f]+)'", match.group(1)))
pathlib.Path(sys.argv[2]).write_bytes(binascii.unhexlify(hexstr))
PY

if [[ -z "${QEMU_BIN:-}" ]]; then
    if command -v qemu-system-xtensa >/dev/null 2>&1; then
        QEMU_BIN="$(command -v qemu-system-xtensa)"
    else
        QEMU_BIN="$(find "$HOME/.espressif/tools/qemu-xtensa" \
            -type f -name qemu-system-xtensa 2>/dev/null | head -n 1 || true)"
    fi
fi
if [[ -z "${QEMU_BIN:-}" || ! -x "$QEMU_BIN" ]]; then
    echo "ERRO: qemu-system-xtensa não encontrado (defina QEMU_BIN)." >&2
    exit 1
fi

if [[ -n "${QEMU_LIB_DIR:-}" ]]; then
    export LD_LIBRARY_PATH="$QEMU_LIB_DIR${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
fi

set +e
timeout --foreground "$QEMU_TIMEOUT" "$QEMU_BIN" \
    -M esp32s3 -m 4M \
    -drive "file=$WORK/flash_image.bin,if=mtd,format=raw" \
    -drive "file=$WORK/efuse.bin,if=none,format=raw,id=efuse" \
    -global driver=nvram.esp32s3.efuse,property=drive,value=efuse \
    -global driver=timer.esp32s3.timg,property=wdt_disable,value=true \
    -nographic -serial mon:stdio \
    </dev/null >"$LOG" 2>&1
rc=$?
set -e
if [[ "$rc" -ne 0 && "$rc" -ne 124 ]]; then
    echo "ERRO: QEMU terminou com código $rc (log: $LOG)" >&2
    exit "$rc"
fi

python3 - "$LOG" "$QEMU_MAX_JITTER_MS" <<'PY'
import pathlib
import re
import statistics
import sys

log = pathlib.Path(sys.argv[1]).read_text(errors="replace")
limite = int(sys.argv[2])
limpo = re.sub(r"\x1b\[[0-9;]*m", "", log)

if "Helike II: loop=5 Hz" not in limpo:
    print("ERRO: banner do loop de 5 Hz não encontrado no log.", file=sys.stderr)
    sys.exit(1)

passos = re.findall(
    r"passo=(\d+) t=(\d+) ms dt=(-?\d+) ms jitter=(\d+) ms", limpo)
if len(passos) < 5:
    print(f"ERRO: apenas {len(passos)} passos capturados.", file=sys.stderr)
    sys.exit(1)

t = [int(p[1]) for p in passos]
jitters = [int(p[3]) for p in passos]
media_dt = (t[-1] - t[0]) / (len(t) - 1)
mediana = statistics.median(jitters)
p95 = sorted(jitters)[min(len(jitters) - 1, int(0.95 * len(jitters)))]
maximo = max(jitters)

if abs(media_dt - 200.0) > 10.0:
    print(f"ERRO: período médio {media_dt:.1f} ms fora da janela de 5 Hz "
          "(200 ± 10 ms).", file=sys.stderr)
    sys.exit(1)
if mediana > limite:
    print(f"ERRO: mediana do jitter {mediana:.1f} ms excede {limite} ms.",
          file=sys.stderr)
    sys.exit(1)

print(f"QEMU baseline OK: {len(passos)} passos a 5 Hz, "
      f"dt médio {media_dt:.1f} ms, mediana jitter {mediana:.1f} ms "
      f"(limite {limite} ms; p95 {p95} ms, máx {maximo} ms no host).")
print(f"Log: {sys.argv[1]}")
PY
