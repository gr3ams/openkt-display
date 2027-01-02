<h1 align="center">OpenKT Display · v0.1.0</h1>

<p align="center">
  <img alt="Firmware v0.1.0" src="https://img.shields.io/badge/firmware-v0.1.0-c4ff63?style=flat-square&labelColor=1a2024">
  <img alt="ESP32 WROOM-32" src="https://img.shields.io/badge/ESP32-WROOM--32-bddffa?style=flat-square&labelColor=1a2024">
  <img alt="PlatformIO Arduino" src="https://img.shields.io/badge/PlatformIO-Arduino-bddffa?style=flat-square&labelColor=1a2024">
</p>

<p align="center"><a href="README.md">English version</a></p>

Архивная версия пассивного приёмника UART. Она сохранена для сравнения и не передаёт команды контроллеру.

[Changelog](CHANGELOG.md) · [Общий changelog](../../CHANGELOG.md) · [Образ](KT-Display-ESP32-v0.1.0.bin) · [SHA256](SHA256SUMS) · [Панель](panel.html)

## Возможности

- ESP32-WROOM-32 DevKit V1, 4 МБ Flash
- UART2 RX на GPIO16, 9600 8N1
- Демо-режим панели и локальный HTTP-интерфейс
- Последние 8192 сырых байта RX и экспорт CSV
- Декодирование кандидатных 12-байтных кадров с началом `0x41`

TX не назначен. OTA, BLE, передача настроек и непрерывный опрос в эту версию не входят.

## Проверка

Для локального просмотра откройте `panel.html`. После установки образа подключитесь к точке доступа, заданной в локальном `src/config.h`, и перейдите на `http://192.168.4.1/`. Кнопка «Демо» должна показать тестовые скорости, а отключённый жгут KT — состояние ожидания.

```sh
c++ -std=c++11 -Wall -Wextra tests/protocol.cpp -o /tmp/kt-test
/tmp/kt-test
python3 tools/trace.py tests/sample.csv
```

## Ограничения стенда

Контроллер может молчать без запроса от дисплея. Пустой CSV не доказывает неисправность KT. Не подключайте 5 В, LOCK или питание дисплея к GPIO ESP32. Перед экспериментом отключите жгут KT и внешнее питание, а после наблюдения сразу скачайте CSV из ОЗУ.

Для записи используйте только классический ESP32 без PSRAM. Образ не предназначен для S2, S3, C3, C6 и WROVER.



