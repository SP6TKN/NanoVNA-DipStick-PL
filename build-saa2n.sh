#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
cd "$ROOT"

for tool in arm-none-eabi-gcc arm-none-eabi-g++ arm-none-eabi-objcopy arm-none-eabi-nm arm-none-eabi-size make python3 git; do
  if ! command -v "$tool" >/dev/null 2>&1; then
    echo "Brak wymaganego narzędzia: $tool" >&2
    exit 2
  fi
done

LIB="$ROOT/NANOVNA_V2/libopencm3"
if [[ ! -f "$LIB/Makefile" ]]; then
  if [[ -e "$LIB" ]] && [[ -n "$(find "$LIB" -mindepth 1 -maxdepth 1 -print -quit 2>/dev/null)" ]]; then
    echo "Katalog $LIB istnieje, ale nie wygląda na libopencm3. Sprawdź go ręcznie." >&2
    exit 3
  fi
  echo "Pobieram submoduł libopencm3-gd32f3..."
  git clone --depth 1 https://github.com/nanovna/libopencm3-gd32f3.git "$LIB"
fi

make -C "$ROOT/NANOVNA_V2" clean
make -C "$ROOT/NANOVNA_V2"

OUT="$ROOT/NANOVNA_V2/build/NanoVNA-V2_2-4inch_DipStick-V2.1-PL2.1-SAA2N.bin"
if [[ ! -s "$OUT" ]]; then
  echo "Kompilacja zakończyła się, ale nie znaleziono oczekiwanego pliku: $OUT" >&2
  exit 4
fi

echo
echo "Gotowe: $OUT"
sha256sum "$OUT" 2>/dev/null || true
