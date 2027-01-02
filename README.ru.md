<h1 align="center">OpenKT Display · v0.1.1-dev</h1>

<p align="center">
  <img alt="Firmware v0.1.1-dev" src="https://img.shields.io/badge/firmware-v0.1.1--dev-c4ff63?style=flat-square&labelColor=1a2024">
  <img alt="ESP32 WROOM-32" src="https://img.shields.io/badge/ESP32-WROOM--32-bddffa?style=flat-square&labelColor=1a2024">
  <img alt="PlatformIO Arduino" src="https://img.shields.io/badge/PlatformIO-Arduino-bddffa?style=flat-square&labelColor=1a2024">
</p>

<p align="center"><a href="README.md">English version</a></p>

Архивная пассивная версия для воспроизведения первого журнала. Она не передаёт команды и не заменяет штатный дисплей.

[Changelog](CHANGELOG.md) · [Общий changelog](../../CHANGELOG.md) · [Образ](KT-Display-ESP32-v0.1.1-dev.bin) · [SHA256](SHA256SUMS) · [Панель](panel.html)

## Возможности

- Приём UART2 на GPIO16 с параметрами 9600 8N1
- Счётчики байтов `0x00` и `0x41`
- Кольцевой журнал последних 8192 байт
- Демо-режим и диагностика пропажи телеметрии
- Воспроизведение CSV на компьютере и браузерный тест панели

## Проверка

```sh
c++ -std=c++11 -Wall -Wextra tests/replay.cpp -o /tmp/kt-replay
/tmp/kt-replay < tests/KT-RX.csv | node tests/panel.cjs
python3 tools/embed.py
pio run -e kt
```

Плата — классический ESP32-WROOM-32 DevKit V1 с 4 МБ Flash. Для локального просмотра откройте `panel.html`. После загрузки образа используйте точку доступа из локального `src/config.h` и `http://192.168.4.1/`.

## Ограничения

TX, передача настроек, OTA и BLE отключены. Для анализа двух направлений нужны отдельные записи. Уровни KT и распиновку проверяйте до подключения к GPIO. Контроллер, который ждёт инициативный кадр от дисплея, может не ответить.



