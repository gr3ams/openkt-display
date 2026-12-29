#!/bin/bash
# bash flash-mac.sh /dev/cu.SLAB_USBtoUART
set -euo pipefail
cd "$(dirname "$0")"
image=KT-Display-ESP32-v0.1.0.bin
if [[ $# != 1 || "${1:-}" != /dev/cu.* || ! -c "${1:-}" ]];then
  echo 'Укажи порт ESP32 после имени скрипта. Доступные порты'
  ls /dev/cu.* 2>/dev/null || true
  exit 2
fi
shasum -a 256 -c SHA256SUMS
port="$1"
[[ -x .venv/bin/python ]] || python3 -m venv .venv
.venv/bin/python -m pip install 'esptool==4.8.1'
tool=(.venv/bin/python -m esptool --chip esp32 --port "$port" --baud 115200)
info="$("${tool[@]}" flash_id)" || { echo "$info"; exit 1; }
echo "$info"
if ! grep -Fq 'Detected flash size: 4MB' <<<"$info";then
  echo 'Не удалось подтвердить размер Flash 4 МБ. Записи не было.'
  exit 1
fi
echo 'Только ESP32-WROOM-32 с отключённым жгутом KT. Сохраню полную копию Flash в текущей папке.'
echo 'После этого прошивка и настройки будут перезаписаны.'
read -r -p 'Введи FLASH для продолжения > ' answer
[[ "$answer" == FLASH ]] || exit 1
backup="backup-$(date +%Y%m%d-%H%M%S).bin"
umask 077
"${tool[@]}" read_flash 0 0x400000 "$backup"
[[ "$(wc -c < "$backup" | tr -d '[:space:]')" == 4194304 ]] || exit 1
"${tool[@]}" write_flash 0x0 "$image"
"${tool[@]}" verify_flash 0x0 "$image"
echo 'Запись проверена. Нажми EN и подключись к Wi-Fi KT-Display-XXXX.'
